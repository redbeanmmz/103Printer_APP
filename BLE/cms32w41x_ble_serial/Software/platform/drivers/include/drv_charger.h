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
 * @file    drv_charger.h
 *
 * @brief    -
 *
 *****************************************************************************
*/

#ifndef __DRV_CHARGER_H__
#define __DRV_CHARGER_H__

// choose charging level.
#define DRV_CHARGER_CURRENT_LEVEL       HAL_CHARGER_MINIMAL_LEVEL//HAL_CHARGER_MAXIMUM_LEVEL

// high-V threshold value, mV
#define DRV_CHARGER_HIGHV_THRES         5750

// pre-charging state threshold, mV
#define DRV_CHARGER_PRE_CHARGING_THRES  3000

// const current state threshold, mV
#define DRV_CHARGER_CONST_CUR_THRES     4210

// const voltage state threshold, mV
#define DRV_CHARGER_CONST_VOLT_THRES    4350

// upper battery voltage value.
#define DRV_CHARGER_ABNORMAL_VOLT       4500

#if DRV_CHARGER_CURRENT_LEVEL == HAL_CHARGER_MINIMAL_LEVEL
#define DRV_CHARGER_VS_THRES			1000
#else
#define DRV_CHARGER_VS_THRES			180
#endif

// to read each parameter every 1S.
#define DRV_CHARGER_READ_PERIOD         1

// 30 minutes
#define DRV_CHARGER_PRE_CHARGING_TIME   (30*60)
#define DRV_CHARGER_CONST_CURRENT_TIME  (120*60)
#define DRV_CHARGER_CONST_VOLT_TIME     (60*60)

uint8_t drv_charger_open(bool wakeup, uint8_t detect_io);

#endif

