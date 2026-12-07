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
 * @file    drv_gpio_key.h
 *
 * @brief    -
 *
 *****************************************************************************
*/

#ifndef __DRV_GPIO_KEY_H__
#define __DRV_GPIO_KEY_H__

#define DRV_GPIO_MAX_NUM                    3

#define DRV_GPIO_KEY_THRES_POINTS           4

// ms interval to polling key state.
#define DRV_GPIO_KEY_POLLING_INTERVAL       30

// gpio value pressed down.
#define DRV_GPIO_KEY_DOWN_VALUE             0

#define DRV_GPIO_GET_KEY_TYPE(v)            ((v) & 0xFF)

#define DRV_GPIO_GET_KEY_IO(v)              (((v)>>8) & 0xFF)


/*This gpio key driver module would use co_msg module to notify
  APP layer by message ID "SYS_MSG_KEY_IND", and param1 would be
  format as 
  gpio_num[15~8]|key_type[7~0]
  where "key_type" should be one of the following value.*/
enum DRV_GPIO_KEY_PRESS_TYPE
{
    /*once a key pressed down was detected,
    this message shall be sent. param2 and param3 set to 0.*/
    GPIO_KEY_DOWN           = 0,

    /*once a key was released, this message shall be sent. 
    param2 would be set to hold time(ms), and param3 set to 0.*/
    GPIO_KEY_UP             = 1,

    /*once a key was held and met a preset threshold time, 
    this message shall be sent. 
    param2 would be set to hold time(ms), and param3 set to 0.*/
    GPIO_KEY_PRESS          = 2,
};

int drv_gpio_key_init(const uint32_t thres_points[DRV_GPIO_KEY_THRES_POINTS]);

int drv_gpio_key_start(uint8_t gpio[DRV_GPIO_MAX_NUM], uint8_t gpio_num);

void drv_gpio_start_polling(uint8_t gpio);


#endif

