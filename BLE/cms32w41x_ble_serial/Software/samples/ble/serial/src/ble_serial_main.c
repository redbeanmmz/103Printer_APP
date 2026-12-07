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
 * @file    ble_serial_main.c
 *
 * @brief    -
 *
 *****************************************************************************
*/

#include "co_types.h"
#include "co_timer.h"
#include "co_event.h"
#include "co_sleep.h"

#include "bt_types.h"
#include "bt_msg.h"
#include "bt_stack_config.h"
#include "bt_stack_api.h"

#include "ble_adv_api.h"
#include "ble_srv_api.h"

#include "hal_uart.h"
#include "hal_sys.h"
#include "hal_gpio.h"
#include "hal_lps.h"
#include "hal_irq.h"
#include "hal_iomux.h"
#include "hal_watchdog.h"
#include "core_irq_number.h"

#include "ble_app_config.h"
#include "ble_services.h"
#include "ble_common_init.h"
#include "ble_uuid_def.h"
#include "ble_smp_api.h"

#include "sys_trace.h"
#include "sys_init.h"

#include "board.h"
#include "board_cfg.h"

#include "drv_flash_api.h"
#include "ble_serial_api.h"
#include "nvram_api.h"

#define UART_RX_PIN                         3

#define UART_SERIAL                         TRACE_UART

#define USER_SERIAL_RECV_EVENT              SYS_EV_USER_DEFINE

#define USER_SERIAL_MONITOR_EVENT           (SYS_EV_USER_DEFINE + 1)
#define BLE_SERIAL_PREVENT_SLEEP            CO_PREVENT_SLEEP_USER

#define BLE_SERIAL_ENABLE_LOW_POWER         0

#define BLE_SERIAL_USING_LONG_RANGE         0

//2 Seconds
#define BLE_SERIAL_ENTER_LP_TIME            2000

#define BLE_SERIAL_RECV_BUF_LEN             240

enum BLE_SERIAL_FLAG
{
    BLE_SERIAL_SINGLE_TONE_PENDING  = 0x00000001,
    BLE_SERIAL_XTAL_STORE_PENDING   = 0x00000002,
};

enum BLE_SERIAL_STATES
{
    BLE_SERIAL_SM_IDLE              = 0,
    BLE_SERIAL_SM_ADVERTISING       = 1,
    BLE_SERIAL_SM_CONNECTED         = 2,
    BLE_SERIAL_SM_DISCONNECTING     = 3,
    BLE_SERIAL_SM_DISCONNECTED      = 4,
};

typedef struct
{
    uint8_t     state;
    uint8_t     timer_id;
    uint8_t     update_id;
    uint8_t     monitor_id;
    uint8_t     st_powerl;
    uint8_t     st_chn;
    uint16_t    conn_handle;
    uint16_t    data_len;
    uint32_t    flag;
    uint32_t    timeout;
    uint8_t     uart_recv_buf[BLE_SERIAL_RECV_BUF_LEN];
}ble_serial_ctrl_t;

ble_serial_ctrl_t g_serial_ctrl;

void ble_serial_recv_done_callback(uint16_t data_len);

static void ble_serial_disconn_timer(void *arg)
{
    ble_serial_ctrl_t *p_sc = &g_serial_ctrl;

    p_sc->timer_id = CO_TIMER_INVALID_ID;
    ble_disconnect_link(p_sc->conn_handle);
}

void ble_serial_enable_single_tone(uint8_t powerl, uint8_t chn, uint32_t timeout)
{
    ble_serial_ctrl_t *p_sc = &g_serial_ctrl;

    p_sc->flag |= BLE_SERIAL_SINGLE_TONE_PENDING;
    p_sc->timeout  = timeout;
    p_sc->st_chn   = chn;
    p_sc->st_powerl= powerl;
    p_sc->timer_id = co_lptimer_create(100, NULL, CO_LPTIMER_ONE_SHOT, ble_serial_disconn_timer);
}

static void ble_serial_single_tone_timer(void* arg)
{
    ble_serial_ctrl_t *p_sc = &g_serial_ctrl;

    p_sc->timer_id = CO_TIMER_INVALID_ID;

    // disable single tone
    ble_enable_single_tone_test(0, 0, 0);
}

static void ble_serial_start_advertising(void)
{
#if BLE_SERIAL_USING_LONG_RANGE == 1
    ble_extend_adv_param_t  param;

    memset(&param, 0, sizeof(param));
    param.addr_type = BLE_APP_ADV_ADDR_TYPE;
    param.filter    = BLE_APP_ADV_FILTER_TYPE;
    param.interval  = BLE_APP_ADV_INTERVAL;
    param.ch_map    = BLE_APP_ADV_CHANNELS;
    param.adv_handle= 1;
    param.primary_phy   = BLE_ADV_1M_CODED_PHY;
    param.secondary_phy = BLE_ADV_1M_CODED_PHY;
    param.adv_prop      = ADV_CON;
    param.adv_data_len  = ble_generate_adv_data(param.adv_data, ADV_IND, NULL, 0);

    ble_set_extend_advertising_parameter(&param);
    ble_enable_extend_advertising(1, ENABLE_ADV, ADV_UNLIMITED);
#else
    ble_adv_param_t param;

    memset(&param, 0, sizeof(param));
    param.addr_type = BLE_APP_ADV_ADDR_TYPE;
    param.adv_type  = BLE_APP_ADV_TYPE;
    param.filter    = BLE_APP_ADV_FILTER_TYPE;
    param.ch_map    = BLE_APP_ADV_CHANNELS;
    param.interval  = BLE_APP_ADV_INTERVAL;
    param.scan_notify_enable = BLE_APP_ADV_SCAN_NOTI_ENABLE;
    param.adv_data_len = ble_generate_adv_data(param.adv_data, param.adv_type, NULL, 0);

    ble_set_advertising_parameter(&param);
    ble_enable_advertising(ENABLE_ADV);
#endif
}

void ble_serial_update_link_param_timer(void* arg)
{
    ble_serial_ctrl_t *p_sc = &g_serial_ctrl;
    p_sc->update_id = CO_TIMER_INVALID_ID;
    co_printf("update param\n\r");
    ble_update_conn_parameters(p_sc->conn_handle, BT_SLAVE_CONN_PREF_MIN_INTV, BT_SLAVE_CONN_PREF_MAX_INTV, BT_SLAVE_CONN_LATENCY, BT_SLAVE_CONN_TIMEOUT);
}

static void ble_stack_main_msg_handler(u_int16 msg_id, u_int16 param1, u_int32 param2, u_int32 param3)
{
    ble_serial_ctrl_t *p_sc = &g_serial_ctrl;

    switch(msg_id)
    {
    case BLE_STACK_SETUP_COMPLETE_MSG:
        {
            ble_serial_service_init();
            ble_add_peripheral_servivce();
            ble_serial_start_advertising();
            p_sc->state = BLE_SERIAL_SM_ADVERTISING;
            p_sc->conn_handle = INVALID_LINK_HANDLE;
            
            co_printf("stack heap left size:%d bytes\n\r", ble_get_stack_heap_free_size());
        }
        break;
    case BLE_CONNECT_IND_MSG:
        {
            ble_conn_result_t* conn_result = (ble_conn_result_t*)param2;
            co_printf("lnk created, to:%d\n\r", conn_result->timeout);
            
            p_sc->conn_handle = conn_result->link_handle;
            p_sc->state       = BLE_SERIAL_SM_CONNECTED;
            p_sc->update_id   = co_lptimer_create(2000, NULL, CO_LPTIMER_ONE_SHOT, ble_serial_update_link_param_timer);
        }
        break;
    case BLE_DISCONNECT_IND_MSG:
        {
            co_printf("lnk disc, reason:0x%0x\n\r", param2);
            p_sc->conn_handle = INVALID_LINK_HANDLE;
            if( p_sc->timer_id )
            {
                co_lptimer_delete(p_sc->timer_id);
                p_sc->timer_id = CO_TIMER_INVALID_ID;
            }
            
            if( p_sc->update_id )
            {
                co_lptimer_delete(p_sc->update_id);
                p_sc->update_id = CO_TIMER_INVALID_ID;
            }

            if( p_sc->flag & BLE_SERIAL_SINGLE_TONE_PENDING )
            {
                ble_enable_single_tone_test(1, p_sc->st_powerl, p_sc->st_chn);
                if(p_sc->timeout)
                {
                    co_lptimer_create(p_sc->timeout, NULL, CO_LPTIMER_ONE_SHOT, ble_serial_single_tone_timer);
                }
                p_sc->flag &= ~BLE_SERIAL_SINGLE_TONE_PENDING;
            }
            else
            {
                ble_serial_start_advertising();
            }
        }
        break;
    case BLE_CONN_PARAM_UPDATED_IND_MSG:
        {
            ble_conn_result_t* conn_param = (ble_conn_result_t*)param2;

            co_printf("lnk param update, to:%d, intvl:%d, latency:%d\n\r", param1, conn_param->interval, conn_param->latency);
        }
        break;
    case BLE_ADVERTISING_IND_MSG:
        {
            if(param2 == 0)
            {
                if(param3 == 1)
                {
                    //advertising enabled
                    co_printf("advertising enabled\n\r");
                }
                else
                {
                    //advertising disabled.
                    co_printf("advertising disabled\n\r");
                }
            }
            else
            {
                co_printf("err status:%x for cmd:0x%...\n\r", param2, param1);
            }
        }
        break;
    case BLE_MALLOC_FAILED_IND_MSG:
        {
            co_printf("stack mem alloc failed at:%x\n\r", param3);
            co_printf("stack heap info, min ever free:%d, current free:%d\n\r", param1, param2);
        }
        break;
    }
}

/*
- ble_serial_recv_handler：把打印机主控的UART数据单向转发至手机BLE通知。
- 1. 清除接收事件及监视定时器；2. 原样发送BLE通知，不向UART本地回显。
- 3. 清接收长度、恢复低功耗约束并重新启动DMA接收。
- 入参：无。
- 返回值：无；手机通过主控ACK判断打印协议的执行结果。
*/
static void ble_serial_recv_handler(void)
{
    co_event_clear(USER_SERIAL_RECV_EVENT);
    if( g_serial_ctrl.monitor_id )
    {
        co_timer_delete(g_serial_ctrl.monitor_id);
        g_serial_ctrl.monitor_id = 0;
    }

    ble_serial_send_data(g_serial_ctrl.uart_recv_buf, g_serial_ctrl.data_len);
    g_serial_ctrl.data_len = 0;

    co_sleep_prevent_sleep(BLE_SERIAL_PREVENT_SLEEP, false);

    hal_uart_dma_recv(UART_SERIAL, g_serial_ctrl.uart_recv_buf, BLE_SERIAL_RECV_BUF_LEN, ble_serial_recv_done_callback);
}

static void ble_serial_monitor_timer(void* arg)
{
    co_sleep_prevent_sleep(BLE_SERIAL_PREVENT_SLEEP, false);
    g_serial_ctrl.monitor_id = 0;
}

static void ble_serial_monitor_handler(void)
{
    co_event_clear(USER_SERIAL_MONITOR_EVENT);
    g_serial_ctrl.monitor_id = co_timer_create(10, NULL, CO_TIMER_ONE_SHOT, ble_serial_monitor_timer);
}

void ble_serial_recv_done_callback(uint16_t data_len)
{
    if( data_len == 1 )
    {
        co_sleep_prevent_sleep(BLE_SERIAL_PREVENT_SLEEP, true);
        g_serial_ctrl.data_len = 0;
        hal_uart_dma_recv(UART_SERIAL, g_serial_ctrl.uart_recv_buf, BLE_SERIAL_RECV_BUF_LEN, ble_serial_recv_done_callback);
    }
    else
    {
        co_event_set(USER_SERIAL_RECV_EVENT);
        g_serial_ctrl.data_len = data_len;
    }
}

void ble_serial_gpio_wakeup_callback(void)
{
    if( hal_lps_get_wakeup_source() & BIT3 )
    {
        // GPIO3 wakeup system.
        co_sleep_prevent_sleep(BLE_SERIAL_PREVENT_SLEEP, true);
        co_event_set(USER_SERIAL_MONITOR_EVENT);
    }

    if( !hal_uart_is_open(UART_SERIAL) )
    {
        hal_lps_restore_gpio(UART_RX_PIN);
        hal_iomux_set(UART_RX_PIN, 1);
        hal_gpio_input_en(UART_RX_PIN);

        hal_uart_fast_reopen(UART_SERIAL);
        while( hal_gpio_read(UART_RX_PIN) == 0 );

        hal_iomux_set(UART_RX_PIN, 0);

        hal_uart_dma_recv(UART_SERIAL, g_serial_ctrl.uart_recv_buf, BLE_SERIAL_RECV_BUF_LEN, ble_serial_recv_done_callback);
    }
}

void ble_serial_bt_wakeup_callback(void)
{
    if( !hal_uart_is_open(UART_SERIAL) )
    {
        hal_lps_restore_gpio(UART_RX_PIN);
        hal_iomux_set(UART_RX_PIN, 1);

        hal_gpio_input_en(UART_RX_PIN);
        hal_uart_fast_reopen(UART_SERIAL);

        while( hal_gpio_read(UART_RX_PIN) == 0 );
        hal_iomux_set(UART_RX_PIN, 0);

        if (hal_uart_dma_recv(UART_SERIAL, g_serial_ctrl.uart_recv_buf, 1, ble_serial_recv_done_callback) == 0)
        {
            //hal_lps_gpio_output(9, 0);
        }
        else
        {

        }
    }
}

void ble_serial_sleep(void)
{
    #if BLE_SERIAL_ENABLE_LOW_POWER == 1
    uint8_t status;

    if( hal_uart_is_sending(UART_SERIAL) )
    {
        return;
    }

    if( hal_uart_is_recv(UART_SERIAL) )
    {
        return;
    }

    status = co_sleep_enter();
    if( status == CO_DEEP_SLEEP )
    {
        uint32_t wakeup_src = co_sleep_get_wakeup_status();

        //if( wakeup_src & CO_SLEEP_GPIO_WAKEUP )
        {
            //co_printf("wakeup by gpio:%d\r\n", co_sleep_get_wakeup_gpio());
        }
    }
    #endif
}

int main(void)
{
    int loop = 1;

    sys_init(BLE_SERIAL_ENABLE_LOW_POWER, NULL, ble_stack_main_msg_handler);

    co_event_set_handler(USER_SERIAL_RECV_EVENT, ble_serial_recv_handler);
    co_event_set_handler(USER_SERIAL_MONITOR_EVENT, ble_serial_monitor_handler);

    hal_lps_set_wk_callback(LPS_SRC_GPIO_INDEX, ble_serial_gpio_wakeup_callback);
    hal_lps_set_wk_callback(LPS_SRC_BT_INDEX, ble_serial_bt_wakeup_callback);
    hal_uart_dma_recv(UART_SERIAL, g_serial_ctrl.uart_recv_buf, BLE_SERIAL_RECV_BUF_LEN, ble_serial_recv_done_callback);

    while(loop)
    {
        co_event_handler();
        hal_watchdog_reload();
        ble_serial_sleep();
    }

    return 0;
}


