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
 * @file    fmn_pwm.h
 *
 * @brief    -
 *
 *****************************************************************************
*/

#ifndef __fmn_pwm_API_H
#define __fmn_pwm_API_H


/*****************************************************************************
 * @name       :void pwm_init(void)
 * @function   :pwm initial GPIO_8
 * @param			 :NONE
 * @retvalue   :NONE
******************************************************************************/
void drv_pwm_init(uint8_t pwm_ch, uint8_t clk_div, uint16_t pwm_period, uint16_t pwm_duty);

/*****************************************************************************
 * @name       :void pwm_close(void)
 * @function   :close/turn off pwm
 * @param			 :NONE
 * @retvalue   :NONE
******************************************************************************/
void drv_pwm_close(uint8_t pwm_ch);

/*****************************************************************************
 * @name       :void pwm_open(void)
 * @function   :open/turn on pwm
 * @param			 :NONE
 * @retvalue   :NONE
******************************************************************************/
void drv_pwm_open(uint8_t pwm_ch);

/*****************************************************************************
 * @name       :void pwm_speed(uint8_t duty)
 * @function   :set pwm duty
 * @param			 :duty, from 0 to 100
 * @retvalue   :NONE
******************************************************************************/
void  drv_pwm_set_duty_cycle(uint8_t pwm_ch, uint16_t pwm_period, uint16_t duty);



#endif

