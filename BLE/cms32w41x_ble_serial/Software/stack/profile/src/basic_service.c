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
 * @file    basic_service.c
 *
 * @brief    -
 *
 *****************************************************************************
*/


#include "bt_types.h"
#include "bt_config.h"
#include "bt_stack_api.h"
#include "co_types.h"

#include "ble_cli_api.h"
#include "ble_srv_api.h"
#include "ble_uuid_def.h"

typedef struct
{
	//u_int16     min_conn_interval;
	//u_int16     max_conn_interval;
	//u_int16     slave_latency;
	//u_int16     conn_timeout;
    u_int8      value[8];
}gatt_chara_pcp_t;

typedef struct
{
	//u_int16 startHandle;
	//u_int16 endHandle;
	u_int8 handle[4];
}gatt_chara_sc_t;


char     gap_dn[240];
u_int8   gap_appear[2];
gatt_chara_pcp_t gap_conn_param;


//GAP service definition
GATT_DEF_SERVICE(gap_service, UUID_SERVICE_GENERIC_ACCESS);

GATT_DEF_SHORT_CHARACTER(gap_dn, UUID_CHARA_DEVICE_NAME, ATT_CHARA_PROP_READ|ATT_CHARA_PROP_WWP);
GATT_DEF_SHORT_CHARACTER(gap_appear, UUID_CHARA_APPEARANCE, ATT_CHARA_PROP_READ);
GATT_DEF_SHORT_CHARACTER(gap_conn_param, UUID_CHARA_CONN_PARAMS, ATT_CHARA_PROP_READ);


u_int8 gatt_device_name_write_cb(void* param, u_int32 b_read)
{
    int i = 0;
    u_int8 cmd[6] = {'R', 'D', 'M', 'E', 'M', ':'};

    for(; i < 6; i++)
    {
        if(cmd[i] != gap_dn[i])
        {
            break;
        }
    }

    if(i >= 6)
    {
        u_int32  addr= strtoul(gap_dn + 6, NULL, 16);
        memcpy(gap_dn, (u_int8*)addr, sizeof(gap_dn));
        ble_update_attribute_value_length(GATT_GET_CHAR_VALUE_HANDLE(gap_dn), sizeof(gap_dn));
    }

    return 0;
}

static const gatt_attribute_t g_gap_service[] =
{
    GATT_DECLARE_SERVICE(gap_service),

    //device name characteristic
    GATT_DECLARE_CHARACTER(gap_dn),
    GATT_DECLARE_CHAR_VALUE(gap_dn, GATT_READABLE | GATT_WRITEABLE, UUID_CHARA_DEVICE_NAME, GATT_FMT_VARIABLE_LENGTH|GATT_FMT_INITIAL_LEN(0)|GATT_FMT_WRITE_NOTIFY, gatt_device_name_write_cb),

    //appearance Characteristic
    GATT_DECLARE_CHARACTER(gap_appear),
    GATT_DECLARE_CHAR_VALUE(gap_appear, GATT_READABLE, UUID_CHARA_APPEARANCE, 0, NULL),

    //connection parameters characteristic
    GATT_DECLARE_CHARACTER(gap_conn_param),
    GATT_DECLARE_CHAR_VALUE(gap_conn_param, GATT_READABLE, UUID_CHARA_CONN_PARAMS, 0, NULL),
};

//gatt service
GATT_DEF_SERVICE(gatt_service, UUID_SERVICE_GENERIC_ATTRIBUTE);

GATT_DEF_SHORT_CHARACTER(gatt, UUID_CHARA_SERVICE_CHANGE, ATT_CHARA_PROP_INDICATE|ATT_CHARA_PROP_READ);
//GATT_DEF_SHORT_CHARACTER(srv_feature, UUID_CHARA_SERVER_SUPPORTED_FEATURE, ATT_CHARA_PROP_READ);


gatt_chara_sc_t     gatt_sc_value       = {0};
gatt_chara_ccb_t    gatt_sc_char_cfg[1] = {0};
//const static u_int8 gatt_srv_feature = 1;

const gatt_attribute_t g_gatt_service[] =
{
    GATT_DECLARE_SERVICE(gatt_service),

    GATT_DECLARE_CHARACTER(gatt),
    GATT_DECLARE_CHAR_VALUE(gatt_sc_value, 0, UUID_CHARA_SERVICE_CHANGE, 0, NULL),
    GATT_DECLARE_CHAR_DSCR(gatt_sc_char_cfg, GATT_READABLE|GATT_WRITEABLE, GATT_UUID_CLIENT, 0, NULL),

//    GATT_DECLARE_CHARACTER(srv_feature),
//    GATT_DECLARE_CHAR_VALUE(gatt_srv_feature, GATT_READABLE, UUID_CHARA_SERVER_SUPPORTED_FEATURE, 0, NULL),
};


//TX power service.
u_int8  tx_pwr_lvl = 4;
GATT_DEF_SERVICE(txpower_service, UUID_SERVICE_TX_POWER);

GATT_DEF_SHORT_CHARACTER(tx_pwr_lvl, UUID_CHARA_TX_POWER_LEVEL, ATT_CHARA_PROP_READ);

const gatt_attribute_t g_tx_power_service[] =
{
    GATT_DECLARE_SERVICE(txpower_service),

    GATT_DECLARE_CHARACTER(tx_pwr_lvl),
    GATT_DECLARE_CHAR_VALUE(tx_pwr_lvl, GATT_READABLE, UUID_CHARA_TX_POWER_LEVEL, 0, NULL),
};


void ble_update_gatt_name(const char* name)
{
    u_int8  length = 0;

    while(*name && length < BLE_DEVICE_NAME_MAX_LENGTH)
    {
        gap_dn[length] = *name;
        name++;
        length++;
    }

    gap_dn[length] = 0;
    ble_update_attribute_value_length(GATT_GET_CHAR_VALUE_HANDLE(gap_dn), length);
}

char* ble_get_gatt_name(void)
{
    return gap_dn;
}

void ble_update_appearance(u_int16 appearance)
{
    BT_WRITE_LE_UINT16(gap_appear, appearance);
}

void ble_add_basic_service(const char* name)
{
    const app_cfg_t * cfg = ble_stack_get_app_config();

    BT_WRITE_LE_UINT16(gap_appear, cfg->gap_cfg.device_appearance);
    BT_WRITE_LE_UINT16(gap_conn_param.value, cfg->link_cfg.min_conn_intv);
    BT_WRITE_LE_UINT16(gap_conn_param.value+2, cfg->link_cfg.max_conn_intv);
    BT_WRITE_LE_UINT16(gap_conn_param.value+4, cfg->link_cfg.slave_latency);
    BT_WRITE_LE_UINT16(gap_conn_param.value+6, cfg->link_cfg.conn_timeout);

    ble_add_service((gatt_attribute_t*)g_gap_service, sizeof(g_gap_service)/sizeof(gatt_attribute_t));
    ble_add_service((gatt_attribute_t*)g_gatt_service, sizeof(g_gatt_service)/sizeof(gatt_attribute_t));
    ble_update_gatt_name(name);
}

void ble_add_tx_power_service(u_int8 tx_power_level)
{
    tx_pwr_lvl = tx_power_level;
    ble_add_service((gatt_attribute_t*)g_tx_power_service, sizeof(g_tx_power_service)/sizeof(gatt_attribute_t));
}

