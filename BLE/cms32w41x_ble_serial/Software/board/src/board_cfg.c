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
 * @file    board_cfg.c
 *
 * @brief    -
 *
 *****************************************************************************
*/

#include "co_types.h"
#include "sys_trace.h"
#include "chip_defs.h"
#include "board.h"
#include "board_cfg.h"
#include "hal_gpio.h"
#include "hal_iomux.h"
#include "hal_sys.h"
#include "hal_watchdog.h"
#include "hal_efuse.h"
#include "hal_irq.h"
#include "hal_lps.h"
#include "hal_timers.h"

#include "register.h"

#if BOARD_USE_CHARGER == 1
#include "drv_charger.h"
#endif

#include "drv_flash_api.h"

#define BOARD_SYS_CONFIG \
{ \
    .wakeup_gpio_bitmap     = BOARD_WAKEUP_GPIOS, \
    .wakeup_level_bitmap    = BOARD_GPIO_WAKEUP_LEVEL, \
    .wakeup_src_flag        = BOARD_WAKEUP_SRC, \
    .use_dcdc_mode          = BOARD_USE_DCDC_MODE, \
    .use_capless_mode       = BOARD_USE_CAPLESS_MODE, \
    .charger_io             = 14, \
    .use_charger            = BOARD_USE_CHARGER, \
    .mem_off_bitmap         = SYS_NON_RET_MEM_BLOCKS, \
    .heap_no_ret            = SYS_USE_HEAP_AND_NO_RETENTION, \
    .xtal_cap_coarse        = BOARD_XTAL_CAP_COARSE, \
    .xtal_cap_fine          = BOARD_XTAL_CAP_FINE, \
    .detect_32k_en          = false, \
    .extern_32k_en          = BOARD_USE_EXTERN_32K, \
    .extern_32k_auto_switch_en = BOARD_EXTERN_32K_LPO_AUTO_SWITCH,\
    .extern_32k_drift       = BOARD_EXTERN_32K_DRIFT,\
    .lpo_drift              = BOARD_LPO_DRIFT,\
    .auto_cali_time         = BOARD_AUTO_CALI_TIME, \
    .lpcomp_pin             = BOARD_LPCOMP_PIN, \
    .reference_type         = BOARD_LPCOMP_REFERENCE_TYPE, \
    .lpcomp_intr_type       = BOARD_LPCOMP_INTR_TYPE, \
    .lpcomp_vref_level      = BOARD_LPCOM_VREF_LEVEL, \
    .backup_efuse_addr      = BACKUP_EFUSE_BASE, \
    .lowbat_det_en          = BOARD_LOW_BATT_DETECT, \
}    

const board_iomux_cfg_t g_board_iomux_cfg[] = BOARD_IOMUX_CONFIG;

const board_sys_cfg_t   g_board_sys_cfg = BOARD_SYS_CONFIG;

const hal_gpio_cfg_t    g_board_gpio_cfg[] = BOARD_GPIO_CONFIG;

const board_iomux_cfg_t *board_get_iomux_config(void)
{
    return g_board_iomux_cfg;
}

const board_sys_cfg_t *board_get_sys_config(void)
{
    return &g_board_sys_cfg;
}

void board_setup(bool wakeup)
{
    int i = 0;

    /*to use log function, "SYS_DEBUG" should be defined*/
    if(!wakeup)
    {
        sys_log_module_init(TRACE_LEVEL, TRACE_MODULE);
        hal_watchdog_open(BOARD_WATCHDOG_TICKS);
    }

    /*basic config operations of system, like iomux config, NVIC
        Vector table relocate and so on.*/
    hal_sys_open(wakeup);

    //config all used gpio.
    //hal_gpio_module_init();

    while(g_board_gpio_cfg[i].gpio_num != INVALID_PIN_NUM)
    {
        hal_gpio_open_v2(&g_board_gpio_cfg[i], wakeup);
        i++;
    }
    
    //init general peripheral modules.
    board_setup_peripheral();

    #if BOARD_USE_CHARGER == 1
    {
        drv_charger_open(wakeup, g_board_sys_cfg.charger_io);
    }
    #endif

    hal_watchdog_enable_irq_mode(1);
}

void board_backup_efuse_info(void)
{
    const board_sys_cfg_t* cfg = &g_board_sys_cfg;
    
    if( cfg->backup_efuse_addr != 0 )
    {
        uint32_t backup_addr = FLASH_BASE + cfg->backup_efuse_addr;
        
        if( *(uint32_t*)backup_addr == 0xFFFFFFFF )
        {
            uint32_t data[2];
            hal_efuse_read(0, 63, data);
            
            HAL_SYS_DISABLE_IRQ();
            drv_flash_write(backup_addr, (uint8_t*)&data, sizeof(data));
            HAL_SYS_ENABLE_IRQ();
        }
    }
}

bool board_poweron_check(uint8_t gpio, uint16_t ms)
{
    uint32_t start_time;
    uint32_t timeout;

    // only system wakeup from logical power down.
    if( !hal_sys_is_power_on() )
    {
        return true;
    }

    //make sure hw_timer running.
    hwp_clk_rst->timer_clk_cfg.b.reg_hwtimer_clk32k_sel_en = 1;
    
    timeout    = MS_TO_TICKS(ms);
    start_time = hwp_timer->hwtimer_curval.v;
    
    if( timeout )
    {
        while(hal_gpio_read(gpio) == 0)
        {
            if( (hwp_timer->hwtimer_curval.v - start_time) > timeout )
            {
                return true;
            }
        }
        return false;
    }

    return true;
}

void board_sys_fault_record(uint32_t * regs)
{
    board_exception_t * p_rec = (board_exception_t*)SYS_RAM_BASE5;

    memset(p_rec, 0, sizeof(board_exception_t));
    p_rec->pattern = FLASH_PROGRAMMED_PATTERN;
    p_rec->type = RESET_CAUSE_SYS_FAULT;

    memcpy(p_rec->data, regs, sizeof(uint32_t)*11);

    drv_flash_unit_erase(FLASH_ERASE_SECTOR, FLASH_EXCEPTION_CODE_ADDR & (~0xFFF));

    drv_flash_write(FLASH_EXCEPTION_CODE_ADDR, (uint8_t*)p_rec, sizeof(board_exception_t));
}

void board_sys_assert_record(uint32_t param1, uint32_t param2, const char* fn)
{
    board_exception_t * p_rec = (board_exception_t*)SYS_RAM_BASE5;

    memset(p_rec, 0, sizeof(board_exception_t));
    p_rec->pattern = FLASH_PROGRAMMED_PATTERN;
    p_rec->type = RESET_CAUSE_SYS_ASSERT;

    p_rec->data[0] = param1;
    p_rec->data[1] = param2;

    strcpy((char*)&p_rec->data[2], fn);

    drv_flash_unit_erase(FLASH_ERASE_SECTOR, FLASH_EXCEPTION_CODE_ADDR & (~0xFFF));

    drv_flash_write(FLASH_EXCEPTION_CODE_ADDR, (uint8_t*)p_rec, sizeof(board_exception_t));
}


