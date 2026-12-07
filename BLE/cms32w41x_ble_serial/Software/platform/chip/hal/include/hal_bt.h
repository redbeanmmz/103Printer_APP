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
 * @file    hal_bt.h
 *
 * @brief    -
 *
 *****************************************************************************
*/

#ifndef __HAL_BT_H__
#define __HAL_BT_H__

enum HAL_BT_MODE_TYPE
{
    HAL_BT_HCI_MODE     = 0,
    HAL_BT_MCU_MODE     = 1
};

/**************************************************************************************
* @brief  open bt master clock acorrding to XTAL type.
*
* @param  mode, see @enum HAL_BT_MODE_TYPE.
*
* @param  tx_power, the power level used when trasmit data.
*
* @return RF calibration value.
**************************************************************************************/
void* hal_bt_enable(uint8_t mode, int8_t tx_power);

/**************************************************************************************
* @brief  hal_bt_change_tx_power is used to chage TX power value.
*
* @param  tx_power, new TX power value to be set.
*
* @return none.
**************************************************************************************/
void hal_bt_change_tx_power(int8_t tx_power);

void hal_bt_enable_single_tone(uint8_t enable, uint8_t pkt_type);

void hal_bt_change_tx_power_level(uint8_t powerl);

#endif


