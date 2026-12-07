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
 * @file    board_cfg.h
 *
 * @brief    -
 *
 *****************************************************************************
*/

#ifndef __BOARD_CFG_H__
#define __BOARD_CFG_H__

/***********************flash info and user data info*******************************/
/*2Mbit flash*/
#define FLASH_SIZE                      0x40000

/*backup address of efuse data, set to 0 if do not want backup efuse info*/
#define BACKUP_EFUSE_BASE               0 //0x3E000

/*user data base address in flash.*/
#define USER_DATA_BASE                  0x3F000

/*user data size, 4K Bytes default, should be 4K aligned.*/
#define USER_DATA_SIZE                  0x1000


/**************************basic board setup items********************************/
#define SYS_BSS_DATA_BASE               SYS_RAM_BASE1

#define SYS_BSS_DATA_SIZE               (SYS_RAM_SIZE1 + SYS_RAM_SIZE2)

#define SYS_NON_RET_MEM_BLOCKS          (SYS_RAM_BLOCK4_RET_OFF | SYS_RAM_BLOCK3_RET_OFF | SYS_RAM_BLOCK22_RET_OFF) // | SYS_RAM_BLOCK2_RET_OFF) ////SYS_RAM_BLOCK3_RET_OFF

#define SYS_MEM_HEAP_BASE               SYS_RAM_BASE4

#define SYS_MEM_HEAP_SIZE               SYS_RAM_SIZE4

#define SYS_USE_HEAP_AND_NO_RETENTION   true

#define BOARD_USE_CAPLESS_MODE          true

#define BOARD_USE_DCDC_MODE             true

#define BOARD_AUTO_CALI_TIME            (0x7d00*3)

/*if want to use internal charger function, following option should be set to true.*/
#define BOARD_LOW_BATT_DETECT           false


/**************************low power xtal config items*****************************/
#define BOARD_USE_EXTERN_32K            false

#define BOARD_EXTERN_32K_LPO_AUTO_SWITCH false

#define BOARD_EXTERN_32K_DRIFT          300

#define BOARD_LPO_DRIFT                 1600

#define BOARD_TWOSC_EXT32K_VALUE        30

#define BOARD_RDY_TIME_EXT32K_VALUE     5

#define BOARD_SLEEP_SUB_EXT32K_VALUE    1

#define BOARD_TWOSC_LPO32K_VALUE        30

#define BOARD_RDY_TIME_LPO32K_VALUE     5

#define BOARD_SLEEP_SUB_LPO32K_VALUE    1

#define BOARD_USE_CHARGER               0

#define BOARD_USE_CALENDER_EN           1

#define BOARD_XTAL_CAP_COARSE           ( 0x06 )

#define BOARD_XTAL_CAP_FINE             ( 0x0D )

#define BLE_TX_POWER_LEVEL              BLE_TX_POWER_0DB

//5 seconds default, max value 0xFFFFFF, set to 0 disable watchdog.
#define BOARD_WATCHDOG_TICKS            0//(20*WD_TICKS_ONE_SEC)

/**************************wakeup config*****************************************/
#define BOARD_WAKEUP_GPIOS              (1<<GPIO_10) //(1<<GPIO_21)

// bitmap for wakeup level, high level set to 1, or else set to 0
#define BOARD_GPIO_WAKEUP_LEVEL         (0)//(1<<GPIO_21)

#define BOARD_KEY_GPIO                  (0xFF)

#define BOARD_LPCOMP_PIN                10

#define BOARD_LPCOMP_REFERENCE_TYPE     0 // 0:Internal Reference 1:External Reference

#define BOARD_LPCOMP_INTR_TYPE          0 // 0: posedge or negedge; 1: posedge; 2/3: negedge;

#define BOARD_LPCOM_VREF_LEVEL          16 // reference voltage = (level/32)*3.3v  level range:1-31

// see @enum BOARD_EXT_WAKEUP_SRC_TYPE
#define BOARD_WAKEUP_SRC                (WAKEUP_SRC_NULL_FLAG) //(WAKEUP_SRC_CHARGER_FLAG)


/**************************debug config*****************************************/
#define TRACE_UART                      HAL_UART_0

// 打印机专用二进制透传口：0禁止日志写入此UART，1允许SDK原有诊断输出。
#define BOARD_TRACE_UART_LOG_ENABLE      0

// see @enum SYS_LOG_LEVEL
#define TRACE_LEVEL                     LOG_LEVEL_DBG

// see @enum SYS_LOG_MODULE
#define TRACE_MODULE                    LOG_MOD_ALL

//    {  21,      0,          1,          1,          0,          2,          1,          1},     \

//    
/*see structure board_iomux_cfg_t and docs CMS32W41x_iomux.xlsx*/
#define BOARD_IOMUX_CONFIG \
{ \
    /*gpio   func_sel    pull_value  pull_force  registor   drv_strength    pdn  lp_pull_state*/ \
    {   2,      0,          0,          0,          0,          2,          1,          1},     \
    {   3,      0,          0,          0,          0,          2,          1,          1},     \
    {   6,      0,          0,          0,          0,          2,          1,          0},     \
    {   7,      0,          0,          0,          0,          2,          1,          0},     \
    {  10,      1,          0,          0,          0,          2,          1,          1},     \
    {  11,      1,          0,          0,          0,          2,          1,          1},     \
    /*INVALID_PIN_NUM, the following line was used for termination. */                          \
    { 0xff,     0,          0,          0,          0,          0,          0,          0},     \
}

 //   {   21,         true,           0,              NULL,              0},     \

/*see structure hal_gpio_cfg_t*/
#define BOARD_GPIO_CONFIG \
{ \
    /*pin_num       input       out_value     irq callback        irq config*/ \
    /*the following line was used for termination. */           \
    { 0xff,         false,          0,              NULL,              0},     \
}


#endif

