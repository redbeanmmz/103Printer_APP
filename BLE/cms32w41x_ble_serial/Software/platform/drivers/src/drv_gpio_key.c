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
 * @file    drv_gpio_key.c
 *
 * @brief    -
 *
 *****************************************************************************
*/

#include "co_types.h"
#include "co_timer.h"
#include "co_event.h"
#include "co_msg.h"
#include "co_sleep.h"
#include "sys_trace.h"

#include "core_irq_number.h"

#include "hal_gpio.h"
#include "hal_irq.h"

#include "board.h"
#include "board_cfg.h"

#include "drv_gpio_key.h"

#define DRV_GPIO_KEY_INITED      1

typedef struct
{
    /*periodic timer id*/
    uint8_t     state;
    uint32_t    key_gpio_bitmap;
    uint8_t     io2index[DRV_GPIO_MAX_NUM];
    uint8_t     timer_id[DRV_GPIO_MAX_NUM];
    uint32_t    time_hold[DRV_GPIO_MAX_NUM];
    uint32_t    time_thres[DRV_GPIO_KEY_THRES_POINTS];
}drv_gpkey_t;

drv_gpkey_t g_gpkey_ctrl;

void drv_gpio_key_polling_timer(void* arg)
{
    uint8_t       index;
    uint8_t       gpio;
    uint8_t       value;
    co_msg_t      msg;
    drv_gpkey_t * p_key = &g_gpkey_ctrl;
    
    index = ((uint32_t)arg & 0xff);

    gpio = p_key->io2index[index];
    p_key->time_hold[index] += DRV_GPIO_KEY_POLLING_INTERVAL;
    value = hal_gpio_read(gpio);

    if(value != DRV_GPIO_KEY_DOWN_VALUE)
    {
        //key released, send key up message to uplayer.
        msg.msg_id = SYS_MSG_KEY_IND;
        msg.param1 = (gpio<<8) | GPIO_KEY_UP;
        msg.param2 = p_key->time_hold[index];
        msg.param3 = 0;
        co_msg_enqueue(&msg);

        p_key->key_gpio_bitmap &= ~(1<<gpio);
        co_lptimer_delete(p_key->timer_id[index]);
        p_key->timer_id[index] = CO_TIMER_INVALID_ID;
        p_key->time_hold[index] = 0;
        hal_gpio_enable_irq(gpio, 1);
        
        if(p_key->key_gpio_bitmap == 0)
        {
            co_sleep_prevent_sleep(CO_PREVENT_SLEEP_GPIO_KEY, false);
        }
    }
    else
    {
        for(int i = 0; i < DRV_GPIO_KEY_THRES_POINTS; i++)
        {
            if(p_key->time_thres[i] && p_key->time_hold[index] >= p_key->time_thres[i])
            {
                if(p_key->time_hold[index] - p_key->time_thres[i] < DRV_GPIO_KEY_POLLING_INTERVAL)
                {
                    msg.msg_id = SYS_MSG_KEY_IND;
                    msg.param1 = (gpio<<8) | GPIO_KEY_PRESS;
                    msg.param2 = p_key->time_hold[index];
                    msg.param3 = 0;
                    co_msg_enqueue(&msg);
                    break;
                }
            }
        }
    }
}

void drv_gpio_start_polling(uint8_t gpio)
{
    uint8_t     index;
    drv_gpkey_t * p_key = &g_gpkey_ctrl;

    co_sleep_prevent_sleep(CO_PREVENT_SLEEP_GPIO_KEY, true);
    for(index = 0; index < DRV_GPIO_MAX_NUM; index++)
    {
        if( p_key->io2index[index] == gpio )
        {
            break;
        }
    }
    p_key->timer_id[index] = co_lptimer_create(DRV_GPIO_KEY_POLLING_INTERVAL, (void*)(uint32_t)index, CO_LPTIMER_HARDWARE_TIMER|CO_LPTIMER_PERIODICALLY, drv_gpio_key_polling_timer);
}

void drv_gpio_key_irq(uint8_t gpio)
{
    drv_gpkey_t * p_key = &g_gpkey_ctrl;
    
    hal_gpio_enable_irq(gpio, 0);

    if(!( p_key->key_gpio_bitmap & (1<<gpio)))
    {
        co_msg_t    msg;

        p_key->key_gpio_bitmap |= (1<<gpio);
        msg.msg_id = SYS_MSG_KEY_IND;
        msg.param1 = (gpio<<8) | GPIO_KEY_DOWN;
        msg.param2 = 0;
        msg.param3 = 0;
        co_msg_enqueue(&msg);
    }
}

int drv_gpio_key_init(const uint32_t thres_points[DRV_GPIO_KEY_THRES_POINTS])
{
    drv_gpkey_t * p_key = &g_gpkey_ctrl;
    
    p_key->state = DRV_GPIO_KEY_INITED;
    memcpy(p_key->time_thres, thres_points, sizeof(uint32_t)*DRV_GPIO_KEY_THRES_POINTS);

    return CO_ERR_SUCCESS;    
}

int drv_gpio_key_start(uint8_t gpio_array[DRV_GPIO_MAX_NUM], uint8_t gpio_num)
{
    int i;
    uint8_t gpio;
    drv_gpkey_t * p_key = &g_gpkey_ctrl;
    hal_gpio_cfg_t  cfg;

    for(i = 0; i < gpio_num && i < DRV_GPIO_MAX_NUM; i++)
    {
        gpio = gpio_array[i];
        if(gpio >= INVALID_PIN_NUM)
        {
            sys_log_print(LOG_LEVEL_ERR, LOG_MOD_GPKEY, "Invalid gpio:%d\n\r", gpio);
            return CO_ERR_INVALID_PARAM;
        }

        if(p_key->state != DRV_GPIO_KEY_INITED)
        {
            return CO_ERR_INVALID_STATE;
        }

        p_key->io2index[i] = gpio;
        cfg.callback = drv_gpio_key_irq;
        cfg.gpio_num = gpio;
        cfg.input    = true;

        if(DRV_GPIO_KEY_DOWN_VALUE)
        {
            cfg.int_cfg  = HAL_GPIO_INT_DFT_EN | HAL_GPIO_INT_LEVEL | HAL_GPIO_INT_RISING;
        }
        else
        {
            cfg.int_cfg  = HAL_GPIO_INT_DFT_EN | HAL_GPIO_INT_LEVEL;
            hal_gpio_set_pull_type(gpio, HAL_GPIO_PULL_UP);
        }

        hal_gpio_open(&cfg);
    }
    HAL_ENABLE_IRQ(GPIO_IRQn);

    return CO_ERR_SUCCESS;
}


