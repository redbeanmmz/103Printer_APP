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
 * @file    ble_common_init.c
 *
 * @brief    -
 *
 *****************************************************************************
*/

#include "co_types.h"
#include "co_event.h"
#include "co_sleep.h"
#include "co_timer.h"
#include "co_msg.h"
#include "co_rand.h"

#include "bt_types.h"
#include "bt_hci.h"
#include "bt_stack_config.h"
#include "bt_stack_api.h"
#include "ble_services.h"
#include "ble_adv_api.h"

#include "ble_mesh_api.h"

#include "bt_ctrl_api.h"

#include "sys_trace.h"
#include "board.h"
#include "board_cfg.h"
#include "hal_bt.h"
#include "hal_sys.h"
#include "nvram_api.h"

#include "ble_app_config.h"
#include "ble_common_init.h"


typedef struct
{
    ble_stack_info_t    stack_info;

    #if !defined(LIGHT_HOST_MODE)
    ble_device_entry_t  bonded_device_list[BT_MAX_BONDED_DEVICE_NUM];
    #endif
}nvram_bt_info_t;

extern void bt_ctrl_set_msg_cb(void(*cb)(void));
extern void bt_ctrl_set_host_recv_cb(int(*cb)(u_int8, u_int16, u_int16, void*, u_int8*));

nvram_bt_info_t     g_nvram_bt_info;

#if !defined(LIGHT_HOST_MODE)
const stack_cfg_t   g_bt_stack_config  = BLE_STACK_CONFIG;
const app_cfg_t     g_bt_stack_app_cfg = BLE_APP_CONFIG;
u_int8              g_bt_stack_heap[BLE_STACK_HEAP_SIZE];

static void ble_host_msg_handler(void)
{
    co_event_clear(SYS_EV_BT_HOST_MSG);
    ble_stack_msg_handler();
}

static void ble_host_msg_notify(void)
{
    co_event_set(SYS_EV_BT_HOST_MSG);
}
#endif

static void ble_core_msg_handler(void)
{
    co_event_clear(SYS_EV_BT_CORE_MSG);
    bt_ctrl_schedule();
}

static void ble_core_msg_notify(void)
{
    co_event_set(SYS_EV_BT_CORE_MSG);
}

void ble_stack_error_handler(u_int16 param1, u_int32 param2, u_int32 param3)
{
    co_msg_t msg = {SYS_MSG_STACK_ERR_IND, param1, param2, param3};

    co_msg_enqueue(&msg);
}

void ble_parse_string_address(const char *addr_str, bt_addr_t *out_addr)
{
    int count = 5;
    const char *ptemp = addr_str;

    while(count >= 0)
    {
        if(ptemp[0] == '*')
        {
            out_addr->bytes[count] = co_rand8();
            ptemp += 2;
        }
        else
        {
            if(ptemp[0] >= '0' && ptemp[0] <= '9')
                out_addr->bytes[count] = (ptemp[0] - 0x30) << 4;
            else if(ptemp[0] >= 'A' && ptemp[0] <= 'F')
                out_addr->bytes[count] = (ptemp[0] - 0x37) << 4;
            else if(ptemp[0] >= 'a' && ptemp[0] <= 'f')
                out_addr->bytes[count] = (ptemp[0] - 0x57) << 4;

            if(ptemp[1] >= '0' && ptemp[1] <= '9')
                out_addr->bytes[count] |= ptemp[1]-0x30;
            else if(ptemp[1] >= 'A' && ptemp[1] <= 'F')
                out_addr->bytes[count] |= ptemp[1]-0x37;
            else if(ptemp[1] >= 'a' && ptemp[1] <= 'f')
                out_addr->bytes[count] |= ptemp[1]-0x57;

            ptemp += 3;
        }
        count--;
    }
}

void ble_load_stack_info(void)
{
    uint8_t* addr;
    uint8_t status =  0;

    nvram_bt_info_t * nv_info = &g_nvram_bt_info;
    ble_stack_info_t* stack_info = &nv_info->stack_info;

    status = nvram_get_item_data(NVRAM_ID_BTSTACK, (uint8_t*)nv_info, sizeof(nvram_bt_info_t));

    if(status != CO_ERR_SUCCESS)
    {
        int     i = 0;
        nvram_factory_t fact;
        status = nvram_get_item_data(NVRAM_ID_FACTORY, (uint8_t*)&fact, sizeof(nvram_factory_t));

        if(status == CO_ERR_SUCCESS)
        {
            memcpy(&stack_info->public_address, fact.bt_addr, BT_ADDR_LEN);
            memcpy(stack_info->device_name, fact.bt_name, BLE_DEVICE_NAME_MAX_LENGTH);
        }
        else
        {
            /*parse string address and get default name*/
            ble_parse_string_address(BLE_DFT_PUBLIC_ADDRESS, &stack_info->public_address);
            memcpy(stack_info->device_name, BLE_DEVICE_NAME, BLE_DEVICE_NAME_MAX_LENGTH);
        }

        /*generate local csrk and irk.*/
        co_rand128(stack_info->csrk);
        co_rand128(stack_info->irk);

        //generate local static random address.
        for(i = 0; i < BT_ADDR_LEN; i++)
        {
            stack_info->random_addr.bytes[i] = co_rand8();
        }
        stack_info->random_addr.bytes[BT_ADDR_LEN-1] |= 0xC0;

        nvram_store_item_data(NVRAM_ID_BTSTACK, (uint8_t*)nv_info, sizeof(nvram_bt_info_t));
    }
    addr = stack_info->public_address.bytes;
    co_printf("local pub addr,%02x:%02x:%02x:%02x:%02x:%02x\r\n", addr[5],addr[4],addr[3],addr[2],addr[1],addr[0]);
    addr = stack_info->random_addr.bytes;
    co_printf("local random addr,%02x:%02x:%02x:%02x:%02x:%02x\r\n", addr[5],addr[4],addr[3],addr[2],addr[1],addr[0]);
}

uint8_t ble_store_stack_info(void)
{
    uint8_t status;
    nvram_bt_info_t * nv_info = &g_nvram_bt_info;

    status = nvram_store_item_data(NVRAM_ID_BTSTACK, (uint8_t*)nv_info, sizeof(nvram_bt_info_t));

    return status;
}

#ifdef BLE_MESH_SUPPORT
void ble_load_mesh_info(ble_mesh_info_t* info)
{
    uint8_t status;

    status = nvram_get_item_data(NVRAM_ID_MESH_INFO, (uint8_t*)info, sizeof(ble_mesh_info_t));
    if(status != CO_ERR_SUCCESS)
    {
        info->role = 1;

        for( int i = 0; i < 16; i++)
        {
            info->uuid[i] = (uint8_t)rand();
        }

        nvram_store_item_data(NVRAM_ID_MESH_INFO, (uint8_t*)info, sizeof(ble_mesh_info_t));
    }
}

void ble_store_mesh_info(ble_mesh_info_t* info)
{
    uint8_t status;

    status = nvram_store_item_data(NVRAM_ID_MESH_INFO, (uint8_t*)info, sizeof(ble_mesh_info_t));
    co_printf("store mesh info, status:%d\n\r", status);
}
#endif

void ble_add_peripheral_servivce(void)
{
#if BLE_APP_BATTERY_SERVICE_SUPPORT == 1
    battery_service_init();
#endif

#if BLE_APP_DEVICE_INFO_SERVICE_SUPPORT == 1
    device_info_service_init();
#endif

#if BLE_APP_HID_SERVICE_SUPPORT == 1
    hid_service_init();
#endif

#if BLE_APP_OTA_SERVICE_SUPPORT == 1
    ble_ota_service_init();
#endif
}

int hci_receive_data(u_int8 type, u_int16 handle, u_int16 length, void*arg, u_int8 *pdu)
{
    if(type == 0x04)
    {
        u_int8  event;
        //u_int8  status;
        u_int32 cmd;

        event   = pdu[0];
        //status  = pdu[2];

        if(event == HCI_EV_COMMAND_COMPLETE)
        {
            cmd     = BT_READ_LE_UINT16(pdu+3);
            //status  = pdu[5];

            switch (cmd)
            {
            case HCI_RESET:
                {
                    u_int8 event_mask[8] = {0xff,0xff,0x0f,0x00,0x00,0x00,0x00,0x00};
                    u_int8 bt_event_mask[8] = {0xFF, 0x9f, 0xFB, 0xFF, 0x07, 0xF8, 0xBF, 0x3D};
                    hci_set_event_mask(bt_event_mask);
                    hci_le_set_event_mask(event_mask);
                }
                break;
            case HCI_LE_SET_EVENT_MASK:
                {
                    hci_prevent_sleep(0);
                    hci_set_public_address(&g_nvram_bt_info.stack_info.public_address);
                    co_event_set(SYS_EV_BT_CORE_INITED);
                }
                break;
            }
        }
    }
    bt_ctrl_free_recv_packet(4/*HCI_EVENT_PKT*/, arg);
    return 0;
}

void ble_common_init(void)
{
    nvram_xtal_cfg_t cfg;

    if( nvram_get_item_data(NVRAM_ID_XTAL_CONFIG, (uint8_t*)&cfg, sizeof(nvram_xtal_cfg_t)) == CO_ERR_SUCCESS )
    {
        hal_sys_xtal_param_config(cfg.coarse, cfg.fine);
    }

    hal_bt_enable(HAL_BT_MCU_MODE, BLE_TX_POWER_LEVEL);
    co_event_set_handler(SYS_EV_BT_CORE_MSG, ble_core_msg_handler);
    bt_ctrl_set_msg_cb(ble_core_msg_notify);
    ble_load_stack_info();

#if !defined(LIGHT_HOST_MODE)
    co_event_set_handler(SYS_EV_BT_HOST_MSG, ble_host_msg_handler);
    ble_stack_heap_init(g_bt_stack_heap, BLE_STACK_HEAP_SIZE);
    ble_stack_set_config(&g_bt_stack_config, &g_bt_stack_app_cfg);
    ble_register_err_msg_handler(ble_stack_error_handler);
    ble_stack_init(&g_nvram_bt_info.stack_info, g_nvram_bt_info.bonded_device_list, BT_MAX_BONDED_DEVICE_NUM, ble_host_msg_notify);

#if BLE_APP_BASIC_SERVICE_SUPPORT == 1
    ble_add_basic_service(g_nvram_bt_info.stack_info.device_name);
#endif

    bt_log_module_init(BT_LL_INFO, BT_LM_ALL);
#else
    bt_ctrl_set_host_recv_cb(hci_receive_data);
    patch_init(0);
    hci_reset();
#endif
}

void ble_get_local_public_address(bt_addr_t *out_addr)
{
    memcpy(out_addr, &g_nvram_bt_info.stack_info.public_address, BT_ADDR_LEN);
}


void ble_get_local_random_address(bt_addr_t* out_addr)
{
    memcpy(out_addr, &g_nvram_bt_info.stack_info.random_addr, BT_ADDR_LEN);
}

/*
    AD_TYPE flag's value definition.
    BIT0 LE Limited Discoverable Mode
    BIT1 LE General Discoverable Mode
    BIT2 BR/EDR Not Supported (i.e. bit 37 of LMP Extended Feature bits Page 0)
    BIT3 Simultaneous LE and BR/EDR to Same Device Capable (Controller) (i.e. bit 49 of LMP Extended Feature bits Page 0)
    BIT4 Simultaneous LE and BR/EDR to Same Device Capable (Host) (i.e. bit 66 of LMP Extended Feature bits Page 1)
    BITS[5~7] Reserved
*/
u_int8 ble_generate_adv_data(u_int8* adv_data, /*u_int8* manufacture,*/ u_int8 adv_type, u_int16* uuid_list, u_int8 uuid_num)
{
    int     index = 0;
    int     len = 0;
    const   app_cfg_t* cfg = ble_stack_get_app_config();

    if(adv_data == NULL)
    {
        return 0;
    }

    if(adv_type == ADV_IND || adv_type == ADV_SCAN_IND)
    {
        adv_data[index++] = 2;
        adv_data[index++] = ADTYPE_FLAGS;
        adv_data[index++] =  BIT1 | BIT2;   /*general discoverable, no BR/EDR support*/
    }

    if(uuid_list != NULL)
    {
        if(uuid_num > 0)
        {
            adv_data[index++] = 1 + (uuid_num<<1);
            adv_data[index++] = ADTYPE_16BIT_COMPLETE;
            while(uuid_num>0)
            {
                BT_WRITE_LE_UINT16(&adv_data[index], uuid_list[uuid_num-1]);
                index += 2;
                uuid_num--;
            }
        }
    }

    if(cfg->gap_cfg.device_appearance != 0)
    {
        adv_data[index++] = 3;
        adv_data[index++] = ADTYPE_APPEARANCE;
        adv_data[index++] = cfg->gap_cfg.device_appearance & 0xFF;
        adv_data[index++] = cfg->gap_cfg.device_appearance >> 8;
    }

    {
        const char * name = g_nvram_bt_info.stack_info.device_name;
        len = strlen(name);
        if((len < 30-index) && (len > 0))
        {
            adv_data[index++] = len + 1;
            adv_data[index++] = ADTYPE_LOCAL_NAME_COMPLETE;
            memcpy(adv_data+index, name, len);
            index += len;
        }
    }

    /*
    if(manufacture != NULL)
    {
        len = strlen((char*)manufacture);
        if((len < 30-index) && (len > 0))
        {
            adv_data[index++] = len + 1;
            adv_data[index++] = ADTYPE_MANUFACTURER_SPECIFIC;
            memcpy(adv_data+index, manufacture, len);
            index += len;
        }
    }
    */

    return index;
}

#if !defined(LIGHT_HOST_MODE)
uint8_t ble_remove_bonded_device(bt_addr_t *addr, uint8_t addr_type)
{
    int i = 0;
    ble_device_entry_t *entry;
    nvram_bt_info_t *   p_info = &g_nvram_bt_info;

    for(; i < BT_MAX_BONDED_DEVICE_NUM; i++)
    {
        entry = &p_info->bonded_device_list[i];
        if(memcmp(&entry->address, addr, 6) == 0 && entry->addr_type == addr_type && entry->flag)
        {
            // is now connected?
            if( entry->flag & 0x80 )
            {
                return 0x34;
            }
            else
            {
                entry->flag = 0;
            }
        }
    }

    return 0;
}

uint8_t ble_query_bond_devices(uint8_t index, bt_addr_t *addr, uint8_t* addr_type)
{
    nvram_bt_info_t * p_info = &g_nvram_bt_info;

    if( index < BT_MAX_BONDED_DEVICE_NUM )
    {
        if(p_info->bonded_device_list[index].flag & 0x10)
        {
            *addr = p_info->bonded_device_list[index].address;
            *addr_type = p_info->bonded_device_list[index].addr_type;
            return 0;
        }
    }
    return 1;
}

bool ble_is_bonded_device(bt_addr_t *addr)
{
    int i = 0;
    ble_device_entry_t *entry;
    nvram_bt_info_t *   p_info = &g_nvram_bt_info;

    for(; i < BT_MAX_BONDED_DEVICE_NUM; i++)
    {
        entry = &p_info->bonded_device_list[i];
        if(memcmp(&entry->address, addr, 6) == 0 && entry->flag)
        {
            if( entry->flag & 0x10 )
            {
                return true;
            }
        }
    }
    return false;
}

const char* ble_get_local_name(void)
{
    return (const char*)g_nvram_bt_info.stack_info.device_name;
}

#if BLE_APP_BASIC_SERVICE_SUPPORT == 1
void ble_set_local_name(const char* name, uint8_t name_len)
{
    if(name_len == 0)
    {
        g_nvram_bt_info.stack_info.device_name[0] = '\0';
    }
    else
    {
        name_len = name_len >= BLE_DEVICE_NAME_MAX_LENGTH ? (BLE_DEVICE_NAME_MAX_LENGTH-1):name_len;
        memcpy(g_nvram_bt_info.stack_info.device_name, name, name_len);
        g_nvram_bt_info.stack_info.device_name[name_len] = '\0';
    }
    ble_update_gatt_name((const char*)g_nvram_bt_info.stack_info.device_name);

    ble_store_stack_info();
}
#endif

void ble_set_public_addr(bt_addr_t* addr)
{
    if(addr != NULL)
    {
        memcpy(&g_nvram_bt_info.stack_info.public_address, addr, BT_ADDR_LEN);
        ble_store_stack_info();
    }
}

uint8_t ble_get_io_cap(void)
{
    return g_bt_stack_config.smp_cfg.io_capability;
}

#endif



