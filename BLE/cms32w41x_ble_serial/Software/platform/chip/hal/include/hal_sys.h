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
 * @file    hal_sys.h
 *
 * @brief    -
 *
 *****************************************************************************
*/

#ifndef __HAL_SYS_H__
#define __HAL_SYS_H__

enum HAL_SYS_RESTART_TYPE
{
    /*system would be restarted, and its procdure just like power on.*/
    HAL_SYS_RESTART_NORMAL  = 0,

    /*system would be restarted but jump over the download monitor period,
        and would not send boot indicator.*/
    HAL_SYS_RESTART_FAST    = 1
};


#define ECO_VERSION_EN              1
typedef struct
{
    int8_t sys_temperature_cali_base;
    int8_t sys_temperature_ratio;
    uint32_t sys_temperature_cali_base_efuese_value;
    
	int32_t cur_temperature;
	int32_t pre_temperature;
    void (*temperature_callback)(void *);
}system_temperature_env_t;

#define TEMP_SWITCH_POINT 60
#define TEMP_HIGHT_THR 80
#define __RAM_CODE__ __attribute__((section("ram_code"))) 
enum HAL_SYS_LPO_32K_TEMP_SWITCH_TYPE
{
    HAL_SYS_LPO_32K_TEMP_SWITCH_IDLE     = 0,
    HAL_SYS_LPO_32K_TEMP_SWITCH_PRE     = 1,
    HAL_SYS_LPO_32K_TEMP_SWITCH_OK      = 2,
    HAL_SYS_LPO_32K_TEMP_SWITCH_RESV           = 3,
};
void hal_sys_set_offset_base_temperature(void);
/**
 **************************************************************************************
 * @brief  	hal_sys_open is used to relocate NVIC tabale to SRAM.
 *
 * @param  	wakeup, indicates whether exit from sleep.
 *
 * @return 	none
 **************************************************************************************
 */ 
void hal_sys_open(bool wakeup);


/**
 **************************************************************************************
 * @brief  	hal_sys_restart is used to restart the full system
 *
 * @param  	type, see enum HAL_SYS_RESTART_TYPE
 *
 * @return 	none
 **************************************************************************************
 */
void hal_sys_restart(uint8_t type);

/**
 **************************************************************************************
 * @brief  	hal_sys_enable_tick_timer is used to enable system's tick timer.
 *
 * @param  	ms, tick period to be set, unit milliseconds, and should not max than 1000
 *
 * @param   usr_cb, callback handler, would be called at each tick interrupts. 
 *
 * @return 	see @enum COMMON_ERR_CODES
 **************************************************************************************
 */
uint8_t hal_sys_enable_tick_timer(uint32_t ms, void(*usr_cb)(void));

/**
 **************************************************************************************
 * @brief  	hal_sys_disable_tick_timer is used to disable system's tick timer.
 *
 * @return 	none
 **************************************************************************************
 */
void hal_sys_disable_tick_timer(void);

/**
 **************************************************************************************
 * @brief  	hal_sys_enable_tick_counter is used to enable systick at 32M freq, and note
 *                    that the counter's range was 0~0xFFFFFF;
 * @param   enable  true, enable tick counter;  false, disable tick counter.
 *
 * @return 	none
 **************************************************************************************
 */
void hal_sys_enable_tick_counter(bool enable);

/**
 **************************************************************************************
 * @brief  	hal_sys_enable_tick_counter is used to enable systick at 32M freq, and note
 *                    that the counter's range was 0~0xFFFFFF;
 * @param   enable  true, enable tick counter;  false, disable tick counter.
 *
 * @return 	none
 **************************************************************************************
 */
uint32_t hal_sys_read_tick_count(void);

void hal_sys_xtal_param_config(uint8_t coarse, uint8_t fine);

void hal_sys_auto_temperature_cali_handler(void);//uint32_t ntime);

void hal_sys_set_parmeters_base_temperature(int32_t value);

bool hal_sys_is_power_on(void);

void hal_sys_close(void);

void hal_sys_gpio_sleep_config(void);

void hal_sys_gpio_wakeup_config(void);

uint8_t hal_lps_lpcomp_wakeup_config(void);

void hal_sys_calendar_reg_read_en(bool en);

void hal_sys_set_otu_flag(void);

bool hal_sys_is_otu_pending(void);

void hal_sys_clear_otu_flag(void);

bool hal_sys_is_using_extern_32k(void);

bool hal_sys_is_stack_corrupted(void);

#endif

