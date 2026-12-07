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
 * @file    hal_calendar.c
 *
 * @brief    -
 *
 *****************************************************************************
*/

#include "hal_common.h"
#include "hal_calendar.h"
#include "sys_trace.h"

/**
**************************************************************************************
* @brief  calendar interrupt handler
* @param  
* @return none
**************************************************************************************
*/

void hal_calendar_isr(void)
{
    hwp_calendar->cmd.b.alarm_enable_clr   = 0;
    hwp_calendar->cmd.b.alarm_clr          = 1;
    
    co_printf("hal_calendar_isr: 0x%x\n", hwp_calendar->status.v);
	NVIC_ClearPendingIRQ(CALENDAR_IRQn);
}

/**
**************************************************************************************
* @brief  Intial calendar module
* @param  initial time
* @return none
**************************************************************************************
*/

void hal_calendar_init(const hal_calendar_time_t *cfg)
{
	NVIC_ClearPendingIRQ(CALENDAR_IRQn);
	NVIC_SetPriority(CALENDAR_IRQn, 2);
	NVIC_EnableIRQ(CALENDAR_IRQn);
	NVIC_SetVector(CALENDAR_IRQn, (uint32_t)hal_calendar_isr);
}

/**
**************************************************************************************
* @brief  Set current calendar interval mode
* @param  mode 
* @return none
**************************************************************************************
*/

void hal_calendar_set_interval(uint8_t cfg)
{
	hwp_calendar->ctrl.v = cfg;
}

/**
**************************************************************************************
* @brief  Set calendar interval irq mask
* @param  
* @return none
**************************************************************************************
*/

void hal_calendar_irq_enable(void)
{
	hwp_calendar->cmd.b.itv_irq_mask_set = 1;
}

/**
**************************************************************************************
* @brief  set the current calendar time value
* @param  cfg: new time value
* @return none
**************************************************************************************
*/

void hal_calendar_set_curvalue(const hal_calendar_time_t *cfg)
{
	hwp_calendar->calendar_curval_h.b.weekday  = cfg->weekday;
	hwp_calendar->calendar_curval_h.b.year     = cfg->year;
	hwp_calendar->calendar_curval_h.b.mon      = cfg->mon;
	hwp_calendar->calendar_curval_h.b.day      = cfg->day;
	hwp_calendar->calendar_curval_l.b.hour     = cfg->hour;
	hwp_calendar->calendar_curval_l.b.min      = cfg->minute;
	hwp_calendar->calendar_curval_l.b.sec      = cfg->sec;
	hwp_calendar->cmd.b.calendar_load          = 1;
}

/**
**************************************************************************************
* @brief  set the alarm calendar time value
* @param  cfg: alarm calendar time value
* @return none
**************************************************************************************
*/

void hal_calendar_set_alarmvalue(const hal_calendar_time_t *cfg)
{
	hwp_calendar->alarmval_h.b.day  = cfg->weekday;
	hwp_calendar->alarmval_h.b.year = cfg->year;
	hwp_calendar->alarmval_h.b.mon  = cfg->mon;
	hwp_calendar->alarmval_l.b.hour = cfg->hour;
	hwp_calendar->alarmval_l.b.min  = cfg->minute;
	hwp_calendar->alarmval_l.b.sec  = cfg->sec;
	hwp_calendar->cmd.b.alarm_load  = 1;
}

/**
 ****************************************************************************************
 * @brief set calendar calibration value and enable 
 * @param[in] calibration value
 * @param[in] 
 * @
 * @return none
 ****************************************************************************************
 */

void hal_calendar_cal_init(uint32_t init_cal)
{
	hwp_calendar->cal.b.init_cal        = init_cal;
	hwp_calendar->cal.b.init_cal_load   = 1;
}

/**
 ****************************************************************************************
 * @brief get calendar current value
 * @param cfg 
 * @
 * @return none
 ****************************************************************************************
 */

void hal_calendar_get_curt_value(void)
{  
	co_printf("current time:%d year %d mon %d day %d,weekday %d  hour %d min %d sec\n",
    hwp_calendar->calendar_curval_h.b.year,hwp_calendar->calendar_curval_h.b.mon,hwp_calendar->calendar_curval_h.b.day,
    hwp_calendar->calendar_curval_h.b.weekday,hwp_calendar->calendar_curval_l.b.hour,
    hwp_calendar->calendar_curval_l.b.min,hwp_calendar->calendar_curval_l.b.sec);
	//hwp_sys_ctrl->wakeup_ctrl.b.force_wakeup = 0;
}

void hal_calendar_get_cur_value(hal_calendar_time_t *cur)
{  
	if(cur==NULL)
		return;
	cur->year = hwp_calendar->calendar_curval_h.b.year;
	cur->day = hwp_calendar->calendar_curval_h.b.day;
	cur->mon = hwp_calendar->calendar_curval_h.b.mon;
	cur->weekday = hwp_calendar->calendar_curval_h.b.weekday;
	cur->hour = hwp_calendar->calendar_curval_l.b.hour;
	cur->minute = hwp_calendar->calendar_curval_l.b.min;
	cur->sec = hwp_calendar->calendar_curval_l.b.sec;
}

/**
**************************************************************************************
* @brief  set the load calendar time value
* @param  cfg: load calendar time value
* @return none
**************************************************************************************
*/

void hal_calendar_set_loadvalue(hal_calendar_time_t *cfg)
{
	hwp_calendar->calendar_loadval_h.b.weekday  = cfg->weekday;
	hwp_calendar->calendar_loadval_h.b.year     = cfg->year;
	hwp_calendar->calendar_loadval_h.b.mon      = cfg->mon;
	hwp_calendar->calendar_loadval_l.b.hour     = cfg->hour;
	hwp_calendar->calendar_loadval_l.b.min      = cfg->minute;
	hwp_calendar->calendar_loadval_l.b.sec      = cfg->sec;
    hwp_calendar->calendar_loadval_h.b.day      = cfg->day;

	hwp_calendar->cmd.b.calendar_load           = 1;
}

/**
**************************************************************************************
* @brief  get the load_alarm_status
* @param  none
* @return status
**************************************************************************************
*/

uint32_t load_alarm_status(void)
{
    return hwp_calendar->cmd.b.alarm_load;
}

/**
**************************************************************************************
* @brief  get the load_calendar_status
* @param  none
* @return status
**************************************************************************************
*/

uint32_t load_calendar_status(void)
{
    return hwp_calendar->cmd.b.calendar_load;
}

/**
**************************************************************************************
* @brief  enable alarm
* @param  none
* @return none
**************************************************************************************
*/

void alarm_enable_set(void)
{
    hwp_calendar->cmd.b.alarm_enable_set = 0x01;
}

/**
**************************************************************************************
* @brief  enable force wakeup
* @param  none
* @return none
**************************************************************************************
*/

void force_wakeup_set(void)
{
    hwp_sys_ctrl->wakeup_ctrl.b.force_wakeup = 1;
}

void hal_calendar_clk_enable(uint8_t en)
{
    if(en)
    {
        hwp_sys_ctrl->wakeup_ctrl.b.force_wakeup = 1;
    	hwp_clk_rst->apb0_clk_enable_cfg.b.reg_calendar_pclk_en = en;
    }
    else
    {
        hwp_sys_ctrl->wakeup_ctrl.b.force_wakeup = 0;
    	hwp_clk_rst->apb0_clk_enable_cfg.b.reg_calendar_pclk_en = 0;
    }
}



