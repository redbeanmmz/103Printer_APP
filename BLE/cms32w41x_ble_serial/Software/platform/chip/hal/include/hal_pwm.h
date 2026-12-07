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
 * @file    hal_pwm.h
 *
 * @brief    -
 *
 *****************************************************************************
*/

#ifndef __HAL_PWM_H__
#define __HAL_PWM_H__

#define PERIOD (0xFFF)

// =============================================================================
// FUNCTIONS
// =============================================================================
#define HAL_CH_PWM_0   (0)
#define HAL_CH_PWM_1   (1)
#define HAL_CH_PWM_2   (2)
#define HAL_CH_PWM_3   (3)
#define HAL_CH_PWM_4   (4)
#define HAL_CH_PWM_5   (5)
#define HAL_CH_PWM_6   (6)
#define HAL_CH_PWM_7   (7)

/** This type is used to pwm  */ 
enum HAL_PWM_GP_TYPE_ALIGNED
{
    HAL_PWM_EDGE_ALIGNED = 0,
    HAL_PWM_CENTER_ALIGNED,
};
enum HAL_PWM_GP_MODE
{
    HAL_PWM_COMM_MODE = 0,
    HAL_PWM_SYNC_MODE,
};
typedef struct
{
    uint8_t  clk_source;
    uint16_t clk_div;   
}pwm_clk_t;

typedef struct
{
    uint8_t pwm_gpio;
    uint8_t  pwm_ch;
    uint16_t pwm_period;
    uint16_t duty;
    uint8_t pwm_type;
    uint8_t pwm_mode;
    //uint16_t pwm_deadtime;
    bool     invert;
}pwm_config_t;

typedef struct
{
    uint8_t pwm_gpio_coma;
    uint8_t pwm_gpio_comb;
    uint8_t  pwm_ch;
    uint16_t pwm_period;
    uint16_t duty;
    uint8_t pwm_type;
    uint8_t pwm_mode;
    uint16_t deadtime;
    bool     invert;
}pwm_com_config_t;

/**
**************************************************************************************
* @brief  pwm config function
* @param  pwm_clk: pwm clock parameters
					pwm_config:pwm configuration parameters  
* @return none
**************************************************************************************
*/
void hal_pwm_config(pwm_clk_t* pwm_clk, pwm_config_t* pwm_config);

/**
**************************************************************************************
* @brief  set pwm period ,duty
* @param  ch: pwm channel
			period:pwm period
			duty: pwm duty
* @return none
**************************************************************************************
*/
void hal_pwm_set_period_duty(uint8_t ch,uint16_t period,uint16_t duty);

/**
**************************************************************************************
* @brief  complementary pwm config function
* @param  pwm_clk: pwm clock parameters
					pwm_config:pwm configuration parameters  
* @return none
**************************************************************************************
*/
void hal_pwm_com_config(pwm_clk_t *pwm_clk, pwm_com_config_t *pwm_config);

/**
**************************************************************************************
* @brief  set pwm complementary period ,duty
* @param  ch: pwm channel
			period:pwm period
			duty: pwm duty
* @return none
**************************************************************************************
*/
void hal_pwm_com_set_period_duty(uint8_t ch,uint16_t period,uint16_t duty);

/**
**************************************************************************************
* @brief  pwm ramp function config
* @param  
* @return none
**************************************************************************************
*/
void hal_pwm_ramp_config(uint8_t high_time,uint8_t low_time,uint8_t down_step,uint8_t up_step);

/**
**************************************************************************************
* @brief  enable pwms 
* @param  pwm_ch: channel
		  mode
* @return none
**************************************************************************************
*/
void hal_pwm_oen_mode(uint8_t pwm_ch,uint8_t mode);

/**
**************************************************************************************
* @brief  enable pwms 
* @param  pwm_ch: channel
* @return none
**************************************************************************************
*/
void hal_pwm_enable(uint8_t pwm_ch);

/**
**************************************************************************************
* @brief  disable pwms 
* @param  pwm_ch: channel
* @return none
**************************************************************************************
*/
void hal_pwm_disable(uint8_t pwm_ch);

/**
**************************************************************************************
* @brief  get pwms status 
* @param  pwm_ch: channel
* @return true:active,false:inactive
**************************************************************************************
*/
bool hal_pwm_get_status(uint8_t pwm_ch);

/***
**************************************************************************************
* @brief aon sleep and aon pin function select for pwm
* @param 1  wakeup_time
*		param 2  light_time
*		param 3  vio_pu_time
* @return none
**************************************************************************************
*/
void hal_aon_sleep_pwm_init(uint32_t wakeup_time,uint32_t light_time,uint32_t vio_pu_time);

/***
**************************************************************************************
* @brief aon sleep and aon pin enable and disable for pwm
* @param  en: true enable,false disable
* @return none
**************************************************************************************
*/
void hal_aon_sleep_pmm_enable(bool en);
void hal_pwm_int_open(uint32_t int_mast,void(*pwm_out_cb)(void));
void hal_pwm_pin_remap(uint8_t pwm_remap_ch,uint8_t pwm_io);
#endif // _HAL_PWM_H_


