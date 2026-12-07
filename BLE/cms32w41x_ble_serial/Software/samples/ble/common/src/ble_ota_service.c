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
 * @file    ble_ota_service.c
 *
 * @brief    -
 *
 *****************************************************************************
*/


#include "co_types.h"
#include "co_mem.h"
#include "co_timer.h"
#include "co_sleep.h"
#include "bt_types.h"
#include "bt_stack_config.h"
#include "bt_stack_api.h"

#include "ble_uuid_def.h"
#include "ble_srv_api.h"

#include "ble_common_init.h"
#include "ble_app_config.h"

#include "drv_flash_api.h"

#include "board_cfg.h"
#include "chip_defs.h"
#include "hal_sys.h"
#include "hal_irq.h"
#include "hal_dma.h"
#include "hal_watchdog.h"
#include "sys_trace.h"

#include "register.h"


//4 bytes credit code,  6 bytes random address, 8 bytes MAC code.
#define OTA_W_BUFF_SIZE                 246

#define OTA_CREDIT_CODE_OFFSET          0

#define OTA_RANDOM_ADDR_OFFSET          4

#define OTA_BLOCK_SIZE                  4096

#define OTA_AUTH_CMD_LEN                18

#if BLE_APP_OTA_USING_BACKUP_WAY == 1

enum BLE_OTA_PACKET_HEADER_TYPE
{
    OTA_CMD_HEADER          = 0x01,
    OTA_DATA_HEADER         = 0x02
};

enum BLE_OTA_CMD_TYPE
{
    OTA_CMD_START           = 0x01,
    OTA_CMD_STOP            = 0x02,
    OTA_CMD_COMPLETE        = 0x03,
    OTA_CMD_PACKET_INFO     = 0x04,
    OTA_CMD_UPDATE_ADDR     = 0x05,
    OTA_CMD_UPDATE_NAME     = 0x06,
    OTA_CMD_RESTART         = 0x07,
};


enum BLE_OTA_STATE_TYPE
{
    BLE_OTA_SM_IDLE             = 0,
    BLE_OTA_SM_AUTHED           = 1,
    BLE_OTA_SM_WAIT_CMD         = 2,
    BLE_OTA_SM_WAIT_DATA        = 3,
};

enum BLE_OTA_ERROR_TYPE
{
    OTA_ERR_INVALID_CMD         = 1,
    OTA_ERR_UNEXPECTED_PACKET   = 2,
    OTA_ERR_FCS_FAILED          = 3,
    OTA_ERR_ILLEGAL_ADDRESS     = 4,
    OTA_ERR_INVALID_CREDIT      = 5,
    OTA_ERR_INVALID_MAC         = 6,
};


typedef struct
{
    u_int16         state;
    u_int16         data_len;
    u_int32         target_addr;
    u_int32         target_size;
    u_int32         target_fcs;
    u_int32         total_size;
}ble_ota_ctrl_t;


static const u_int8 ota_service_uuid[16] = {0xAA, 0x65, 0x64, 0x69, 0x73, 0x6E, 0x49, 0x2D, 0x61, 0x67, 0x80, 0x6D, 0x6C, 0x61, 0x65, 0x52};

static const u_int8 ota_w_chara_uuid[16] = {0xAA, 0x65, 0x64, 0x69, 0x73, 0x6E, 0x49, 0x2D, 0x61, 0x67, 0x81, 0x6D, 0x6C, 0x61, 0x65, 0x52};

static const u_int8 ota_r_chara_uuid[16] = {0xAA, 0x65, 0x64, 0x69, 0x73, 0x6E, 0x49, 0x2D, 0x61, 0x67, 0x82, 0x6D, 0x6C, 0x61, 0x65, 0x52};

static const u_int8 ota_n_chara_uuid[16] = {0xAA, 0x65, 0x64, 0x69, 0x73, 0x6E, 0x49, 0x2D, 0x61, 0x67, 0x83, 0x6D, 0x6C, 0x61, 0x65, 0x52};


// characteristics
static gatt_long_chara_t ota_w_chara = {{ATT_CHARA_PROP_WRITE, 0, 0, 0xAA, 0x65, 0x64, 0x69, 0x73, 0x6E, 0x49, 0x2D, 0x61, 0x67, 0x81, 0x6D, 0x6C, 0x61, 0x65, 0x52}};
static gatt_long_chara_t ota_r_chara = {{ATT_CHARA_PROP_READ, 0, 0, 0xAA, 0x65, 0x64, 0x69, 0x73, 0x6E, 0x49, 0x2D, 0x61, 0x67, 0x82, 0x6D, 0x6C, 0x61, 0x65, 0x52}};
static gatt_long_chara_t ota_n_chara = {{ATT_CHARA_PROP_NOTIFY, 0, 0, 0xAA, 0x65, 0x64, 0x69, 0x73, 0x6E, 0x49, 0x2D, 0x61, 0x67, 0x83, 0x6D, 0x6C, 0x61, 0x65, 0x52}};

ble_ota_ctrl_t g_ble_ota_ctrl;

#else

static const u_int8 ota_service_uuid[16] = {0xAA, 0x65, 0x64, 0x69, 0x73, 0x6E, 0x49, 0x2D, 0x61, 0x67, 0x70, 0x6D, 0x6C, 0x61, 0x65, 0x52};

static const u_int8 ota_w_chara_uuid[16] = {0xAA, 0x65, 0x64, 0x69, 0x73, 0x6E, 0x49, 0x2D, 0x61, 0x67, 0x71, 0x6D, 0x6C, 0x61, 0x65, 0x52};

static const u_int8 ota_r_chara_uuid[16] = {0xAA, 0x65, 0x64, 0x69, 0x73, 0x6E, 0x49, 0x2D, 0x61, 0x67, 0x72, 0x6D, 0x6C, 0x61, 0x65, 0x52};

static const u_int8 ota_n_chara_uuid[16] = {0xAA, 0x65, 0x64, 0x69, 0x73, 0x6E, 0x49, 0x2D, 0x61, 0x67, 0x73, 0x6D, 0x6C, 0x61, 0x65, 0x52};


// characteristics
static gatt_long_chara_t ota_w_chara = {{ATT_CHARA_PROP_WRITE, 0, 0, 0xAA, 0x65, 0x64, 0x69, 0x73, 0x6E, 0x49, 0x2D, 0x61, 0x67, 0x71, 0x6D, 0x6C, 0x61, 0x65, 0x52}};
static gatt_long_chara_t ota_r_chara = {{ATT_CHARA_PROP_READ, 0, 0, 0xAA, 0x65, 0x64, 0x69, 0x73, 0x6E, 0x49, 0x2D, 0x61, 0x67, 0x72, 0x6D, 0x6C, 0x61, 0x65, 0x52}};
static gatt_long_chara_t ota_n_chara = {{ATT_CHARA_PROP_NOTIFY, 0, 0, 0xAA, 0x65, 0x64, 0x69, 0x73, 0x6E, 0x49, 0x2D, 0x61, 0x67, 0x73, 0x6D, 0x6C, 0x61, 0x65, 0x52}};

#endif

static const u_int8 ota_mac_code[8] = {0x99, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, ((BLE_APP_PROJECT_ID>>8) & 0xFF), ((BLE_APP_PROJECT_ID>>0) & 0xFF)};


// characteristics value
static u_int8 ota_w_buff[OTA_W_BUFF_SIZE] = {0};
static const u_int8 ota_r_buff[4] = {BLE_APP_OTA_VERSION_NUMBER & 0xFF, (BLE_APP_OTA_VERSION_NUMBER>>8) & 0xFF, (CHIP_ROM_VER) & 0xFF, (CHIP_ID_NUM>>8) & 0xFF};
static u_int8 ota_n_value[2] = {0};

static gatt_chara_ccb_t ota_n_ccb = {0, INVALID_LINK_HANDLE}; 

static u_int8 ota_w_buff_write_cb(void *param, u_int32 flag);
static u_int8 ota_n_ccb_write_cb(void *param, u_int32 flag);


static const gatt_attribute_t g_ota_service[] =
{
    // primary service declaration
    GATT_DECLARE_SERVICE(ota_service),

    // characteristic: write buffer.
    GATT_DECLARE_CHARACTER(ota_w),
    GATT_DECLARE_CHAR_VALUE(ota_w_buff, GATT_WRITEABLE, ota_w_chara_uuid, GATT_FMT_LONG_UUID|GATT_FMT_VARIABLE_LENGTH|GATT_FMT_INITIAL_LEN(0)|GATT_FMT_WRITE_NOTIFY, ota_w_buff_write_cb),

    GATT_DECLARE_CHARACTER(ota_r),
    GATT_DECLARE_CHAR_VALUE(ota_r_buff, GATT_READABLE, ota_r_chara_uuid, GATT_FMT_LONG_UUID, NULL),

    GATT_DECLARE_CHARACTER(ota_n),
    GATT_DECLARE_CHAR_VALUE(ota_n_value, GATT_READABLE, ota_n_chara_uuid, GATT_FMT_LONG_UUID, NULL),
    GATT_DECLARE_CHAR_DSCR_CCB(ota_n, GATT_FMT_WRITE_NOTIFY, ota_n_ccb_write_cb)
};

static u_int8 ota_n_ccb_write_cb(void *param, u_int32 flag)
{
#if BLE_APP_OTA_USING_BACKUP_WAY == 1
    ble_ota_ctrl_t* p_ota = &g_ble_ota_ctrl;

    if(ota_n_ccb.cfg_bits == 0x0001)
    {
        memset(p_ota, 0, sizeof(ble_ota_ctrl_t));
    }
#endif
    return 0;
}


#if BLE_APP_OTA_USING_BACKUP_WAY == 1

static u_int8 ota_idle_state_handler(gatt_srv_notify_t *p_attr)
{
    u_int8 notify = 0;
    ble_ota_ctrl_t* p_ota = &g_ble_ota_ctrl;

    if(p_attr->value_len == OTA_AUTH_CMD_LEN)
    {
        do 
        {
            if(memcmp(&ota_w_buff[10], ota_mac_code, sizeof(ota_mac_code)) != 0)
            {
                // invalid MAC code.
                ota_n_value[0] = OTA_ERR_INVALID_MAC;
                notify = 1;
                break;
            }
            ota_n_value[0] = 0;
            p_ota->state = BLE_OTA_SM_AUTHED;
            ble_set_local_latency(ota_n_ccb.link_handle, 0);
        }while(0);
    
        if(ota_n_ccb.cfg_bits == 0x0001)
        {
            co_printf("send notification\n\r");
            ble_send_notification(ota_n_ccb.link_handle, GATT_GET_CHAR_VALUE_HANDLE(ota_n), ota_n_value, 1);
        }
    }
    else
    {
        co_printf("unexpected packet received\n\r");
        ota_n_value[0] = OTA_ERR_UNEXPECTED_PACKET;
        ota_n_value[1] = p_ota->state;
        notify = 1;
    }

    return notify;
}


static u_int8 ota_w4_cmd_state_handler(gatt_srv_notify_t *p_attr)
{
    u_int8 notify = 0;
    u_int8* ptr = ota_w_buff;
    ble_ota_ctrl_t* p_ota = &g_ble_ota_ctrl;

    if(ptr[0] == OTA_CMD_HEADER)
    {
        uint8_t cmd = ptr[1];

        if(cmd == OTA_CMD_PACKET_INFO)
        {
            p_ota->target_addr = BT_READ_LE_UINT32(ptr+2);
            p_ota->target_size = BT_READ_LE_UINT16(ptr+6);
            p_ota->target_fcs  = BT_READ_LE_UINT24(ptr+8);
            
            co_printf("addr:0x%x, fcs:0x%x\n\r", p_ota->target_addr, p_ota->target_fcs);
    
            if((p_ota->target_addr < (FLASH_CACHE_CODE_BASE | FLASH_BASE)) || (p_ota->target_addr > ((FLASH_CACHE_CODE_BASE | FLASH_BASE)+FLASH_OTA_BACKUP_APP_SIZE)))
            {
                ota_n_value[0] = OTA_ERR_ILLEGAL_ADDRESS;
                ota_n_value[1] = p_ota->state;
                notify = 1;
            }
            else
            {
                // remap to backup address.
                p_ota->target_addr = (p_ota->target_addr - (FLASH_CACHE_CODE_BASE | FLASH_BASE)) + (FLASH_OTA_BACKUP_APP_BASE | FLASH_BASE);
                p_ota->state = BLE_OTA_SM_WAIT_DATA;
                
                co_printf("erase addr:0x%x\n\r", p_ota->target_addr);
    
                HAL_SYS_DISABLE_IRQ();
                //ease target sector.
                drv_flash_unit_erase(FLASH_ERASE_SECTOR, p_ota->target_addr);
                HAL_SYS_ENABLE_IRQ();
            }
        }
        else if(cmd == OTA_CMD_STOP)
        {
            // peer interrupt OTA action, just switch state machine to OTA_SM_IDLE.
            p_ota->state = BLE_OTA_SM_IDLE;
        }
        else if(cmd == OTA_CMD_COMPLETE)
        {
            uint32_t pattern = FLASH_OTA_FLAG_PATTERN;
            uint8_t  info[8];
            co_printf("update complete:%d\n\r", p_ota->state);
            
            // check crc and then set upate flag.
            p_ota->state = BLE_OTA_SM_IDLE;
    
            HAL_SYS_DISABLE_IRQ();
            //clear OTA flag
            drv_flash_unit_erase(FLASH_ERASE_SECTOR, FLASH_OTA_FLAG_ADDR);
            HAL_SYS_ENABLE_IRQ();
    
            BT_WRITE_LE_UINT32(info, p_ota->total_size);
            BT_WRITE_LE_UINT32(info+4, FLASH_OTA_BACKUP_APP_BASE);
            drv_flash_write(FLASH_OTA_FLAG_ADDR+4, (uint8_t*)info, 8);
            drv_flash_write(FLASH_OTA_FLAG_ADDR, (uint8_t*)&pattern, 4);
    
            //restart system.
            hal_sys_restart(HAL_SYS_RESTART_FAST);
        }
        else if(cmd == OTA_CMD_UPDATE_ADDR)
        {
            bt_addr_t * addr = (bt_addr_t*)(ptr+2);
            ble_set_public_addr(addr);
        }
        else if(cmd == OTA_CMD_UPDATE_NAME)
        {
            ble_set_local_name((char*)ptr+2, strlen((char*)ptr+2));
        }
        else if(cmd == OTA_CMD_RESTART)
        {
            //restart system.
            hal_sys_restart(HAL_SYS_RESTART_FAST);
        }
        else
        {
            co_printf("unexpected cmd received\n\r");
            ota_n_value[0] = OTA_ERR_INVALID_CMD;
            ota_n_value[1] = p_ota->state;
            notify = 1;
    
            memset(p_ota, 0, sizeof(ble_ota_ctrl_t));
        }
    }
    else
    {
        // received unexpected packet, send error indicator to peer and then end OTA.
        co_printf("unexpected packet\n\r");
        ota_n_value[0] = OTA_ERR_UNEXPECTED_PACKET;
        ota_n_value[1] = p_ota->state;
        notify = 1;
    }

    return notify;
}

static u_int8 ota_w4_data_state_handler(gatt_srv_notify_t *p_attr)
{
    u_int8 notify = 0;
    ble_ota_ctrl_t* p_ota = &g_ble_ota_ctrl;
    
    // write to flash directly.
    drv_flash_write(p_ota->target_addr + p_ota->data_len, ota_w_buff, p_attr->value_len);
    p_ota->data_len += p_attr->value_len;
    
    if(p_ota->data_len == p_ota->target_size)
    {
        uint32_t fcs = 0;
    
        //open dma clock first.
        hwp_clk_rst->apb1_clk_enable_cfg.b.reg_dma_pclk_en = 1;
        
        //do fcs check.
        fcs = hal_dma_calc_fcs(p_ota->target_addr, p_ota->data_len);
        if(fcs == p_ota->target_fcs)
        {
            p_ota->state    = BLE_OTA_SM_WAIT_CMD;
            p_ota->data_len = 0;
    
            p_ota->total_size += OTA_BLOCK_SIZE;
        }
        else
        {
            co_printf("fcs check failed\n\r");
            //update fail, notify peer.
            ota_n_value[0] = OTA_ERR_FCS_FAILED;
            ota_n_value[1] = p_ota->state;
            notify = 1;
    
            memset(p_ota, 0, sizeof(ble_ota_ctrl_t));
        }
    }
    else if(p_ota->data_len > p_ota->target_size)
    {
        ota_n_value[0] = OTA_ERR_UNEXPECTED_PACKET;
        ota_n_value[1] = p_ota->state;
        notify = 1;
    }

    return notify;
}

static u_int8 ota_w_buff_write_cb(void *param, u_int32 flag)
{
    u_int8    notify = 0;  
    u_int8*   ptr    = ota_w_buff;
    ble_ota_ctrl_t* p_ota     = &g_ble_ota_ctrl;
    gatt_srv_notify_t *p_attr = (gatt_srv_notify_t *)param;

    if(p_ota->state == BLE_OTA_SM_IDLE)
    {
        notify = ota_idle_state_handler(p_attr);
    }
    else if(p_ota->state == BLE_OTA_SM_AUTHED)
    {
        if(ptr[0] == OTA_CMD_HEADER)
        {
            p_ota->state = BLE_OTA_SM_WAIT_CMD;
            
            if( ptr[1] == OTA_CMD_START )
            {
                p_ota->total_size = 0;
                ble_set_local_latency(ota_n_ccb.link_handle, 0);
            }
            else if( ptr[1] == OTA_CMD_UPDATE_ADDR || ptr[1] == OTA_CMD_UPDATE_NAME )
            {
                notify = ota_w4_cmd_state_handler(p_attr);
            }
        }
    }
    else if(p_ota->state == BLE_OTA_SM_WAIT_CMD)
    {
        ble_set_local_latency(ota_n_ccb.link_handle, 0);
        notify = ota_w4_cmd_state_handler(p_attr);
    }
    else if(p_ota->state == BLE_OTA_SM_WAIT_DATA)
    {
        ble_set_local_latency(ota_n_ccb.link_handle, 0);
        notify = ota_w4_data_state_handler(p_attr);
    }
    
    // this was an attribute with variable length, so need clear its value length.
    p_attr->value_len = 0;

    if(notify)
    {
        ble_send_notification(ota_n_ccb.link_handle, GATT_GET_CHAR_VALUE_HANDLE(ota_n), ota_n_value, sizeof(ota_n_value));
    }

    return 0;
}

#else

void ble_ota_restart_system_timer(void* arg)
{
    hal_sys_restart(HAL_SYS_RESTART_NORMAL);
}

static u_int8 ota_w_buff_write_cb(void *param, u_int32 flag)
{
    gatt_srv_notify_t *noti_param = (gatt_srv_notify_t*)param;

    if(noti_param->value_len == OTA_AUTH_CMD_LEN)
    {
        bt_addr_t  broad = {{0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF}};
        bt_addr_t  zero  = {{0}};

        do 
        {
            if(memcmp(&broad, &ota_w_buff[OTA_RANDOM_ADDR_OFFSET], BT_ADDR_LEN)==0 || memcmp(&zero, &ota_w_buff[OTA_RANDOM_ADDR_OFFSET], BT_ADDR_LEN)==0)
            {
                // invalid address.
                ota_n_value[0] = 1;
                break;
            }

            if(memcmp(&ota_w_buff[10], ota_mac_code, sizeof(ota_mac_code)) != 0)
            {
                // invalid MAC code.
                ota_n_value[0] = 2;
                break;
            }
            
            {
                // all info were gathered and confirmed.
                uint32_t pattern = FLASH_OTA_FLAG_PATTERN;
                
                //write into flag area.
                drv_flash_write(FLASH_OTA_CREDIT_CODE_ADDR, ota_w_buff, OTA_W_BUFF_SIZE - 8);

                //write OTA pattern flag
                drv_flash_write(FLASH_OTA_FLAG_ADDR, (const u_int8*)&pattern, sizeof(pattern));

                co_sleep_prevent_sleep(CO_PREVENT_SLEEP_BT, true);

                co_timer_create(500, NULL, 0, ble_ota_restart_system_timer);
                ota_n_value[0] = 0;
            }
        }while(0);

        if(ota_n_ccb.cfg_bits == 0x0001)
        {
            co_printf("send notification\n\r");
            ble_send_notification(ota_n_ccb.link_handle, GATT_GET_CHAR_VALUE_HANDLE(ota_n), ota_n_value, 1);
        }
    }
    else if(noti_param->value_len == 4)
    {
        if( BT_READ_LE_UINT32(ota_w_buff) == FAST_WARM_RESET_PATTERN )
        {
            co_printf("going to restart\n\r");
            hal_sys_restart(HAL_SYS_RESTART_NORMAL);
        }
    }
    
    return 0;
}
#endif

void ble_ota_service_init(void)
{
    ble_add_service((void*)g_ota_service, sizeof(g_ota_service)/sizeof(gatt_attribute_t));
}


