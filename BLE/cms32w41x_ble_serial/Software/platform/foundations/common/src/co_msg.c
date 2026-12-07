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
 * @file    co_msg.c
 *
 * @brief    -
 *
 *****************************************************************************
*/

#include "co_types.h"
#include "co_event.h"
#include "co_msg.h"

#include "hal_irq.h"

#include "sys_trace.h"

typedef struct
{
    uint8_t         head;
    uint8_t         tail;
    uint8_t         left;
    co_msg_t        msg_array[CO_MSG_ARRAY_NUM];
}co_msg_ctrl_t;

co_msg_ctrl_t g_msg_ctrl;

void co_msg_init(void(*msg_handler)(void))
{
    memset(&g_msg_ctrl, 0, sizeof(g_msg_ctrl));
    g_msg_ctrl.left = CO_MSG_ARRAY_NUM;
    
    co_event_set_handler(SYS_EV_MSG, msg_handler);
}

uint8_t co_msg_enqueue(const co_msg_t *msg)
{
    co_msg_ctrl_t* p_msg_ctrl = &g_msg_ctrl;
    
    if( msg == NULL )
    {
        sys_log_print(LOG_LEVEL_DBG, LOG_MOD_MSG, "enque invalid param\n\r");
        return CO_ERR_INVALID_PARAM;
    }
    
    if(p_msg_ctrl->left == 0)
    {
        sys_log_print(LOG_LEVEL_ERR, LOG_MOD_MSG, "queue is full\n\r");
        return CO_ERR_OUT_OF_MEMORY;
    }
    
    HAL_SYS_DISABLE_IRQ();
    memcpy(&p_msg_ctrl->msg_array[p_msg_ctrl->tail], msg, sizeof(co_msg_t));
    p_msg_ctrl->tail++;
    p_msg_ctrl->left--;
    
    if(p_msg_ctrl->tail == CO_MSG_ARRAY_NUM)
    {
        p_msg_ctrl->tail = 0;
    }
    HAL_SYS_ENABLE_IRQ();

    co_event_set(SYS_EV_MSG);

    return CO_ERR_SUCCESS;
}

uint8_t co_msg_dequeue(co_msg_t *msg)
{
    co_msg_ctrl_t* p_msg_ctrl = &g_msg_ctrl;
    
    if( msg == NULL )
    {
        sys_log_print(LOG_LEVEL_DBG, LOG_MOD_MSG, "deque invalid param\n\r");
        return CO_ERR_INVALID_PARAM;
    }
    
    if(p_msg_ctrl->left == CO_MSG_ARRAY_NUM)
    {
        return CO_ERR_EMPTY_QUEUE;
    }

    if(p_msg_ctrl->left == (CO_MSG_ARRAY_NUM-1))
    {
        co_event_clear(SYS_EV_MSG);
    }

    HAL_SYS_DISABLE_IRQ();
    memcpy(msg, &p_msg_ctrl->msg_array[p_msg_ctrl->head], sizeof(co_msg_t));
    p_msg_ctrl->head++;
    p_msg_ctrl->left++;
    
    if(p_msg_ctrl->head == CO_MSG_ARRAY_NUM)
    {
        p_msg_ctrl->head = 0;
    }
    HAL_SYS_ENABLE_IRQ();

    return CO_ERR_SUCCESS;
}

uint8_t co_msg_get_cur_number(void)
{
    return (CO_MSG_ARRAY_NUM - g_msg_ctrl.left);
}



