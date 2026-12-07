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
 * @file    co_sleep.c
 *
 * @brief    -
 *
 *****************************************************************************
*/

#include "co_types.h"
#include "co_sleep.h"
#include "co_timer.h"
#include "co_mem.h"
#include "co_event.h"
#include "co_msg.h"

#include "sys_trace.h"
#include "board.h"
#include "board_cfg.h"

#include "hal_irq.h"
#include "hal_lps.h"
#include "hal_gpio.h"
#include "hal_watchdog.h"
#include "hal_sys.h"
#include "hal_charger.h"

#include "bt_ctrl_api.h"


typedef struct
{
    uint32_t        mod_active_req;
}co_sleep_ctrl_t;

co_sleep_ctrl_t g_co_sleep_ctrl;

void co_sleep_prevent_sleep(uint32_t module, bool set)
{
    if(set)
    {
        g_co_sleep_ctrl.mod_active_req |= module;
    }
    else
    {
        g_co_sleep_ctrl.mod_active_req &= ~module;
    }
}

uint8_t co_sleep_enter(void)
{
    uint8_t     status;
    co_sleep_ctrl_t *p_ctrl = &g_co_sleep_ctrl;
    const board_sys_cfg_t * cfg = board_get_sys_config();

    if(bt_ctrl_is_waking_up() || co_lptimer_is_coming())
    {
        return CO_NO_SLEEP;
    }

    if(co_event_is_pending() || p_ctrl->mod_active_req)
    {
        return CO_NO_SLEEP;
    }

    status = bt_ctrl_sleep();

    if( status )
    {
        if(status == CO_DEEP_SLEEP)
        {
            //gpio sleep config and gpio wakeup config.
            hal_sys_gpio_sleep_config();
            hal_watchdog_close();
        }

        hal_lps_enter(status, 0);

        if(status == CO_DEEP_SLEEP)
        {
            if(cfg->heap_no_ret)
            {
                co_mem_init();
            }

            board_setup(true);
            hal_sys_gpio_wakeup_config();
            co_timer_wakeup_init();

            if(!hal_lps_retention_check())
            {
                co_printf("retention check failed\n\r");
                // to restart system.
                hal_sys_restart(HAL_SYS_RESTART_FAST);
            }

            SYS_ASSERT_ERR(hal_sys_is_stack_corrupted(), 0);
        }
    }
    return status;
}

void co_sleep_init(void)
{
    hal_lps_config_t lps_cfg;
    co_sleep_ctrl_t *p_ctrl = &g_co_sleep_ctrl;
    const board_sys_cfg_t * cfg = board_get_sys_config();

    p_ctrl->mod_active_req = true;

    lps_cfg.power_mode = 1;
    lps_cfg.twext = 2;
    lps_cfg.lps_enter_callback = NULL;
    lps_cfg.lps_exit_callback = hal_sys_set_offset_base_temperature;
    lps_cfg.min_sleep_dur = 20;
    lps_cfg.auto_cali_time = BOARD_AUTO_CALI_TIME;
	lps_cfg.extern_32k_en = hal_sys_is_using_extern_32k();

    lps_cfg.start_latency = 2;
    
    if( lps_cfg.extern_32k_en )
    {
        lps_cfg.lpclk_drift = BOARD_EXTERN_32K_DRIFT;
        lps_cfg.twosc       = BOARD_TWOSC_EXT32K_VALUE;
        lps_cfg.rdy_time    = BOARD_RDY_TIME_EXT32K_VALUE;
        lps_cfg.dsleep_time = BOARD_SLEEP_SUB_EXT32K_VALUE;
    }
    else
    {
        lps_cfg.lpclk_drift = BOARD_LPO_DRIFT;
        lps_cfg.twosc       = BOARD_TWOSC_LPO32K_VALUE;
        lps_cfg.rdy_time    = BOARD_RDY_TIME_LPO32K_VALUE;
        lps_cfg.dsleep_time = BOARD_SLEEP_SUB_LPO32K_VALUE;
    }

    lps_cfg.dcdc_vout_bit = 15;
    lps_cfg.xtal_vamp_bit = 15;
    //lps_cfg.vrtc_vbit_lp = 0x4;

    hal_lps_init(&lps_cfg);
}

void co_sleep_hibernate(void)
{
    const board_sys_cfg_t * cfg = board_get_sys_config();

    HAL_SYS_DISABLE_IRQ();

    hal_sys_gpio_sleep_config();

    if(cfg->wakeup_src_flag & WAKEUP_SRC_CHARGER_FLAG)
    {
        hal_lps_gpio_wakeup_config(cfg->charger_io, 1, 0, NULL);

        hal_sys_charger_finished();
        hal_sys_charger_enable_detect();
    }

    hal_lps_enter(CO_HIBERNATION, 0);
}

uint32_t co_sleep_get_wakeup_status(void)
{
    return (hal_lps_get_wakeup_source() >> 24);
}

uint8_t co_sleep_get_wakeup_gpio(void)
{
    uint32_t status = hal_lps_get_wakeup_source() & 0xFFFFFF;
    
    for(int i = 0; i < GPIO_NUM_RESERVED; i++)
    {
        if( (1 << i) & status )
        {
            return i;
        }

        if(i == 14)
        {
            //skip gpio14~gpio19.
            i = 19;
        }
    }

    return 0xff;
}


