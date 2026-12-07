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
 * @file    hal_keyboard.c
 *
 * @brief    -
 *
 *****************************************************************************
*/

#include "hal_common.h"
#include "hal_keyboard.h"
#include "sys_trace.h"


#define keyboard_debug_en 0

void (*g_keyboard_irq_cb)(void) = NULL;

__WEAK__ void hal_keyboard_isr(void)
{
    if(g_keyboard_irq_cb != NULL)
    {
        g_keyboard_irq_cb();
    }
    
	hwp_keypad->kp_irq_clr.b.keypad_irq_clr = 1;
	NVIC_ClearPendingIRQ(KEYBOARD_IRQn);
}

void hal_keyboard_init(keyboard_config_t  keyboard)
{
	//hwp_clk_rst->timer_clk_cfg.b.reg_keypad_clk32k_sel_en = 1;
	hal_clk_keypad_cfg(0, 0, 1);
	
	hwp_keypad->kp_ctrl1.b.kp_out_mask &= (uint16_t)(keyboard.kp_out);   // uint8_t -> uint16_t
	
	hwp_keypad->kp_ctrl1.b.kp_in_mask  &= (uint16_t)(keyboard.kp_in);    // uint8_t -> uint16_t
	
	hwp_keypad->kp_ctrl0.b.kp_itv_time = keyboard.kp_itv_time;
	hwp_keypad->kp_ctrl0.b.kp_dbn_time = keyboard.debounceTime;
	
	hwp_keypad->kp_ctrl0.b.kp_out_polarity = keyboard.kp_out_polarity;
	hwp_keypad->kp_ctrl0.b.kp_in_polarity  = keyboard.kp_in_polarity;

	hwp_keypad->kp_ctrl0.b.kp_en = 1;
}

uint32_t hal_keyboard_get_status(void)
{
    return hwp_keypad->kp_status.v;
}

uint32_t hal_keyboard_get_irq_cause(void)
{
    return hwp_keypad->kp_irq_cause.v;  
}

uint32_t hal_keyboard_get_irq_mask(void)
{
    return hwp_keypad->kp_irq_mask.v;  
}

uint16_t hal_keyboard_get_in_mask(void)
{
    return hwp_keypad->kp_ctrl1.b.kp_in_mask;  
}

uint8_t hal_keyboard_get_out_mask(void)
{
    return hwp_keypad->kp_ctrl1.b.kp_out_mask;  
}

bool hal_keyboard_get_in_polarity(void)
{
    return hwp_keypad->kp_ctrl0.b.kp_in_polarity;
}

bool hal_keyboard_get_out_polarity(void)
{
    return hwp_keypad->kp_ctrl0.b.kp_out_polarity;
}

void hal_keyboard_irq_open(uint32_t int_mask,void(*keyboard_out_cb)(void))
{
    g_keyboard_irq_cb = keyboard_out_cb;
	hwp_keypad->kp_irq_mask.v = int_mask;
    
	NVIC_ClearPendingIRQ(KEYBOARD_IRQn);
	NVIC_SetPriority(KEYBOARD_IRQn,2);

	NVIC_SetVector(KEYBOARD_IRQn,(uint32_t)hal_keyboard_isr);
	NVIC_EnableIRQ(KEYBOARD_IRQn);
}

void hal_keyboard_enable(bool en)
{
	hwp_keypad->kp_ctrl0.b.kp_en = en;
}

void hal_keyboard_scan_mode(uint8_t mode, uint8_t in_mask, uint8_t out_mask)
{
	if(mode == 1)
		hwp_keypad->kp_ctrl1.b.kp_full_scan = mode;
	else
	{
		hwp_keypad->kp_ctrl1.b.kp_full_scan = mode;
		hwp_keypad->kp_ctrl1.b.kp_in_mask = in_mask;
		hwp_keypad->kp_ctrl1.b.kp_out_mask = out_mask;
	}
}

uint16_t hal_keyboard_get_key_value(uint8_t row)
{
    uint16_t key_value=0;
    uint8_t nrow = 0x1F & row;
    switch(nrow)
    {
        case 0:
            key_value = hwp_keypad->kp_data0.v;
            break;
        case 1:
            key_value = hwp_keypad->kp_data1.v;
            break;
        case 2:
            key_value = hwp_keypad->kp_data2.v;
            break;
        case 3:
            key_value = hwp_keypad->kp_data3.v;
            break;
        case 4:
            key_value = hwp_keypad->kp_data4.v;
            break;
        case 5:
            key_value = hwp_keypad->kp_data5.v;
            break;
        default:
            break;
    }
    return (key_value & 0x1FF);
}

