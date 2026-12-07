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
 * @file    ble_services.h
 *
 * @brief    -
 *
 *****************************************************************************
*/

#ifndef __BLE_SERVICES_H__
#define __BLE_SERVICES_H__

/**
 **************************************************************************************
 * @brief  ble_add_basic_service is used to register gap and gatt service to attribtute
 *              database.
 * 
 * @param  name,  device name to be added into gap name characteristic.
 *
 * @return none.
 *************************************************************************************
 */
void ble_add_basic_service(const char* name);

/**
 **************************************************************************************
 * @brief  ble_update_gatt_name is used to update device name into GAP service, DN charcteristic,
 *                 note that new name should not excess 32 bytes.
 * 
 * @param  name, a pointer to new name.
 *
 * @return none.
 *************************************************************************************
 */
void ble_update_gatt_name(const char* name);

char* ble_get_gatt_name(void);


/**
 **************************************************************************************
 * @brief  ble_update_appearance is used to update device appearance, previous set in
 *                    project's ble_app_config.h.
 * 
 * @param  appearance, the new appearance to be set.
 *
 * @return none.
 *************************************************************************************
 */
void ble_update_appearance(u_int16 appearance);


void hid_service_init(void);
void hids_service_send_key_value(u_int8* key_value, u_int8 length);

void device_info_service_init(void);

void battery_service_init(void);


void ble_add_tx_power_service(u_int8 tx_power_level);

#endif

