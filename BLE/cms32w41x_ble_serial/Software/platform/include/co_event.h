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
 * @file    co_event.h
 *
 * @brief    -
 *
 *****************************************************************************
*/

#ifndef __CO_EVENT_H__
#define __CO_EVENT_H__

enum SYS_EVENT
{
    SYS_EV_BT_CORE_MSG              = 0,
    SYS_EV_KEY_PRESS,
    SYS_EV_BT_HOST_MSG,
    SYS_EV_BT_CORE_INITED,
    SYS_EV_AUDIO_RECORD,
    SYS_EV_TIMER,
    SYS_EV_LPTIMER,
    SYS_EV_MSG,
    SYS_EV_CHARGER,
    SYS_EV_USER_DEFINE,

    SYS_EV_MAX                      = 32,
};


/**
 **************************************************************************************
 * @brief  This function is used to init event module.
 *
 * @return none.
 *************************************************************************************
 */
void co_event_init(void);

/**
 **************************************************************************************
 * @brief  This function is used to set an event.
 *
 * @param  event, event to be set.
 *
 * @return none.
 *************************************************************************************
 */
void co_event_set(uint8_t event);

void co_event_clear(uint8_t event);

void co_event_set_handler(uint8_t event, void (*handler)(void));

void co_event_handler(void);

bool co_event_is_pending(void);

#endif

