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
 * @file    ble_common_init.h
 *
 * @brief    -
 *
 *****************************************************************************
*/

#ifndef __BLE_COMMON_INIT_H__
#define __BLE_COMMON_INIT_H__


void ble_common_init(void);

void ble_load_stack_info(void);

void ble_ota_service_init(void);

uint8_t ble_store_stack_info(void);

void ble_add_peripheral_servivce(void);

void ble_get_local_public_address(bt_addr_t *out_addr);

void ble_get_local_random_address(bt_addr_t* out_addr);

const char* ble_get_local_name(void);

void ble_set_local_name(const char* name, uint8_t name_len);

void ble_set_public_addr(bt_addr_t* addr);

uint8_t ble_get_io_cap(void);

uint8_t ble_remove_bonded_device(bt_addr_t *addr, uint8_t addr_type);

uint8_t ble_query_bond_devices(uint8_t index, bt_addr_t *addr, uint8_t* addr_type);

uint8_t* ble_find_adv_data_flag(uint8_t *data, uint8_t id, uint8_t len);

uint8_t* ble_find_adv_name(uint8_t *data, uint8_t len);

void ble_enable_single_tone_test(uint8_t enable, int power, uint8_t chn);

uint8_t ble_enable_rx_test(uint8_t chn, uint32_t ms_timeout);

uint8_t ble_enable_tx_test(uint8_t chn, uint8_t pkt_len, uint8_t pkt_type, uint32_t ms_timeout);

uint8_t ble_test_end(void);

#ifdef BLE_MESH_SUPPORT
void ble_load_mesh_info(ble_mesh_info_t* info);
#endif


#endif

