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
 * @file    sys_init.c
 *
 * @brief    -
 *
 *****************************************************************************
*/

#include "co_types.h"
#include "co_event.h"
#include "co_osapi.h"
#include "co_mem.h"
#include "co_sleep.h"
#include "co_timer.h"
#include "co_msg.h"

#include "bt_types.h"
#include "bt_msg.h"
#include "bt_stack_config.h"
#include "bt_stack_api.h"

#include "sys_trace.h"
#include "sys_init.h"

#include "chip_defs.h"
#include "board.h"
#include "board_cfg.h"
#include "ble_app_config.h"
#include "ble_common_init.h"
#include "bt_ctrl_api.h"

#include "drv_flash_api.h"
#include "drv_gpio_key.h"
#include "hal_irq.h"

typedef struct
{
    uint32_t    array[8];
}flash_header_t;

sys_msg_handler_t g_usr_msg_handler;

flash_header_t g_flash_header __attribute__((section(".FLASH.HEADER"))) =
{
    /*reserved for progammed pattern*/
    0xFFFFFFFF,

    /*reserved*/
    0xFFFFFFFF,

    /*reserved*/
    0xFFFFFFFF,

    /*user data info.*/
    FLASH_SIZE,
    FLASH_BASE + USER_DATA_BASE,
    USER_DATA_SIZE,

    /*app information*/
    (((CHIP_ID_NUM + CHIP_ROM_VER)<<16) + BLE_APP_VERSION),
    ((BLE_APP_VENDOR_ID << 16) + BLE_APP_PROJECT_ID)
};


void sys_msg_handler(void)
{
    uint32_t loop = 1;
    co_msg_t msg;

    while(co_msg_dequeue(&msg) == CO_ERR_SUCCESS)
    {
        switch(msg.msg_id)
        {
        case SYS_MSG_ASSERT_IND:
            {
                HAL_SYS_DISABLE_IRQ();
                board_sys_assert_record(msg.param1, msg.param3, (char*)msg.param2);
                sys_log_print(LOG_LEVEL_ERR, LOG_MOD_APP, "assert err, param:0x%x, in function:%s, caller:0x%x\n\r", msg.param1, (char*)msg.param2, msg.param3);
                while(loop);
            }
            break;
        case SYS_MSG_STACK_ERR_IND:
            {
                HAL_SYS_DISABLE_IRQ();
                board_sys_assert_record(msg.param1, msg.param2, (char*)msg.param3);
                sys_log_print(LOG_LEVEL_ERR, LOG_MOD_APP, "assert err, status:0x%x, param2:0x%x, in function:%s\n\r", msg.param1, msg.param2, (char*)msg.param3);
                while(loop);
            }
            break;
        case SYS_MSG_KEY_IND:
            {
                if( DRV_GPIO_GET_KEY_TYPE(msg.param1) == GPIO_KEY_DOWN)
                {
                    drv_gpio_start_polling(DRV_GPIO_GET_KEY_IO(msg.param1));
                }
            }
        default:
            {
                if( g_usr_msg_handler != NULL )
                {
                    g_usr_msg_handler(msg.msg_id, msg.param1, msg.param2, msg.param3);
                }
            }
            break;
        }
    }
}

void sys_open_sleep_timer(void* arg)
{
    co_printf("enable sleep\n\r");
    co_sleep_prevent_sleep(CO_PREVENT_SLEEP_BT, false);
}

void sys_rand_init(void)
{
#define FLASH_ID_LEN 16
    uint32_t flsh_id[4];
    uint32_t seed = 0;

    drv_flash_read_unique_id((uint8_t*)flsh_id, FLASH_ID_LEN);
    seed = flsh_id[0] + flsh_id[1] + flsh_id[2] + flsh_id[3];
    seed ^= flsh_id[0];
    seed ^= flsh_id[1];
    seed ^= flsh_id[2];
    seed ^= flsh_id[3];
    srand(seed);
    co_printf("rand seed:0x%x\n\r", seed);
}

void sys_init(bool sleep_en, sys_msg_handler_t sys_msg_hdl, ble_main_msg_handler_t bt_msg_hdl)
{
    board_setup(false);
    co_mem_init();
    co_timer_init();
    sys_rand_init();

    g_usr_msg_handler = sys_msg_hdl;
    co_msg_init(sys_msg_handler);

    ble_register_ext_msg_handler(bt_msg_hdl);
    ble_common_init();
    co_sleep_init();

    if(sleep_en)
    {
        co_timer_create(SYS_OPEN_SLEEP_DELAY, NULL, CO_TIMER_ONE_SHOT, sys_open_sleep_timer);
    }
}

