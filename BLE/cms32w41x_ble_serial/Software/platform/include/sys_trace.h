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
 * @file    sys_trace.h
 *
 * @brief    -
 *
 *****************************************************************************
*/

#ifndef __SYS_TRACE_H__
#define __SYS_TRACE_H__

enum SYS_LOG_LEVEL
{
    LOG_LEVEL_NONE      = 0,
    LOG_LEVEL_ERR       = 1,
    LOG_LEVEL_DBG       = 2,
    LOG_LEVEL_INFO      = 3,
};

enum SYS_LOG_MODULE
{
    LOG_MOD_HAL         = BIT0,
    LOG_MOD_AUDIO       = BIT1,
    LOG_MOD_MEM         = BIT2,
    LOG_MOD_OSAPI       = BIT3,
    LOG_MOD_NVRAM       = BIT4,
    LOG_MOD_TIMER       = BIT5,
    LOG_MOD_MSG         = BIT6,
    LOG_MOD_CHARGER     = BIT7,
    LOG_MOD_GPKEY       = BIT8,
    LOG_MOD_APP         = BIT9,
    LOG_MOD_USR         = BIT10,

    LOG_MOD_ALL         = 0xFFFF,
};

#ifdef SYS_DEBUG

#define SYS_ASSERT_ERR(cond, param)                             \
    do {                                                        \
        if (!(cond)) {                                          \
              co_msg_t msg = {                                  \
              SYS_MSG_ASSERT_IND,                               \
              param,                                            \
              (uint32_t)__FUNCTION__,                           \
              (uint32_t)__builtin_return_address(0)};           \
              co_msg_enqueue(&msg);                             \
        }                                                       \
    } while(0)


/**
 **************************************************************************************
 * @brief  sys_log_module_init is used to start/stop advertising, 
            ble_set_advertising_parameter should be called first before this API
 *          be called.
 *
 * @param  enable, see enum BLE_ADV_ENABLE_ENUMERATION.
 *
 * @return BT_ERR_SUCCESS indicates set advertising parameters successfully.
 *         BT_ERR_NULL_POINTER indicates parameter adv is NULL.
 *         BT_ERR_INVALID_PARAM indicates at least one of member in adv was invalid. 
 *************************************************************************************
 */
void sys_log_module_init(uint8_t level, uint16_t module);

void sys_log_print(uint8_t level, uint16_t module, const char* fmt, ...);

void co_printf(const char* fmt, ...);

void co_printf_n(const char* str, uint8_t n);

void co_dump(uint8_t* data, uint16_t length);

#else

#define sys_log_module_init(a, b)
#define sys_log_print(a, b, c,...)
#define co_printf(fmt,...)
#define co_printf_n(a, b)
#define co_dump(a, b)

#define SYS_ASSERT_ERR(a, b)

#endif

#endif

