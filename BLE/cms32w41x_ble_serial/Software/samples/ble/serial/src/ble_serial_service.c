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
 * @file    ble_serial_service.c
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
#include "ble_serial_api.h"
#include "sys_trace.h"
#include "co_timer.h"

#include "hal_uart.h"
#include "board_cfg.h"

#define BLE_SERIAL_SERVICE_UUID         0xFEF0
#define BLE_SERIAL_NOTIFY_UUID          0xFEF1
#define BLE_SERIAL_WRITE_UUID           0xFEF2
#define BLE_SERIAL_AT_UUID              0xFEF3

#define BLE_SERIAL_VALUE_MAX            248U // FEF1/FEF2属性的最大有效字节数，App分片不得超过此值

GATT_DEF_SERVICE(ble_serial_service, BLE_SERIAL_SERVICE_UUID);

gatt_short_chara_t ble_serial_n_chara = {ATT_CHARA_PROP_NOTIFY, 0, 0, (BLE_SERIAL_NOTIFY_UUID & 0xFF), ((BLE_SERIAL_NOTIFY_UUID>>8) & 0xFF)};
gatt_short_chara_t ble_serial_w_chara = {ATT_CHARA_PROP_WRITE, 0, 0, (BLE_SERIAL_WRITE_UUID & 0xFF), ((BLE_SERIAL_WRITE_UUID>>8) & 0xFF)};
gatt_short_chara_t ble_serial_at_chara = {ATT_CHARA_PROP_WRITE, 0, 0, (BLE_SERIAL_AT_UUID & 0xFF), ((BLE_SERIAL_AT_UUID>>8) & 0xFF)};

    
u_int8 ble_serial_n_value[BLE_SERIAL_VALUE_MAX]; // MCU到手机通知的属性缓冲区
u_int8 ble_serial_w_value[BLE_SERIAL_VALUE_MAX]; // 手机到MCU写入的属性缓冲区
u_int8 ble_serial_at_value[80];

gatt_chara_ccb_t ble_serial_n_ccb = {0, INVALID_LINK_HANDLE};

u_int8 ble_serial_n_ccb_write_cb(void* param, u_int32 b_read);
u_int8 ble_serial_w_write_cb(void* param, u_int32 b_read);
u_int8 ble_serial_at_write_cb(void* param, u_int32 b_read);


const gatt_attribute_t g_ble_serial_service[] = {
    //service declaration
    GATT_DECLARE_SERVICE(ble_serial_service),

    //notification characteristic declaration
    GATT_DECLARE_CHARACTER(ble_serial_n),
    GATT_DECLARE_CHAR_VALUE(ble_serial_n_value, GATT_READABLE, BLE_SERIAL_NOTIFY_UUID,  GATT_FMT_VARIABLE_LENGTH | GATT_FMT_INITIAL_LEN(0), NULL),
    GATT_DECLARE_CHAR_DSCR_CCB(ble_serial_n, GATT_FMT_WRITE_NOTIFY, ble_serial_n_ccb_write_cb),

    //writable characteristic declaration
    GATT_DECLARE_CHARACTER(ble_serial_w),
    GATT_DECLARE_CHAR_VALUE(ble_serial_w_value, GATT_WRITEABLE, BLE_SERIAL_WRITE_UUID, GATT_FMT_VARIABLE_LENGTH | GATT_FMT_INITIAL_LEN(0) | GATT_FMT_WRITE_NOTIFY, ble_serial_w_write_cb),

    GATT_DECLARE_CHARACTER(ble_serial_at),
    GATT_DECLARE_CHAR_VALUE(ble_serial_at_value, GATT_WRITEABLE, BLE_SERIAL_AT_UUID, GATT_FMT_VARIABLE_LENGTH | GATT_FMT_INITIAL_LEN(0) | GATT_FMT_WRITE_NOTIFY, ble_serial_at_write_cb),
};

void ble_serial_service_init(void)
{
    ble_add_service(g_ble_serial_service, sizeof(g_ble_serial_service)/sizeof(gatt_attribute_t));
}

/*
- ble_serial_send_data：按当前ATT MTU及属性缓存上限分片通知手机。
- 1. 检查通知订阅和输入；2. 用16位读取MTU并扣除3字节ATT头。
- 3. 限制单片不超过248字节，逐片原样发送，防止MTU截断或零长度循环。
- 入参：data为UART收到的原始字节，length为有效长度。
- 返回值：无；未订阅、参数无效、MTU无效或栈发送失败时停止，主控ACK由App超时重试处理。
*/
void ble_serial_send_data(u_int8 *data, u_int16 length)
{
    uint16_t mtu; // 已协商的ATT MTU，不能使用uint8_t截断较大MTU
    uint16_t payload; // 本连接单次通知允许的最大有效长度
    uint8_t size; // SDK通知接口长度参数为8位，已由248字节上限约束

    if((ble_serial_n_ccb.cfg_bits != 0x0001) || (data == NULL) || (length == 0U))
    {
        return ;
    }

    mtu = ble_get_dft_channel_mtu(ble_serial_n_ccb.link_handle);
    if (mtu < 23U) { return; }
    payload = mtu - 3U;
    if (payload > BLE_SERIAL_VALUE_MAX) { payload = BLE_SERIAL_VALUE_MAX; }

    while(length > 0)
    {
        if(length > payload)
        {
            size = (uint8_t)payload;
        }
        else
        {
            size = (uint8_t)length;
        }

        if (ble_send_notification(ble_serial_n_ccb.link_handle, GATT_GET_CHAR_VALUE_HANDLE(ble_serial_n), data, size) != BT_ERR_SUCCESS)
        {
            return;
        }
        data   += size;
        length -= size;
    }    
}

u_int8 ble_serial_n_ccb_write_cb(void* param, u_int32 flag)
{
    if(ble_serial_n_ccb.cfg_bits != 0)
    {
        co_printf("notification enabled\r\n");
    }
    else
    {
        co_printf("notification disabled\r\n");
    }
    return 0;
}

/*
- ble_serial_w_write_cb：把FEF2收到的手机数据原样转发给打印机主控。
- 1. 区分读取通知与实际写入；2. 检查长度不超过FEF2属性缓存；3. 按长度发送UART数据，不追加换行、不回显BLE。
- 入参：param为GATT读写事件，含有效字节数；flag为GATT事件标志。
- 返回值：0表示回调处理完成；本接口不返回UART执行结果，完成状态由主控ACK提供。
*/
u_int8 ble_serial_w_write_cb(void* param, u_int32 flag)
{
    gatt_srv_notify_t *notify = (gatt_srv_notify_t*)param;

    if(!GATT_IS_READ_NOTIFY(flag) && (notify->value_len > 0U) && (notify->value_len <= sizeof(ble_serial_w_value)))
    {
        hal_uart_send(TRACE_UART, ble_serial_w_value, notify->value_len);
    }
    return 0;
}

u_int8 ble_serial_at_write_cb(void* param, u_int32 flag)
{
    gatt_srv_notify_t *notify = (gatt_srv_notify_t*)param;

    if(!GATT_IS_READ_NOTIFY(flag))
    {
        ble_serial_n_value[0] = ble_serial_at_cmd_parser((char*)ble_serial_at_value, notify->value_len);
        ble_send_notification(ble_serial_n_ccb.link_handle, GATT_GET_CHAR_VALUE_HANDLE(ble_serial_n), ble_serial_n_value, 1);
    }
    return 0;
}




