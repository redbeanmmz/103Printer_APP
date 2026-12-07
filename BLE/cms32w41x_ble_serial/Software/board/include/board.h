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
 * @file    board.h
 *
 * @brief    -
 *
 *****************************************************************************
*/

#ifndef __BOARD_H__
#define __BOARD_H__

#define INVALID_PIN_NUM         0xFF

#define WD_TICKS_ONE_SEC        (32768)           

enum BLE_TX_POWER_LEVEL_TYPE
{
    BLE_TX_POWER_7DB        = 7,
    BLE_TX_POWER_4DB        = 4,
    BLE_TX_POWER_0DB        = 0,
    BLE_TX_POWER_NEG_5DB    = -5,
    BLE_TX_POWER_NEG_10DB   = -10,
    BLE_TX_POWER_NEG_15DB   = -15,
    BLE_TX_POWER_NEG_20DB   = -20,
    BLE_TX_POWER_NEG_30DB   = -30,
};

/*wakeup source besides bt.*/
enum BOARD_EXT_WAKEUP_SRC_TYPE
{
    WAKEUP_SRC_NULL_FLAG        = 0,
    WAKEUP_SRC_KEYPAD_FLAG      = 0x0001,
    WAKEUP_SRC_RTC_FLAG         = 0x0002,
    WAKEUP_SRC_CHARGER_FLAG     = 0x0004,
    WAKEUP_SRC_LPCOMP_FLAG      = 0x0008,

    WAKEUP_SRC_GPIO_AUTO_LVL    = 0x8000,
};

enum BOARD_LP_GPIO_STATE_TYPE
{
    LP_GPIO_PULL_DOWN           = 0,

    LP_GPIO_PULL_UP             = 1,

    LP_GPIO_PULL_NONE           = 2,

    /*only used for gpio4 or gpio9*/
    LP_GPIO_OUTPUT              = 3,

    LP_GPIO_POWERDOWN           = 4,

	LP_GPIO_DYNAMIC				= 5,
};

enum BOARD_WATCHDOG_RESET_CAUSE
{
    RESET_CAUSE_SYS_FAULT       = 1,

    RESET_CAUSE_SYS_ASSERT      = 2,
};

typedef struct
{
    uint8_t     pin_num;
    
    /*pad functional selection, 0~9 and 17*/
    uint8_t     fun_sel;

    /*pull none/up/down selection, see @enum HAL_GPIO_PULL_TYPE*/
    uint8_t     pull_value;

    /*pull down/up value force selcetion; 1, use pull_value
      0, use functional pu/pd*/
    uint8_t     pull_force;

    /*registor adjust control bits, value range 0~3, 0:167K, 3:12K*/
    uint8_t     registor;

    /*drive strength, value range:0~3*/
    uint8_t     drv_strength;

    /*power up;  0, power down, 1, power up.*/
    uint8_t     power_up;

    /*non-wakeup IO sleeping state, see @enum BOARD_LP_GPIO_STATE_TYPE*/
    uint8_t     lp_pull_state;
}board_iomux_cfg_t;

typedef struct
{
    /*bitmap for wakeup gpio pin number.*/
    uint32_t    wakeup_gpio_bitmap;

    uint32_t    wakeup_level_bitmap;

    /*specifies external wakeup source.*/
    uint32_t    wakeup_src_flag;

    bool        use_dcdc_mode;

    bool        use_capless_mode;

    uint8_t     charger_io;

    bool        use_charger;

    /*bitmap for no retention memory blocks*/
    uint8_t     mem_off_bitmap;

    /*CO_MEM module used but no retention 
        should set to true, or else set to false*/
    bool        heap_no_ret;

    /*valid range was 0 ~ 0x0F*/
    uint8_t     xtal_cap_coarse;

    /*valid range was 0 ~ 0x3f*/
    uint8_t     xtal_cap_fine;

    /*if detect 32K enabled, extern_32k_en would be ignored.*/
    bool        detect_32k_en;

    /*valid range was false ~ true*/
    bool        extern_32k_en;
    
    bool        extern_32k_auto_switch_en;
    
    uint16_t    extern_32k_drift;
    
    uint16_t    lpo_drift;
    
    /*valid range was 0 ~ 0xffffffff*/
    uint32_t    auto_cali_time;
 
    /*low power compare pin*/
    uint8_t     lpcomp_pin;
    
    uint8_t     reference_type;
    
    uint8_t     lpcomp_intr_type;
    
    uint16_t    lpcomp_vref_level;
    
    /*backup efuse info address*/
    uint32_t    backup_efuse_addr;

    bool        lowbat_det_en;
}board_sys_cfg_t;

typedef struct
{
    uint32_t    pattern;

    // exception type.
    uint32_t    type; 

    uint32_t    data[128];
}board_exception_t;

const board_iomux_cfg_t *board_get_iomux_config(void);

const board_sys_cfg_t *board_get_sys_config(void);

void board_setup(bool wakeup);

void board_setup_peripheral(void);

bool board_poweron_check(uint8_t gpio, uint16_t ms);

void board_sys_fault_record(uint32_t * regs);

void board_sys_assert_record(uint32_t param1, uint32_t param2, const char* fn);

#endif

