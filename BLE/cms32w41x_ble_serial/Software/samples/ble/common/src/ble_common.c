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
 * @file    ble_common.c
 *
 * @brief    -
 *
 *****************************************************************************
*/

#include "co_types.h"
#include "co_timer.h"

#include "bt_types.h"
#include "bt_hci.h"
#include "bt_stack_config.h"
#include "bt_stack_api.h"
#include "ble_services.h"
#include "ble_adv_api.h"

#include "hal_bt.h"

uint8_t             g_ble_tst_timer_id;

uint8_t* ble_find_adv_data_flag(uint8_t *data, uint8_t id, uint8_t len)
{
    uint8_t index = 0;

    while(index < len)
    {
        // length equals to 0
        if( data[0] == 0 )
        {
            break;
        }
        
        if( data[1] == id )
        {
            return &data[0];
        }
        index += (data[0]+1);
        data += (data[0]+1);
    }
    return NULL;
}

uint8_t* ble_find_adv_name(uint8_t *data, uint8_t len)
{
    uint8_t index = 0;

    while(index < len)
    {
        // length equals to 0
        if( data[0] == 0 )
        {
            break;
        }
        
        if( (data[1] == ADTYPE_LOCAL_NAME_COMPLETE) || (data[1] == ADTYPE_LOCAL_NAME_SHORT) )
        {
            return &data[0];
        }
        index += (data[0]+1);
        data += (data[0]+1);
    }
    return NULL;
}

void ble_enable_single_tone_test(uint8_t enable, int power, uint8_t chn)
{
    uint8_t pkt_type = 4;

    if( enable )
    {
        hal_bt_change_tx_power_level(power);
        hci_remove_rsvd_activity();
        hci_le_enhanced_transmitter_test(chn, 37, pkt_type, 1);
    }
    else
    {
        hci_le_test_end();
        hci_remove_rsvd_activity();
    }
    
    hal_bt_enable_single_tone(enable, pkt_type);
}

void ble_rf_test_timer_cb(void* arg)
{
    hci_le_test_end();
    g_ble_tst_timer_id = 0;
}

uint8_t ble_test_end(void)
{
    if( g_ble_tst_timer_id != 0 )
    {
        co_timer_delete(g_ble_tst_timer_id);
        g_ble_tst_timer_id = 0;
    }
    return hci_le_test_end();
}

uint8_t ble_enable_rx_test(uint8_t chn, uint32_t ms_timeout)
{
    uint8_t ret;
    
    if(chn > 39)
    {
        return CO_ERR_INVALID_PARAM;
    }
    
    hci_remove_rsvd_activity();
    ret = hci_le_enhanced_receiver_test(chn, 1, 0);

    g_ble_tst_timer_id = co_timer_create(ms_timeout, NULL, CO_TIMER_ONE_SHOT, ble_rf_test_timer_cb);

    return ret;
}

uint8_t ble_enable_tx_test(uint8_t chn, uint8_t pkt_len, uint8_t pkt_type, uint32_t ms_timeout)
{
    uint8_t ret;
    
    if(chn > 39 || pkt_type > 7)
    {
        return CO_ERR_INVALID_PARAM;
    }

    hci_remove_rsvd_activity();
    ret = hci_le_enhanced_transmitter_test(chn, pkt_len, pkt_type, 1);
    g_ble_tst_timer_id = co_timer_create(ms_timeout, NULL, CO_TIMER_ONE_SHOT, ble_rf_test_timer_cb);

    return ret;
}





