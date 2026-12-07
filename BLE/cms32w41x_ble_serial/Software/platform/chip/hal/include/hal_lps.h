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
 * @file    hal_lps.h
 *
 * @brief    -
 *
 *****************************************************************************
*/

#ifndef __HAL_LPS_H__
#define __HAL_LPS_H__


#define SYSTEM_LOWPOWER_MODE 1
#define UNIT_LOWPOWER_MODE 1
#define LOW_POWER_DEBUG 1

#define CPU_SYS_REG_SAVE_OFFSET 0x40
//system define
#define LPS_CLEAR_STATUS_TIME 2



#define __RAM_CODE__ __attribute__((section("ram_code"))) 

enum LPS_RTC_MODE
{
	LPS_RTC_INIT_MODE=0,
	LPS_RTC_CALENDER_SETTED_MODE,
	LPS_RTC_CALENDER_SYNC_MODE,
	LPS_RTC_MODE_MAX,
};
/*wakeup source index.*/
enum LPS_SRC_INDEX
{
    LPS_SRC_BT_INDEX=0,
    LPS_SRC_RTC_INDEX,
    LPS_SRC_GPIO_INDEX,
    LPS_SRC_KEYPAD_INDEX,
    LPS_SRC_AON_TIMER_INDEX,
    LPS_SRC_AON_WDT_INDEX,
    LPS_SRC_LPCOMP_INDEX,
    LPS_SRC_FREE_TIMER_INDEX,
    LPS_SRC_MAX,
};
enum lps_enter_config_status
{
	LPS_CONFIG_ERROR =0,
	LPS_CONFIG_PM1,
	LPS_CONFIG_PM2,
	LPS_CONFIG_OK,
};
enum system_state
{
    /// Some activity pending, can not enter in sleep state
    SYSTEM_ACTIVE    = 0,
    
    SYSTEM_LOW_POWER,
    
    SYSTEM_IDLE,
    
    SYSTEM_POWER_OFF,
    
    SYSTEM_STATE_MAX,
};
//base on wakeup time
enum system_power_state
{
    SYS_ACTIVE =0,

    SYS_CPU_SLEEP,
    /// Some activity pending, can not enter in sleep state
    SYSTEM_RET_DEEP_SLEEP,//retention deep sleep include register,memory...
    
    SYSTEM_RES_DEEP_SLEEP,       //system reset deep sleep,if need save data or status,need code.

    SYSTEM_HIBERNATION,          //system wake up need RTC or external IO
    
    SYSTEM_LOWPOWER_MAX,
};

typedef struct
{
    enum system_power_state sys_power_state;
    //uint8_t ana_param;
    //uint8_t mem_pd_cfg;
    //uint8_t wakeup_pin;
    //uint8_t wakeup_pin_ploarity;
//    uint32_t sleep_time;
    //uint8_t misc_param;
//    uint32_t wakeup_win_coff0;
//    uint32_t wakeup_win_coff1;
//    uint32_t nsleep_target_time;
    uint32_t nsleep_real_time;
    uint32_t mem_retention_mask;
//    uint16_t sleep_flag;
    uint32_t irq_value;
    uint32_t wakeup_src;
//    uint32_t wakeup_except_flag;//wakeup signale make system wakeup or only process except then return to sleep status.
    void (*lps_enter_callback)(void);
    void (*lps_exit_callback)(void);
}system_lowpower_env_t;

typedef struct
{
    uint16_t twosc;
	uint16_t twext;
    uint16_t rdy_time;
    uint16_t dsleep_time;
//    uint16_t sleep_flag;
    uint8_t start_latency;
    uint8_t power_mode;
	uint8_t vrtc_vbit_lp;
	uint8_t	dcdc_vout_bit;
	uint8_t ldo_vdig_vbit;
    uint16_t lpclk_drift;
    uint8_t xtal_vamp_bit;
    uint8_t extern_32k_en;
    uint8_t insleep_temp_cali_en;
    uint16_t min_sleep_dur;
    uint32_t auto_cali_time;
    
    void (*lps_enter_callback)(void);
    void (*lps_exit_callback)(void);
}hal_lps_config_t;


extern system_lowpower_env_t system_lowpower_env;
/**
 **************************************************************************************
 * @brief  	hal_lps_default_config is used to load default sleep parameters.
 *
 * @param   NULL.
 *
 * @return 	NULL.
 **************************************************************************************
 */
void hal_lps_default_config(void);
/**
 **************************************************************************************
 * @brief  	hal_lps_init is used to initial sleep parameters.
 *
 * @param   hal_lps_config_t,  sleep parameters.
 *
 * @return 	see enum lps_enter_config_status.
 **************************************************************************************
 */
void hal_lps_init(hal_lps_config_t *lps_cfg);
/**
 **************************************************************************************
 * @brief  	hal_lps_set_cb is used to set callback function when system is in sleep status.
 *
 * @param   hal_lps_enter_cb,  callback function before be into sleep status.
 *
 * @param   hal_lps_exit_cb, callback function after be out of sleep status;
 *
 * @return 	NULL.
 **************************************************************************************
 */
void hal_lps_set_cb(void(*hal_lps_enter_cb)(void),void(*hal_lps_exit_cb)(void));
/**
 **************************************************************************************
 * @brief  	hal_lps_bt_wakeup_config is used to config IO status in sleep period.
 *
 * @param   ext_wake_en, false disable,true enable .
 *
 * @return 	status.
 **************************************************************************************
 */
uint8_t hal_lps_bt_wakeup_config(bool ext_wake_en);
/**
 **************************************************************************************
 * @brief  	hal_lps_gpio_wakeup_config is used to config IO status in sleep period.
 *
 * @param   gpio,  IO port number.
 *
 * @param   wakeup_polarity, 0, ;
 *
 * @param   sleep_ret_mode, 0, ;
 *
 * @param   hal_lps_wakeup_cb, ;
 *
 * @return 	status.
 **************************************************************************************
 */
uint8_t hal_lps_gpio_wakeup_config(uint8_t gpio,bool wakeup_polarity, bool sleep_ret_mode,void(*hal_lps_wakeup_cb)(void));
/**
 **************************************************************************************
 * @brief  	hal_lps_enter is used to enter into sleep period.
 *
 * @param   lps_mode,  mode.
 *
 * @param   bt_ext_wakeup_en, false, disable; true, enable;
 *
 * @return 	sleep time.
 **************************************************************************************
 */
uint32_t hal_lps_enter(uint8_t lps_mode,uint8_t bt_ext_wakeup_en);
/**
 **************************************************************************************
 * @brief  	hal_lps_wakeup is used to config register out of sleep period.
 *
 * @param   NULL.
 *
 * @return 	NULL.
 **************************************************************************************
 */
void hal_lps_wakeup(void);
/**
 **************************************************************************************
 * @brief  	hal_lps_clear_wakeup_status is used to clear status when out of sleep period.
 *
 * @param   waittime,  time.
 *
 * @param   wakeup_index, wakeup source;
 *
 * @return 	false or true.
 **************************************************************************************
 */
bool hal_lps_clear_wakeup_status(unsigned int waittime,uint8_t wakeup_index);
/**
 **************************************************************************************
 * @brief  	hal_lps_gpio_wakeup_isr is used to restore parameters when system has gpio interrupt.
 *
 * @param   NULL.
 *
 * @return 	NULL.
 **************************************************************************************
 */
void hal_lps_gpio_wakeup_isr(void);

/**
 **************************************************************************************
 * @brief  	hal_lps_get_wakeup_source is used to get wakeup source.
 *
 * @param   none;
 *
 * @return 	wakeup status bitmap as following list:
 *          gpios_wakeup_status,    bit0~bit14,  gpio0 ~ gpio14.
 *          reserved1,              bit15~bit19, not used.
 *          gpios_wakeup_status_2,  bit20~bit21, gpio20 ~  gpio21.
 *          reserved0,              bit22~bit23, not used.
 *          bt_wakeup               bit24.
 *          rtc_wakeup              bit25.
 *          gpio_wakeup             bit26.
 *          keypad_wakeup           bit27.
 *          aon_timer_wakeup        bit28.
 *          aonwdt_wakeup           bit29.
 *          lpcomp_wakeup           bit30.
 *          free_timer_wakeup       bit31.
 **************************************************************************************
 */
uint32_t hal_lps_get_wakeup_source(void);

/**
 **************************************************************************************
 * @brief  	hal_lps_gpio_sleep_config is used to config IO status in sleep period.
 *
 * @param   gpio,  IO port number.
 *
 * @param   pull_state, 0, pull down; 1, pull up;
 *
 * @return 	see enum lps_enter_config_status.
 **************************************************************************************
 */
uint8_t hal_lps_gpio_sleep_config(uint8_t gpio, uint8_t pull_state);

/**
 **************************************************************************************
 * @brief  	hal_lps_free_timer_wakeup_config is used to config wakeup settings of free timer
 *
 * @param   sleeptime, a 24-bit sleep duration time.
 *
 * @return 	see enum lps_enter_config_status.
 **************************************************************************************
 */
uint8_t hal_lps_free_timer_wakeup_config(uint32_t sleeptime);

/**
 **************************************************************************************
 * @brief  	hal_lps_free_timer_get_current is used to get elapsed time in ms.
 *
 * @return 	elapsed time value in ms.
 **************************************************************************************
 */
uint32_t hal_lps_free_timer_get_current(void);

/**
 **************************************************************************************
 * @brief  	hal_lps_free_timer_open is used to open free timer.
 *
 * @return 	none
 **************************************************************************************
 */
void hal_lps_free_timer_open(uint32_t timeout);


void hal_lps_set_wk_callback(uint8_t wk_src, void(*cb)(void));

/**
 **************************************************************************************
 * @brief  	hal_lps_gpio_output is used to set/clr gpio output value, note that this API
 *                ONLY used for GPIO4/GPIO9.
 * @param   gpio, the gpio number which gpio to be set/clr.
 *
 * @param   level, 1: output high level, 0: output low level.
 *
 * @return  none.
 **************************************************************************************
 */
void hal_lps_gpio_output(uint8_t gpio, uint8_t level);

void hal_lps_set_sw_rsvd_value(uint8_t value);

uint8_t hal_lps_get_sw_rsvd_value(void);

bool hal_lps_retention_check(void);

void hal_lps_restore_gpio(uint8_t gpio);


#endif


