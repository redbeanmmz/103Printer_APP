/**
 * Copyright (c) 2019 - 2023, Cmsemicon
 *
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without modification,
 * are permitted provided that the following conditions are met:
 *
 * 1. Redistributions of source code must retain the above copyright notice, this
 *    list of conditions and the following disclaimer.
 *
 * 2. Redistributions in binary form, except as embedded into a Cmsemicon
 *    integrated circuit in a product or a software update for such product,
 *    must reproduce the above copyright notice, this list of conditions and the
 *    following disclaimer in the documentation and/or other materials provided
 *    with the distribution.
 *
 * 3. Neither the name of the copyright holder nor the names of its
 *    contributors may be used to endorse or promote products derived from this
 *    software without specific prior written permission.
 *
 * 4. Any software provided in binary form under this license must not be reverse
 *    engineered, decompiled, modified and/or disassembled.
 *
 * Third party software included in this distribution is subject to the
 * additional license terms as defined in the /docs/licenses directory.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES
 * OF MERCHANTABILITY, NONINFRINGEMENT, AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE
 * LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE
 * GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT
 * OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/**
 *****************************************************************************
 * @file    drv_charger.c
 *
 * @brief    -
 *
 *****************************************************************************
*/

#include "co_types.h"
#include "co_event.h"
#include "co_timer.h"
#include "co_sleep.h"
#include "hal_irq.h"
#include "hal_sys.h"
#include "hal_gpio.h"
#include "hal_charger.h"

#include "sys_trace.h"

#include "drv_charger.h"


enum DRV_CHARGER_EXCEPTION_CODE
{
    DRV_CHARGER_EXCEPT_DISCONN          = 1,
    DRV_CHARGER_EXCEPT_HIGH_V           = 2,
    DRV_CHARGER_EXCEPT_TIMEOUT          = 3,
    DRV_CHARGER_EXCEPT_OVERTEMP         = 4,
    DRV_CHARGER_EXCEPT_VBATT            = 5,
    DRV_CHARGER_EXCEPT_FINISHED         = 6,
};

enum DRV_CHARGER_STATE
{
    DRV_CHARGER_STATE_IDLE              = 0,
    DRV_CHARGER_STATE_PRE_CHARGING      = 1,
    DRV_CHARGER_STATE_CONST_CURRENT     = 2,
    DRV_CHARGER_STATE_CONST_VOLT        = 3,
    DRV_CHARGER_STATE_FINISHED          = 4,
};

typedef struct
{
    uint8_t     state;
    uint8_t     timer_id;
	uint8_t 	detect_io;
    uint32_t    counter;
}drv_charger_ctrl_t;

drv_charger_ctrl_t g_drv_char_ctrl;

void drv_charger_detected_timer(void* arg);

void drv_charger_detected_irq(void)
{
    co_event_set(SYS_EV_CHARGER);
	//sys_log_print(LOG_LEVEL_DBG, LOG_MOD_CHARGER, "charger detected irq\n\r");
}

void drv_charger_close(void)
{
	drv_charger_ctrl_t* p_ctrl = &g_drv_char_ctrl;

    sys_log_print(LOG_LEVEL_DBG, LOG_MOD_CHARGER, "drv_charger_close timer_id:%d\n\r", p_ctrl->timer_id);

	if( p_ctrl->timer_id )
	{
		co_timer_delete(p_ctrl->timer_id);
		p_ctrl->timer_id = 0;
	}

    co_sleep_prevent_sleep(CO_PREVENT_SLEEP_CHARGER, false);

	p_ctrl->counter = 0;
	p_ctrl->state 	= DRV_CHARGER_STATE_IDLE;
	
	hal_sys_charger_complete();
}

void drv_charger_detected_handler(void)
{
    co_event_clear(SYS_EV_CHARGER);

	if(g_drv_char_ctrl.timer_id > 0)
	{
		co_timer_delete(g_drv_char_ctrl.timer_id);
		g_drv_char_ctrl.counter = 0;
		g_drv_char_ctrl.timer_id = 0;
		g_drv_char_ctrl.state  = DRV_CHARGER_STATE_IDLE;
	}

    // disable sleep first.
    co_sleep_prevent_sleep(CO_PREVENT_SLEEP_CHARGER, true);
    co_timer_create(10, NULL, CO_TIMER_ONE_SHOT, drv_charger_detected_timer);
    
    sys_log_print(LOG_LEVEL_DBG, LOG_MOD_CHARGER, "drv_charger_detected_handler\n\r");

    return;
}


void drv_charger_periodic_read_timer(void* args)
{
	bool 	 finished = false;
    uint32_t code = 0;
    uint32_t mv;
    uint32_t vs;
    drv_charger_ctrl_t * p_ctrl = (drv_charger_ctrl_t*)args;
    
    p_ctrl->counter++;

    do
    {
        // check ac on first.
        if( hal_sys_charger_is_disconnected() )
        {
            code = DRV_CHARGER_EXCEPT_DISCONN;
            break;
        }

		if(p_ctrl->state == DRV_CHARGER_STATE_FINISHED)
		{
			finished = true;
		}

        mv = hal_sys_charger_read_parameter(HAL_SYS_CHARGER_READ_HIGH_V, finished);
		sys_log_print(LOG_LEVEL_DBG, LOG_MOD_CHARGER, "periodic, HighV: %d\n\r", mv);
		
        if( mv >= DRV_CHARGER_HIGHV_THRES )
        {
            code = DRV_CHARGER_EXCEPT_HIGH_V;
            break;
        }

        mv = hal_sys_charger_read_parameter(HAL_SYS_CHARGER_READ_VBATT, finished);
		sys_log_print(LOG_LEVEL_DBG, LOG_MOD_CHARGER, "periodic, vbatt: %d\n\r", mv);

        if(mv >= DRV_CHARGER_CONST_VOLT_THRES)
        {
            if(mv >= DRV_CHARGER_ABNORMAL_VOLT)
            {
                code = DRV_CHARGER_EXCEPT_VBATT;
            }
            else
            {
                code = DRV_CHARGER_EXCEPT_FINISHED;
            }
            break;
        }

		if(finished && (mv > (DRV_CHARGER_CONST_CUR_THRES - 50)))
		{
			break;
		}
        
        if( p_ctrl->state == DRV_CHARGER_STATE_PRE_CHARGING )
        {
        	hal_sys_charger_set_const_volt_mode(0);
            if(p_ctrl->counter >= (DRV_CHARGER_PRE_CHARGING_TIME/DRV_CHARGER_READ_PERIOD))
            {
                code = DRV_CHARGER_EXCEPT_TIMEOUT;
                break;
            }
            
            if(mv > DRV_CHARGER_PRE_CHARGING_THRES)
            {
                p_ctrl->counter = 0;
                p_ctrl->state = DRV_CHARGER_STATE_CONST_CURRENT;
                hal_sys_charger_set_current_limit(1);
            }
        }
        else if( p_ctrl->state == DRV_CHARGER_STATE_CONST_CURRENT )
        {
        	hal_sys_charger_set_const_volt_mode(1);
            if(p_ctrl->counter >= (DRV_CHARGER_CONST_CURRENT_TIME/DRV_CHARGER_READ_PERIOD))
            {
                code = DRV_CHARGER_EXCEPT_TIMEOUT;
                break;
            }

			if(mv < DRV_CHARGER_PRE_CHARGING_THRES)
			{
				p_ctrl->counter = 0;
				p_ctrl->state = DRV_CHARGER_STATE_PRE_CHARGING;
            	hal_sys_charger_set_current_limit(0);
			}
            else if(mv > DRV_CHARGER_CONST_CUR_THRES)
            {
                p_ctrl->counter = 0;
                p_ctrl->state = DRV_CHARGER_STATE_CONST_VOLT;
            }
				
        }
        else if( p_ctrl->state == DRV_CHARGER_STATE_CONST_VOLT )
        {
        	hal_sys_charger_set_const_volt_mode(1);
			if(p_ctrl->counter >= (DRV_CHARGER_CONST_VOLT_TIME/DRV_CHARGER_READ_PERIOD))
            {
                code = DRV_CHARGER_EXCEPT_TIMEOUT;
                break;
            }
						
			if(mv < DRV_CHARGER_PRE_CHARGING_THRES)
			{
				p_ctrl->counter = 0;
				p_ctrl->state = DRV_CHARGER_STATE_PRE_CHARGING;
				hal_sys_charger_set_current_limit(0);
                break;
			}
			else if(mv < DRV_CHARGER_CONST_CUR_THRES)
			{
				p_ctrl->counter = 0;
				p_ctrl->state = DRV_CHARGER_STATE_CONST_CURRENT;
                hal_sys_charger_set_current_limit(1);
                break;
			}

			//hal_sys_charger_set_current_limit(0);
            vs = hal_sys_charger_read_parameter(HAL_SYS_CHARGER_READ_VS, finished);
			sys_log_print(LOG_LEVEL_DBG, LOG_MOD_CHARGER, "periodic, vs: %d\n\r", vs);

            // transition vs
            if(vs < DRV_CHARGER_VS_THRES)
            {
                code = DRV_CHARGER_EXCEPT_FINISHED;
                break;
            }
        }
		else if( p_ctrl->state == DRV_CHARGER_STATE_FINISHED )
		{
			hal_sys_charger_set_const_volt_mode(1);
			if(mv < DRV_CHARGER_PRE_CHARGING_THRES)
			{
				p_ctrl->state = DRV_CHARGER_STATE_PRE_CHARGING;
				hal_sys_charger_set_current_limit(0);
				hal_sys_charger_reopen();
			}
			else if(mv < (DRV_CHARGER_CONST_CUR_THRES-40))
			{
				p_ctrl->state = DRV_CHARGER_STATE_CONST_CURRENT;
				hal_sys_charger_set_current_limit(1);
				hal_sys_charger_reopen();
			}
			else if(mv < DRV_CHARGER_CONST_VOLT_THRES)
			{
				//hal_sys_charger_set_current_limit(0);
				p_ctrl->state = DRV_CHARGER_STATE_CONST_VOLT;
			}
		}
    }while(0);
    
    if( code )
    {
        sys_log_print(LOG_LEVEL_DBG, LOG_MOD_CHARGER, "exception state:%d, code:%d\n\r", p_ctrl->state, code);
		
		if( code < DRV_CHARGER_EXCEPT_FINISHED )
		{
			// charger exception, close charger.
			if(code == DRV_CHARGER_EXCEPT_DISCONN || code == DRV_CHARGER_EXCEPT_VBATT)
			{
                drv_charger_close();
				hal_sys_charger_open(true, p_ctrl->detect_io, drv_charger_detected_irq);
			}
            else
            {
                co_timer_delete(p_ctrl->timer_id);
                p_ctrl->timer_id = 0;
                // charging exception ocurred, but charger still plugged in.
                // blink here to notify user.
            }
		}
		else
		{
			// charge complete, but charger was still connected.
			// let's keep checking periodically till charger plug out.
            hal_sys_charger_finished();
            p_ctrl->state = DRV_CHARGER_STATE_FINISHED;
		}
    }
	else
	{
		sys_log_print(LOG_LEVEL_DBG, LOG_MOD_CHARGER, "state:%d\n\r", p_ctrl->state);
	}
}

void drv_charger_detected_timer(void* arg)
{
    bool        normal = false;
    uint32_t    mv;
    drv_charger_ctrl_t * p_ctrl = &g_drv_char_ctrl;

    sys_log_print(LOG_LEVEL_DBG, LOG_MOD_CHARGER, "detected timer\n\r");
    
	if(p_ctrl->timer_id)
	{
		return ;
	}

    do
    {
        mv = hal_sys_charger_read_parameter(HAL_SYS_CHARGER_READ_HIGH_V, 0);
        sys_log_print(LOG_LEVEL_DBG, LOG_MOD_CHARGER, "detected, HighV:%d\n\r", mv);
        if( mv >= DRV_CHARGER_HIGHV_THRES )
        {
            break;
        }
        
        mv = hal_sys_charger_read_parameter(HAL_SYS_CHARGER_READ_VBATT, 0);
        sys_log_print(LOG_LEVEL_DBG, LOG_MOD_CHARGER, "detected, vbat:%d\n\r", mv);
		
        if(mv < DRV_CHARGER_PRE_CHARGING_THRES)
        {
            p_ctrl->state = DRV_CHARGER_STATE_PRE_CHARGING;
            hal_sys_charger_set_current_limit(0);
        }
        else if(mv < DRV_CHARGER_CONST_CUR_THRES)
        {
            p_ctrl->state = DRV_CHARGER_STATE_CONST_CURRENT;
            hal_sys_charger_set_current_limit(1);
        }
        else if(mv < DRV_CHARGER_CONST_VOLT_THRES)
        {
            hal_sys_charger_set_current_limit(0);
            p_ctrl->state = DRV_CHARGER_STATE_CONST_VOLT;
        }
        else 
        {
            sys_log_print(LOG_LEVEL_DBG, LOG_MOD_CHARGER, "detected, larger than thres:%d\n\r", mv);
            // larger than or equal to DRV_CHARGER_CONST_VOLT_THRES
            // no need charging,  but let's keep checking till charger plug out.
            p_ctrl->state = DRV_CHARGER_STATE_CONST_VOLT;
        }
        
        normal = true;
    }while(0);

    if(!normal)
    {
        drv_charger_close();
    }
    else
    {
        p_ctrl->counter = 0;
        p_ctrl->timer_id = co_timer_create(DRV_CHARGER_READ_PERIOD*1000, p_ctrl, CO_TIMER_PERIODICALLY, drv_charger_periodic_read_timer);
    }
}


uint8_t drv_charger_open(bool wakeup, uint8_t detect_io)
{
    if(!wakeup)
    {
    	g_drv_char_ctrl.detect_io = detect_io;
        co_event_set_handler(SYS_EV_CHARGER, drv_charger_detected_handler);
        hal_sys_charger_set_currrent_level(DRV_CHARGER_CURRENT_LEVEL);
    }

    hal_sys_charger_open(wakeup, detect_io, drv_charger_detected_irq);
    
    return CO_ERR_SUCCESS;
}


