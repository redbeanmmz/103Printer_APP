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
 * @file    hal_qdec.c
 *
 * @brief    -
 *
 *****************************************************************************
*/

#include "hal_common.h"
#include "hal_qdec.h"
#include "sys_trace.h"


int qdec_count_z = 0x01;
int qdec_count_x = 0x02;
int qdec_count_y = 0x03;

void (*g_qdec_irq_cb)(void);

//more func add
__WEAK__ void hal_qdec_isr(void)
{
	uint32_t interStatus;
	uint32_t count;
	interStatus = hwp_qdec->qdec_isr.v;

	co_printf("Qdec status %x\r\n", interStatus);
	if(interStatus&1<<8)        //Mask of Z position counter event interrupt
	{
		hwp_qdec->qdec_icr.b.z_pos_cnt_event = 1;
		count = hwp_qdec->qdec_z_pos_cnt.v;
		
		if(qdec_count_z < count)
		{
			co_printf("Z GO:%d,%d\r\n", count, qdec_count_z);
		}
        else 
		{
			co_printf("Z back:%d,%d\r\n", count, qdec_count_z);
		}
		qdec_count_z = count;
				
	}
	
	if(interStatus&1<<2)        //Mask of x position counter event interrupt
	{
		hwp_qdec->qdec_icr.b.x_pos_cnt_event = 1;
		count = hwp_qdec->qdec_x_pos_cnt.v;
		
		if(qdec_count_x < count)
		{
			co_printf("X GO:%d,%d\r\n", count, qdec_count_x);
		}
        else
		{
			co_printf("X back:%d,%d\r\n", count, qdec_count_x);
		}
		qdec_count_x = count;				
	}
	
	if(interStatus&1<<5)        //Mask of y position counter event interrupt
	{
		hwp_qdec->qdec_icr.b.y_pos_cnt_event = 1;
		count = hwp_qdec->qdec_y_pos_cnt.v;
		
		if(qdec_count_y < count)
		{
			co_printf("Y GO:%d,%d\r\n", count, qdec_count_y);
		}
        else
		{
			co_printf("Y back:%d,%d\r\n", count, qdec_count_y);
		}
		qdec_count_y = count;				
	}
    if(interStatus&1<<8)        //Mask of Z position counter event interrupt
	{
		hwp_qdec->qdec_icr.b.z_pos_cnt_event = 1;
		//count = hwp_qdec->qdec_z_pos_cnt.v;
    }
    if(interStatus&1<<2)        //Mask of x position counter event interrupt
	{
		hwp_qdec->qdec_icr.b.x_pos_cnt_event = 1;
		//count = hwp_qdec->qdec_x_pos_cnt.v;
    }
    if(interStatus&1<<5)        //Mask of y position counter event interrupt
	{
		hwp_qdec->qdec_icr.b.y_pos_cnt_event = 1;
		//count = hwp_qdec->qdec_y_pos_cnt.v;
    }
        
    if(g_qdec_irq_cb != NULL)
    {
        g_qdec_irq_cb();
    }
    
	NVIC_ClearPendingIRQ(QDEC_IRQn);
}
void hal_qdec_irq_open(uint32_t int_mask,void(*qdec_out_cb)(void))
{
	hwp_qdec->qdec_imr.v = int_mask;
	hwp_qdec->qdec_icr.v = 0x00;
    g_qdec_irq_cb = qdec_out_cb;
    
	NVIC_ClearPendingIRQ(QDEC_IRQn);
	NVIC_SetPriority(QDEC_IRQn, 2);
    
	NVIC_EnableIRQ(QDEC_IRQn);
	NVIC_SetVector(QDEC_IRQn, (uint32_t)hal_qdec_isr);
//	hal_irq_func_set(QDEC_IRQn,qdec_handle);
}

uint8_t hal_qdec_init(const qdec_dec_init_params_t* qdec_init_params, uint8_t qdec)
{
	if(qdec & HAL_QDEC_X)
	{
		hwp_qdec->qdec_ctrl0.b.x_mode = qdec_init_params->chx_sel.qdec_mode;
	}

	if(qdec & HAL_QDEC_Y)
	{
		hwp_qdec->qdec_ctrl0.b.y_mode = qdec_init_params->chy_sel.qdec_mode;
	}

	if(qdec & HAL_QDEC_Z)
	{
		hwp_qdec->qdec_ctrl0.b.z_mode = qdec_init_params->chz_sel.qdec_mode;
	}
	
	hwp_qdec->qdec_ctrl0.b.clk_div       = qdec_init_params->qdec_clockdiv.clock_div;
	hwp_qdec->qdec_ctrl0.b.clk_div_ld_en = qdec_init_params->qdec_clockdiv.clock_div_en;
	
	hwp_qdec->qdec_ctrl0.b.debounce_en              = qdec_init_params->debounce_clockdiv.clock_en;
	hwp_qdec->qdec_ctrl0.b.debounce_clk_div         = qdec_init_params->debounce_clockdiv.clock_div;
	hwp_qdec->qdec_ctrl0.b.debounce_clk_div_ld_en   = qdec_init_params->debounce_clockdiv.clock_div_en;
	
	if(qdec_init_params->qdec_events_count_to_trigger_interrupt.qdec_events_count_x)
	{
		hwp_qdec->qdec_ctrl1.b.x_event_th = qdec_init_params->qdec_events_count_to_trigger_interrupt.qdec_events_count_x;
		
	}

	if(qdec_init_params->qdec_events_count_to_trigger_interrupt.qdec_events_count_y)
	{
		hwp_qdec->qdec_ctrl1.b.y_event_th = qdec_init_params->qdec_events_count_to_trigger_interrupt.qdec_events_count_y;
		
	}

    if(qdec_init_params->qdec_events_count_to_trigger_interrupt.qdec_events_count_z)
    {
    	hwp_qdec->qdec_ctrl1.b.z_event_th = qdec_init_params->qdec_events_count_to_trigger_interrupt.qdec_events_count_z;
    }	

    hwp_clk_rst->apb0_clk_enable_cfg.b.reg_qdec_pclk_en = 1;
    return TRUE; 
}

uint32_t hal_qdec_get_int_status(void)
{
    uint32_t status = 0;
    status = hwp_qdec->qdec_isr.v;
    return status;
}
void hal_qdec_start(uint8_t qdec)
{ 
    if(qdec & HAL_QDEC_X)
    {
        hwp_qdec->qdec_ctrl0.b.x_en = 1;			
    }

    if(qdec & HAL_QDEC_Y)
    {
        hwp_qdec->qdec_ctrl0.b.y_en = 1;			
    }

    if(qdec & HAL_QDEC_Z)
    {
        hwp_qdec->qdec_ctrl0.b.z_en = 1;	
    }
    
} 


void hal_qdec_stop(uint8_t qdec)
{
    if(qdec == HAL_QDEC_X)
    {
    	hwp_qdec->qdec_ctrl0.b.x_en = 0;
    }
    else if(qdec == HAL_QDEC_Y)
    {
        hwp_qdec->qdec_ctrl0.b.y_en = 0;
    }
    else if(qdec == HAL_QDEC_Z)
    {
        hwp_qdec->qdec_ctrl0.b.z_en = 0;
    }
}


uint16_t hal_qdec_get_cnt_value(uint8_t qdec)
{
    uint16_t count =0;
    
    if(qdec == HAL_QDEC_X)
    {
        count = hwp_qdec->qdec_x_pos_cnt.v;
    }
    else if(qdec == HAL_QDEC_Y)
    {
        count = hwp_qdec->qdec_y_pos_cnt.v;
    }
    else if(qdec == HAL_QDEC_Z)
    {
        count = hwp_qdec->qdec_z_pos_cnt.v;
    }
    return count;
}

