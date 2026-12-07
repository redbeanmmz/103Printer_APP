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
 * @file    co_event.c
 *
 * @brief    -
 *
 *****************************************************************************
*/

#include "co_types.h"
#include "chip_defs.h"
#include "co_event.h"

#include "hal_watchdog.h"
#include "hal_irq.h"


typedef struct
{
#ifdef OS_SUPPORT
    os_handle           group_handle;
#endif

    volatile uint32_t   event_field;
    void (*event_handler[SYS_EV_MAX])(void);
}co_event_ctrl_t;


co_event_ctrl_t  sys_event_ctrl;

void co_event_init(void)
{
    co_event_ctrl_t* p_ctrl = &sys_event_ctrl;

#ifdef OS_SUPPORT
    p_ctrl->group_handle = co_group_bits_create();
#endif

    p_ctrl->event_field = 0;
    memset(&p_ctrl->event_handler, 0, SYS_EV_MAX *sizeof(void*));
}

void co_event_set(uint8_t event)
{
    co_event_ctrl_t* p_ctrl = &sys_event_ctrl;

#ifdef OS_SUPPORT
    co_group_bits_set(p_ctrl->group_handle, 1 << event);
#else
    if(event >= SYS_EV_MAX)
    {
        return ;
    }
    HAL_SYS_DISABLE_IRQ();
    p_ctrl->event_field |= 1 << event;
    HAL_SYS_ENABLE_IRQ();
#endif
}

void co_event_clear(uint8_t event)
{
    co_event_ctrl_t* p_ctrl = &sys_event_ctrl;

#ifdef OS_SUPPORT
    co_group_bits_clear(p_ctrl->group_handle, 1 << event);
#else
    HAL_SYS_DISABLE_IRQ();
    p_ctrl->event_field &= ~(1 << event);
    HAL_SYS_ENABLE_IRQ();
#endif
}


void co_event_set_handler(uint8_t event, void (*handler)(void))
{
    co_event_ctrl_t* p_ctrl = &sys_event_ctrl;

    if(event >= SYS_EV_MAX)
    {
        return ;
    }
    
    HAL_SYS_DISABLE_IRQ();
    p_ctrl->event_handler[event] = handler;

#ifdef OS_SUPPORT
    p_ctrl->event_field         |= (1 << event); 
#endif
    HAL_SYS_ENABLE_IRQ();
}

void co_event_handler(void)
{
    uint8_t     event;
    uint32_t    event_bits;
    co_event_ctrl_t* p_ctrl = &sys_event_ctrl;

#ifdef OS_SUPPORT
    while(1)
    {
        event_bits = co_group_bits_wait(p_ctrl->group_handle, p_ctrl->event_field);

        event = 31 - __builtin_clz(event_bits);
        
        if(p_ctrl->event_handler[event] != NULL)
        {
            p_ctrl->event_handler[event]();
        }
    }
#else
    event_bits = p_ctrl->event_field;
    
    while(event_bits)
    {
        event = 0;
        for(; event < SYS_EV_MAX; event++)
        {
            if((1 << event) & event_bits)
            {
                if(p_ctrl->event_handler[event] != NULL)
                {
                    hal_watchdog_reload();
                    p_ctrl->event_handler[event]();
                    break;
                }
            }
        }
        event_bits = p_ctrl->event_field;
    }
#endif
}

bool co_event_is_pending(void)
{
    if(sys_event_ctrl.event_field)
    {
        return true;
    }
    return false;
}

