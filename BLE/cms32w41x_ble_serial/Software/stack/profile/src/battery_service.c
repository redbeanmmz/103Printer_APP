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
 * @file    battery_service.c
 *
 * @brief    -
 *
 *****************************************************************************
*/

#include "co_types.h"
#include "bt_types.h"
#include "bt_stack_config.h"
#include "bt_stack_api.h"

#include "ble_uuid_def.h"
#include "ble_srv_api.h"

#include "ble_app_config.h"

#if BLE_APP_BATTERY_SERVICE_SUPPORT == 1


#define BATTERY_SERVICE_MAX_LEVEL               100


GATT_DEF_SERVICE(bas_service, UUID_SERVICE_BATTERY);

#if BLE_APP_BATTERY_LEVEL_NOTIFY_SUPPORT == 1
GATT_DEF_SHORT_CHARACTER(bas_level, UUID_CHARA_BATTERY_LEVEL, ATT_CHARA_PROP_READ | ATT_CHARA_PROP_NOTIFY);
GATT_DEF_CHAR_DSCR_CCB(bas_level, BLE_APP_MAX_SLAVE_NUM);
#else
GATT_DEF_SHORT_CHARACTER(bas_level, UUID_CHARA_BATTERY_LEVEL, ATT_CHARA_PROP_READ);
#endif

u_int8 bas_level = BATTERY_SERVICE_MAX_LEVEL;

const gatt_attribute_t bas_service[] = 
{
    GATT_DECLARE_SERVICE(bas_service),

    GATT_DECLARE_CHARACTER(bas_level),
    GATT_DECLARE_CHAR_VALUE(bas_level, GATT_READABLE, UUID_CHARA_BATTERY_LEVEL, 0, NULL),
#if BLE_APP_BATTERY_LEVEL_NOTIFY_SUPPORT == 1
    GATT_DECLARE_CHAR_DSCR_CCB(bas_level, 0, NULL)
#endif
};

void battery_service_init(void)
{
    ble_add_service(bas_service, sizeof(bas_service)/sizeof(gatt_attribute_t));
}

void battery_service_change_level(u_int8 level)
{
    if((level > BATTERY_SERVICE_MAX_LEVEL) || (bas_level == level))
    {
        return ;
    }

    bas_level = level;
    
#if BLE_APP_BATTERY_LEVEL_NOTIFY_SUPPORT == 1
    {
        int i = 0;

        for(; i < BLE_APP_MAX_SLAVE_NUM; i++)
        {
            if(bas_level_ccb[i].cfg_bits & GATT_CCB_NOTIFICATION_BIT)
            {
                ble_send_notification(bas_level_ccb[i].link_handle, GATT_GET_CHAR_VALUE_HANDLE(bas_level), &bas_level, 1);
            }
        }
    }
#endif
}

#endif

