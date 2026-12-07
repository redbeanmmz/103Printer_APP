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
 * @file    hal_keyboard.h
 *
 * @brief    -
 *
 *****************************************************************************
*/

#ifndef __HAL_KEYBOARD_H__
#define __HAL_KEYBOARD_H__

enum KEYBOARD_INTERRUPT
{
	KP_EVT0_IRQ = 1,
	KP_EVT1_IRQ = 2,
	KP_ITV_IRQ  = 4,	
};

typedef struct
{
	uint16_t    kp_out;
	uint16_t    kp_in;
	uint8_t     debounceTime;
	uint8_t     kp_itv_time;
	uint8_t     kp_in_polarity;
	uint8_t     kp_out_polarity;
}keyboard_config_t;

/**
**************************************************************************************
* @brief  Inital keyboard module
* @param  keyboard:parameters
* @return none
**************************************************************************************
*/
void hal_keyboard_init(keyboard_config_t keyboard);

/**
**************************************************************************************
* @brief  set keyboard irq parameters
* @param  keyboard_mask:irq mask
					keyboard_handler: interrupt handler
* @return none
**************************************************************************************
*/
void hal_keyboard_irq(uint32_t keyboard_mask, uint32_t keyboard_handler);

/**
**************************************************************************************
* @brief  keyboard enable or disable
* @param  en:1 enable 0 disable	
* @return none
**************************************************************************************
*/
void hal_keyboard_enable(bool en);

/**
**************************************************************************************
* @brief  set scan mode and in&out line mask
* @param  mode:1 full scan mode 0 bypass full scan mode
					in_mask:input line mask
					out_mask:output line mask
* @return none
**************************************************************************************
*/
void hal_keyboard_scan_mode(uint8_t mode,uint8_t in_mask,uint8_t out_mask);


uint32_t hal_keyboard_get_status(void);

uint32_t hal_keyboard_get_irq_cause(void);

uint16_t hal_keyboard_get_key_value(uint8_t row);

void hal_keyboard_irq_open(uint32_t int_mask,void(*keyboard_out_cb)(void));

#endif /* __HAL_KEYBOARD_H__ */

