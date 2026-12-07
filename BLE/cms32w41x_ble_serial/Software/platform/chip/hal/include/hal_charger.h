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
 * @file    hal_charger.h
 *
 * @brief    -
 *
 *****************************************************************************
*/

#ifndef __HAL_CHARGER_H__
#define __HAL_CHARGER_H__

enum HAL_CHARGER_CURRENT_LEVEL_LIST
{
    //30ma at most.
    HAL_CHARGER_MINIMAL_LEVEL           = 0,

    // 180ma at most.
    HAL_CHARGER_MAXIMUM_LEVEL           = 1,
};


enum HAL_SYS_CHARGER_READ_TYPE
{
    HAL_SYS_CHARGER_READ_HIGH_V     = 0,
    HAL_SYS_CHARGER_READ_TEMP_V     = 1,
    HAL_SYS_CHARGER_READ_VS         = 2,
    HAL_SYS_CHARGER_READ_VBATT      = 3,
};


void hal_sys_charger_open(bool wakeup, uint8_t detect_io, void (*detect_cb)(void));

void hal_sys_charger_complete(void);

void hal_sys_charger_finished(void);

void hal_sys_charger_reopen(void);

void hal_sys_charger_set_const_volt_mode(uint8_t mode);

bool hal_sys_charger_is_disconnected(void);

uint32_t hal_sys_charger_read_parameter(uint8_t type, uint8_t finished);

void hal_sys_charger_set_current_limit(uint8_t type);

void hal_sys_charger_enable_detect(void);

void hal_sys_charger_set_currrent_level(uint8_t level);

void hal_sys_charger_set_lowv_mode(bool highv_mode);

#endif
