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
 * @file    co_timer.c
 *
 * @brief    -
 *
 *****************************************************************************
*/

#include "co_types.h"
#include "hal_timers.h"
#include "hal_irq.h"

#include "co_event.h"
#include "co_timer.h"
#include "co_msg.h"
#include "sys_trace.h"

#include "bt_ctrl_api.h"

// low power timer number, MAX 32.
#define CO_LPTIMER_NUM              6
#define NIL_NODE                    0xFF

// ms
#define LP_TIMER_DRIFT              2

//3600 Second
#define CO_LPTIMER_MIN_LEFT_MAX     (3600*1000)

enum CO_TIMER_FUNCTION_STATES
{
    CO_TIMER_CHAOS          = 0,
    CO_TIMER_INITED         = 1,
    CO_TIMER_HANDLE_EVENT   = 2,
};

enum CO_TIMER_FLAGS
{
    CO_TIMER_FLAG_EXPIRED   = 1,
    CO_TIMER_FLAG_USING     = 2,
};

typedef void(*tm_cb_t)(void*);

typedef struct
{
    uint8_t     next;
    uint8_t     pre;
    uint8_t     flag;
    uint32_t    init_ms;
    uint32_t    left_ms;
    void*       arg;
    tm_cb_t     cb;
}co_timer_node_t;

typedef struct
{
    uint8_t             state;
    uint8_t             lnk_header;
    uint8_t             free_header;
    uint32_t            min_left;
    co_timer_node_t     node_array[CO_TIMER_MAX_NUM];
}co_timer_ctrl_t;

typedef struct
{
    uint32_t    init_ms;
    uint32_t    reload_ms;
    void*       arg;
    tm_cb_t     cb;
    uint8_t     flag;
}co_lptimer_node_t;

typedef struct
{
    volatile uint32_t   min_left;
    volatile uint32_t   used_bitmap;
    volatile uint32_t   exp_bitmap;
    volatile uint8_t    num_used;
    volatile uint8_t    irq_process;
    co_lptimer_node_t   node_array[CO_LPTIMER_NUM];
}co_lptimer_ctrl_t;

co_timer_ctrl_t     g_co_timer_ctrl;
co_lptimer_ctrl_t   g_co_lptimer_ctrl;


void co_timer_irq(void)
{
/*In this function, we need do two things:
    1. find out those expired timer, and make a mark
    2. figure out the new minimum time to be set.*/
    uint8_t     id;
    uint32_t    min_left;

    co_timer_node_t* p_node;
    co_timer_ctrl_t* p_ctrl = &g_co_timer_ctrl;

    min_left = 0xFFFFFFFF;
    id = p_ctrl->lnk_header;

    while(id != NIL_NODE)
    {
        p_node = &p_ctrl->node_array[id];
        
        if(p_node->left_ms <= p_ctrl->min_left)
        {
            p_node->flag |= CO_TIMER_FLAG_EXPIRED;

            /*no matter periodic or not*/
            p_node->left_ms = p_node->init_ms;
        }
        else
        {
            p_node->left_ms -= p_ctrl->min_left;
        }

        if((p_node->left_ms < min_left) && p_node->left_ms)
        {
            min_left = p_node->left_ms;
        }
        
        id = p_node->next;
    }

    if(min_left != 0xFFFFFFFF)
    {
        p_ctrl->min_left = min_left;
        hal_gpt_timer_reload(min_left);
    }
    else
    {
        p_ctrl->min_left = 0;
    }
    co_event_set(SYS_EV_TIMER);
}

void co_lptimer_irq(void)
{
    int         i = 0;
    uint32_t    min_left;
    tm_cb_t     cb;
    void *      arg;
    co_lptimer_node_t* p_node;
    co_lptimer_ctrl_t* p_ctrl = &g_co_lptimer_ctrl;

    min_left = 0xFFFFFFFF;

    p_ctrl->irq_process = 1;
    for(; i < CO_LPTIMER_NUM; i++)
    {
        if( (1<<i) & p_ctrl->used_bitmap )
        {
            p_node = &p_ctrl->node_array[i];
            
            if(p_node->init_ms <= p_ctrl->min_left)
            {
                if(p_node->flag & CO_LPTIMER_PERIODICALLY)
                {
                    p_node->init_ms = p_node->reload_ms;
                }
                else
                {
                    p_node->init_ms = 0;
                }
                
                if(p_node->flag & CO_LPTIMER_HARDWARE_TIMER)
                {
                    cb  = p_node->cb;
                    arg = p_node->arg;
                    if(!(p_node->flag & CO_LPTIMER_PERIODICALLY))
                    {
                        p_ctrl->used_bitmap &= ~(1<<i);
                        p_ctrl->num_used--;
                    }

                    if(cb != NULL)
                    {
                        cb(arg);
                    }
                }
                else
                {
                    p_ctrl->exp_bitmap |= (1<<i);
                }
            }
            else
            {
                p_node->init_ms -= p_ctrl->min_left;
            }

            if((p_node->init_ms < min_left) && p_node->init_ms)
            {
                min_left = p_node->init_ms;
            }
        }
    }

    if(min_left != 0xFFFFFFFF)
    {
        if(min_left > CO_LPTIMER_MIN_LEFT_MAX)
        {
            p_ctrl->min_left = CO_LPTIMER_MIN_LEFT_MAX;
        }
        else
        {
            p_ctrl->min_left = min_left;
        }
        bt_ctrl_timer_open(p_ctrl->min_left);
    }
    else
    {
        p_ctrl->min_left = 0;
    }

    if(p_ctrl->exp_bitmap)
    {
        co_event_set(SYS_EV_LPTIMER); 
    }
    p_ctrl->irq_process = 0;
}

void co_timer_remove(uint8_t id)
{
    co_timer_ctrl_t* p_ctrl = &g_co_timer_ctrl;

    /*reomove from link list*/
    if(id == p_ctrl->lnk_header)
    {
        p_ctrl->lnk_header = p_ctrl->node_array[id].next;

        if(p_ctrl->lnk_header != NIL_NODE)
        {
            p_ctrl->node_array[p_ctrl->lnk_header].pre = NIL_NODE;
        }
    }
    else
    {
        uint8_t pre  = p_ctrl->node_array[id].pre;
        uint8_t next = p_ctrl->node_array[id].next;
        
        p_ctrl->node_array[pre].next = next;

        /*the last one*/
        if(next != NIL_NODE)
        {
            p_ctrl->node_array[next].pre = pre;
        }
    }

    /*recycle this node*/
    if(p_ctrl->free_header == NIL_NODE)
    {
        p_ctrl->free_header = id;
        p_ctrl->node_array[id].next = NIL_NODE;
    }
    else
    {
        p_ctrl->node_array[id].next = p_ctrl->free_header;
        p_ctrl->free_header = id;
    }
}

void co_timer_event_handler(void)
{
    uint8_t     next;
    uint8_t     id;
    tm_cb_t     cb;
    void *      arg;
    co_timer_node_t* p_node;
    co_timer_ctrl_t* p_ctrl = &g_co_timer_ctrl;

    id = p_ctrl->lnk_header;

    while(id != NIL_NODE)
    {
        next = p_ctrl->node_array[id].next;
        p_node = &p_ctrl->node_array[id];
        
        if(p_node->flag & CO_TIMER_FLAG_EXPIRED)
        {
            p_node->flag &= ~CO_TIMER_FLAG_EXPIRED;
            cb  = p_node->cb;
            arg = p_node->arg; 

            /*this is a single shot timer.*/
            if(p_node->left_ms == 0)
            {
                HAL_SYS_DISABLE_IRQ();
                co_timer_remove(id);
                p_node->flag  = 0;
                HAL_SYS_ENABLE_IRQ();
            }
            
            if(cb != NULL)
            {
                cb(arg);
            }
        }
        id = next;
    }
    
    co_event_clear(SYS_EV_TIMER);
}

void co_lptimer_event_handler(void)
{
    uint8_t     i = 0;
    tm_cb_t     cb;
    uint32_t    exp_bitmap;
    void *      arg;
    co_lptimer_node_t*  p_node;
    co_lptimer_ctrl_t*  p_ctrl = &g_co_lptimer_ctrl;

    exp_bitmap = p_ctrl->exp_bitmap;

    co_event_clear(SYS_EV_LPTIMER);
    
    for(; i < CO_LPTIMER_NUM; i++)
    {
        if((1<<i) & exp_bitmap)
        {
            HAL_SYS_DISABLE_IRQ();
            p_node = &p_ctrl->node_array[i];

            if(!(p_node->flag & CO_LPTIMER_PERIODICALLY))
            {
                p_ctrl->used_bitmap &= ~(1<<i);
                p_ctrl->num_used--;
            }
            
            p_ctrl->exp_bitmap  &= ~(1<<i);
            cb  = p_node->cb;
            arg = p_node->arg;
            HAL_SYS_ENABLE_IRQ();

            if(cb != NULL)
            {
                cb(arg);
            }
        }
    }

    //SYS_ASSERT_ERR(p_ctrl->num_used < CO_LPTIMER_NUM, p_ctrl->num_used);
}


void co_timer_init(void)
{
    int     i = 0;
    co_timer_ctrl_t* p_ctrl = &g_co_timer_ctrl;

    memset(p_ctrl, 0, sizeof(co_timer_ctrl_t));
    
    for(; i < CO_TIMER_MAX_NUM - 1; i++)
    {
        p_ctrl->node_array[i].next = i + 1;
    }

    p_ctrl->node_array[i].next = NIL_NODE;
    p_ctrl->lnk_header  = NIL_NODE;
    p_ctrl->free_header = 0;

    co_event_set_handler(SYS_EV_TIMER, co_timer_event_handler);
    hal_gpt_timer_open(co_timer_irq);

    co_event_set_handler(SYS_EV_LPTIMER, co_lptimer_event_handler);
    bt_ctrl_timer_init(co_lptimer_irq);

    p_ctrl->state = CO_TIMER_INITED;
}

uint8_t co_timer_create(uint32_t ms, void* arg, uint8_t periodic, void(*timeout_cb)(void* arg))
{
    uint32_t    delta_ms;
    uint32_t    cur_left;
    uint8_t     id;
    co_timer_node_t* p_node;
    co_timer_ctrl_t* p_ctrl = &g_co_timer_ctrl;

    if(p_ctrl->state == CO_TIMER_CHAOS)
    {
        sys_log_print(LOG_LEVEL_ERR, LOG_MOD_TIMER, "timer mod has not been inited\n\r");
        return 0;
    }
    
    if(p_ctrl->free_header == NIL_NODE)
    {
        sys_log_print(LOG_LEVEL_ERR, LOG_MOD_TIMER, "timer is full\n\r");
        return 0;
    }

    HAL_SYS_DISABLE_IRQ();
    id = p_ctrl->free_header;
    p_node = &p_ctrl->node_array[id];
    p_node->arg  = arg;
    p_node->cb   = timeout_cb;
    p_node->flag = CO_TIMER_FLAG_USING;

    /*update free header.*/
    p_ctrl->free_header = p_ctrl->node_array[id].next;

    /*the new one to be the header.*/
    if(p_ctrl->lnk_header == NIL_NODE)
    {
         p_ctrl->lnk_header = id;
         p_node->next = NIL_NODE;
         p_node->pre  = NIL_NODE;

        p_ctrl->min_left = ms;
        p_node->left_ms  = ms;
        hal_gpt_timer_start(ms);
    }
    else
    {
        cur_left = hal_gpt_timer_get_current();
        if(cur_left == 0)
        {
            /*cause load gpt timer's current value would spent 2 cycles, 
                so, when user create a smaller period timer immediately after the previous
                one, hal_gpt_timer_get_current() function would return 0.*/
            cur_left = p_ctrl->min_left;
        }

        //SYS_ASSERT_ERR((p_ctrl->min_left >= cur_left), p_ctrl->min_left);
        
        delta_ms = p_ctrl->min_left - cur_left;
        
        if(ms < cur_left)
        {
            if(delta_ms != 0)
            {
                uint8_t index = p_ctrl->lnk_header;
            
                while(index != NIL_NODE)
                {
                    p_ctrl->node_array[index].left_ms -= delta_ms;
                    index = p_ctrl->node_array[index].next;
                }
            }
            p_ctrl->min_left = ms;
            p_node->left_ms  = ms;
            hal_gpt_timer_start(ms);
        }
        else if(ms == cur_left)
        {
            p_node->left_ms = p_ctrl->min_left;
        }
        else
        {
            p_node->left_ms = ms + delta_ms;
        }

        p_ctrl->node_array[id].pre  = NIL_NODE;
        p_ctrl->node_array[id].next = p_ctrl->lnk_header;
        p_ctrl->node_array[p_ctrl->lnk_header].pre = id;
        p_ctrl->lnk_header = id;
    }
    
    if(periodic)
    {
        p_node->init_ms = ms;
    }
    else
    {
        p_node->init_ms = 0;
    }

    HAL_SYS_ENABLE_IRQ();

    return id + 1;
}

uint8_t co_timer_delete(uint8_t timer_id)
{
    uint8_t id = timer_id -1;
    co_timer_ctrl_t* p_ctrl = &g_co_timer_ctrl;

    if(timer_id == 0 || timer_id > CO_TIMER_MAX_NUM)
    {
        sys_log_print(LOG_LEVEL_ERR, LOG_MOD_TIMER, "timer_id is invalid\n\r");
        return CO_ERR_INVALID_PARAM;
    }

    HAL_SYS_DISABLE_IRQ();
    
    if(p_ctrl->node_array[id].flag == 0)
    {
        sys_log_print(LOG_LEVEL_ERR, LOG_MOD_TIMER, "inactive timer to stop\n\r");
        HAL_SYS_ENABLE_IRQ();
        return CO_ERR_INVALID_STATE;
    }
    
    co_timer_remove(id);
    p_ctrl->node_array[id].flag = 0;

    if(p_ctrl->min_left == p_ctrl->node_array[id].left_ms || p_ctrl->lnk_header == NIL_NODE)
    {
        uint32_t ms;
        uint32_t cur_left = hal_gpt_timer_get_current();

        if(p_ctrl->min_left < cur_left)
        {
            sys_log_print(LOG_LEVEL_ERR, LOG_MOD_TIMER, "err occured, min_left < cur_left\n\r");
            ms = 0;
        }
        else
        {
            ms = p_ctrl->min_left - cur_left;
        }
        
        hal_gpt_timer_stop();

        /*find out the minimum one*/
        if(p_ctrl->lnk_header != NIL_NODE)
        {
            uint32_t min_left = 0xFFFFFFFF;

            id = p_ctrl->lnk_header;
            
            while(id != NIL_NODE)
            {
                p_ctrl->node_array[id].left_ms -= ms;
                
                if(p_ctrl->node_array[id].left_ms < min_left)
                {
                    min_left = p_ctrl->node_array[id].left_ms;
                }
                id = p_ctrl->node_array[id].next;
            }

            p_ctrl->min_left = min_left;
            hal_gpt_timer_start(min_left);
        }
        else
        {
            p_ctrl->min_left = 0;
        }
    }

    HAL_SYS_ENABLE_IRQ();
    
    return CO_ERR_SUCCESS;
}


uint8_t co_timer_change(uint8_t timer_id, uint32_t ms)
{
    uint32_t cur_left;
    uint32_t delta_ms;
    uint8_t  id = timer_id - 1;
    co_timer_node_t* p_node;
    co_timer_ctrl_t* p_ctrl = &g_co_timer_ctrl;

    if(timer_id == 0 || timer_id > CO_TIMER_MAX_NUM)
    {
        sys_log_print(LOG_LEVEL_ERR, LOG_MOD_TIMER, "timer_id is invalid\n\r");
        return CO_ERR_INVALID_PARAM;
    }

    HAL_SYS_DISABLE_IRQ();

    p_node = &p_ctrl->node_array[id];
    if(p_node->flag == 0)
    {
        sys_log_print(LOG_LEVEL_ERR, LOG_MOD_TIMER, "inactive timer to change\n\r");
        HAL_SYS_ENABLE_IRQ();
        return CO_ERR_INVALID_STATE;
    }

    if(p_node->init_ms)
    {
        p_node->init_ms = ms;
    }
    
    cur_left = hal_gpt_timer_get_current();
    if(cur_left == 0)
    {
        /*cause load gpt timer's current value would spent 2 cycles, 
            so, when user create a smaller period timer immediately after the previous
            one, hal_gpt_timer_get_current() function would return 0.*/
        cur_left = p_ctrl->min_left;
    }
    
    delta_ms = p_ctrl->min_left - cur_left;
    
    if(ms < cur_left)
    {
        uint8_t index = p_ctrl->lnk_header;
    
        while(index != NIL_NODE)
        {
            p_ctrl->node_array[index].left_ms -= delta_ms;
            index = p_ctrl->node_array[index].next;
        }
        p_ctrl->min_left = ms;
        p_node->left_ms  = ms;

        hal_gpt_timer_start(ms);
    }
    else if(ms == cur_left)
    {
        p_node->left_ms = p_ctrl->min_left;
    }
    else
    {
        p_node->left_ms = ms + delta_ms;
    }
    HAL_SYS_ENABLE_IRQ();

    return CO_ERR_SUCCESS;
}

void co_timer_wakeup_init(void)
{
    int     i = 0;
    co_timer_ctrl_t* p_ctrl = &g_co_timer_ctrl;

    memset(p_ctrl, 0, sizeof(co_timer_ctrl_t));
    
    for(; i < CO_TIMER_MAX_NUM - 1; i++)
    {
        p_ctrl->node_array[i].next = i + 1;
    }

    p_ctrl->node_array[i].next = NIL_NODE;
    p_ctrl->lnk_header  = NIL_NODE;
    p_ctrl->free_header = 0;
    
    hal_gpt_timer_wakeup();

    p_ctrl->state = CO_TIMER_INITED;
}

bool co_timer_is_idle(void)
{
    co_timer_ctrl_t* p_ctrl = &g_co_timer_ctrl;

    if(p_ctrl->lnk_header == NIL_NODE)
    {
        return true;
    }
    
    return false;
}

uint32_t co_timer_get_left(void)
{
    uint32_t    left_ms;
    co_timer_ctrl_t* p_ctrl = &g_co_timer_ctrl;

    if(p_ctrl->lnk_header == NIL_NODE)
    {
        return 0;
    }

    if( p_ctrl->min_left != 0 )
    {
        left_ms = hal_gpt_timer_get_current();
        if( left_ms == 0 )
        {
            return p_ctrl->min_left;
        }
        else
        {
            return left_ms;
        }
    }
    
    return 0;
}

void co_timer_wakeup_reload(uint32_t left_ms)
{
    hal_gpt_timer_wakeup();

    if(left_ms == 0)
    {
        uint8_t     id;
        uint32_t    min_left;

        co_timer_node_t* p_node;
        co_timer_ctrl_t* p_ctrl = &g_co_timer_ctrl;

        min_left = 0xFFFFFFFF;
        id = p_ctrl->lnk_header;

        while(id != NIL_NODE)
        {
            p_node = &p_ctrl->node_array[id];
            
            if(p_node->left_ms <= p_ctrl->min_left)
            {
                p_node->flag |= CO_TIMER_FLAG_EXPIRED;

                /*no matter periodic or not*/
                p_node->left_ms = p_node->init_ms;
            }
            else
            {
                p_node->left_ms -= p_ctrl->min_left;
            }

            if((p_node->left_ms < min_left) && p_node->left_ms)
            {
                min_left = p_node->left_ms;
            }
            
            id = p_node->next;
        }

        if(min_left != 0xFFFFFFFF)
        {
            p_ctrl->min_left = min_left;
            hal_gpt_timer_start(min_left);
        }
        else
        {
            p_ctrl->min_left = 0;
        }
        co_event_set(SYS_EV_TIMER);
    }
    else
    {
        hal_gpt_timer_start(left_ms);
    }
}

uint8_t co_lptimer_create(uint32_t ms, void* arg, uint8_t flag, void(*cb)(void*))
{
    uint8_t     i = 0;
    co_lptimer_node_t*  p_node = NULL;
    co_lptimer_ctrl_t*  p_ctrl = &g_co_lptimer_ctrl;

    if(p_ctrl->num_used >= CO_LPTIMER_NUM)
    {
        sys_log_print(LOG_LEVEL_ERR, LOG_MOD_TIMER, "lptimer is full\n\r");
        return CO_TIMER_INVALID_ID;
    }

    if(p_ctrl->irq_process)
    {
        sys_log_print(LOG_LEVEL_ERR, LOG_MOD_TIMER, "lptimer in irq\n\r");
        return CO_TIMER_INVALID_ID;
    }

    HAL_SYS_DISABLE_IRQ();

    if(p_ctrl->min_left == 0)
    {
        if(ms > CO_LPTIMER_MIN_LEFT_MAX)
        {
            p_ctrl->min_left = CO_LPTIMER_MIN_LEFT_MAX;
        }
        else
        {
            p_ctrl->min_left = ms;
        }

        p_node = &p_ctrl->node_array[0];
        p_node->arg     = arg;
        p_node->cb      = cb;
        p_node->flag    = flag;
        p_node->reload_ms = ms;
        
        p_ctrl->used_bitmap |= (1 << 0);
        p_ctrl->num_used++;

        p_node->init_ms  = ms;
        bt_ctrl_timer_open(p_ctrl->min_left);
    }
    else
    {
        int j = 0;
        uint32_t left = bt_ctrl_timer_get_left();
        uint32_t elapsed = p_ctrl->min_left - left;

        if(p_ctrl->min_left > elapsed)
        {
            p_ctrl->min_left -= elapsed;
        }

        i = 0xff;
        for(; j < CO_LPTIMER_NUM; j++)
        {
            if((1<<j) & p_ctrl->used_bitmap)
            {
                p_node = &p_ctrl->node_array[j];

                if(p_node->init_ms >= elapsed)
                {
                    p_node->init_ms -= elapsed;
                }
            }
            else
            {
                if(i == 0xff)
                {
                    i = j;
                }
            }
        }

        p_node = &p_ctrl->node_array[i];
        p_node->arg     = arg;
        p_node->cb      = cb;
        p_node->flag    = flag;
        p_node->reload_ms = ms;
        
        p_ctrl->used_bitmap |= (1 << i);
        p_ctrl->num_used++;

        if(ms < left)
        {
            //reload timer.
            p_ctrl->min_left = ms;
            p_node->init_ms  = ms;
            bt_ctrl_timer_reload(ms);
        }
        else
        {
            p_node->init_ms = ms;
        }
    }

    HAL_SYS_ENABLE_IRQ();

    sys_log_print(LOG_LEVEL_DBG, LOG_MOD_TIMER, "lp create, id:%d, ms:%d, min_left:%d, timer num:%d\n\r", i+1, ms, p_ctrl->min_left, p_ctrl->num_used);
    
    return i+1;
}


uint8_t co_lptimer_delete(uint8_t timer_id)
{
    uint8_t     i = 0;
    uint32_t    elapsed;
    co_lptimer_node_t*  p_node;
    co_lptimer_ctrl_t*  p_ctrl = &g_co_lptimer_ctrl;

    if(timer_id == CO_TIMER_INVALID_ID || timer_id > CO_LPTIMER_NUM)
    {
        sys_log_print(LOG_LEVEL_ERR, LOG_MOD_TIMER, "invalid lptimer\n\r");
        return CO_ERR_INVALID_PARAM;
    }
    
    sys_log_print(LOG_LEVEL_DBG, LOG_MOD_TIMER, "lp del, id:%d, timer nums:%d\n\r", timer_id, p_ctrl->num_used);
    timer_id--;
    
    if((1 << timer_id) & p_ctrl->used_bitmap)
    {
        HAL_SYS_DISABLE_IRQ();
        p_ctrl->used_bitmap &= ~(1 << timer_id);
        p_ctrl->exp_bitmap &= ~(1 << timer_id);
        p_ctrl->num_used--;

        //SYS_ASSERT_ERR(p_ctrl->num_used < CO_LPTIMER_NUM, p_ctrl->num_used);

        p_node = &p_ctrl->node_array[timer_id];
        
        if(p_ctrl->num_used > 0)
        {
            if(p_ctrl->irq_process)
            {
                p_node->init_ms = 0;
            }
            else if(p_node->init_ms == p_ctrl->min_left)
            {
                //find out minimum one.
                uint32_t min_left = 0xFFFFFFFF;

                elapsed = p_ctrl->min_left - bt_ctrl_timer_get_left();
                
                for(; i < CO_LPTIMER_NUM; i++ )
                {
                    if((1 << i) & p_ctrl->used_bitmap)
                    {
                        p_node = &p_ctrl->node_array[i];
                        p_node->init_ms -= elapsed;

                        if(min_left > p_node->init_ms)
                        {
                            min_left = p_node->init_ms;
                        }
                    }
                }
                
                if( min_left > CO_LPTIMER_MIN_LEFT_MAX )
                {
                    min_left = CO_LPTIMER_MIN_LEFT_MAX;
                }

                sys_log_print(LOG_LEVEL_DBG, LOG_MOD_TIMER, "lp delete min_left:%d\n\r", min_left);

                p_ctrl->min_left = min_left;
                bt_ctrl_timer_reload(min_left);
            }
        }
        else
        {
            p_ctrl->min_left = 0;
            bt_ctrl_timer_delete();
        }
        HAL_SYS_ENABLE_IRQ();
    }
    else
    {
        sys_log_print(LOG_LEVEL_ERR, LOG_MOD_TIMER, "inactive lptimer\n\r");
        return CO_ERR_INVALID_STATE;        
    }
    
    return CO_ERR_SUCCESS;
}


uint8_t co_lptimer_change(uint8_t timer_id, uint32_t ms)
{
    uint8_t  id = timer_id - 1;
    co_lptimer_node_t* p_node;
    co_lptimer_ctrl_t* p_ctrl = &g_co_lptimer_ctrl;

    HAL_SYS_DISABLE_IRQ();
    
    if(!((1<<id) & p_ctrl->used_bitmap) || ms == 0)
    {
        sys_log_print(LOG_LEVEL_ERR, LOG_MOD_TIMER, "inactive timer to change\n\r");
        HAL_SYS_ENABLE_IRQ();
        return CO_ERR_INVALID_PARAM;
    }

    p_node = &p_ctrl->node_array[id];
    p_node->init_ms = ms;
    p_node->reload_ms = ms;

    if(!p_ctrl->irq_process)
    {
        //find out minimum one.
        uint32_t min_left = 0xFFFFFFFF;
        uint32_t elapsed = p_ctrl->min_left - bt_ctrl_timer_get_left();

        p_node->init_ms += elapsed;
        
        for(int i = 0; i < CO_LPTIMER_NUM; i++ )
        {
            if((1 << i) & p_ctrl->used_bitmap)
            {
                p_node = &p_ctrl->node_array[i];
                p_node->init_ms -= elapsed;

                if(min_left > p_node->init_ms)
                {
                    min_left = p_node->init_ms;
                }
            }
        }
        
        if( min_left > CO_LPTIMER_MIN_LEFT_MAX )
        {
            min_left = CO_LPTIMER_MIN_LEFT_MAX;
        }

        sys_log_print(LOG_LEVEL_INFO, LOG_MOD_TIMER, "lp change min_left:%d\n\r", min_left);

        p_ctrl->min_left = min_left;
        bt_ctrl_timer_reload(min_left);
    }

    HAL_SYS_ENABLE_IRQ();

    return CO_ERR_SUCCESS;
}


bool co_lptimer_is_coming(void)
{
    co_lptimer_ctrl_t*  p_ctrl = &g_co_lptimer_ctrl;

    if(p_ctrl->min_left != 0)
    {
        if(bt_ctrl_timer_get_left() < LP_TIMER_DRIFT)
        {
            return true;
        }
    }
    return false;
}

bool co_lptimer_is_running(uint8_t timer_id, void(*cb)(void*))
{
    uint8_t  id = timer_id - 1;
    co_lptimer_node_t* p_node;
    co_lptimer_ctrl_t* p_ctrl = &g_co_lptimer_ctrl;
    
    if(!((1<<id) & p_ctrl->used_bitmap))
    {
        return false;
    }

    p_node = &p_ctrl->node_array[id];

    if(p_node->cb == cb)
    {
        return true;
    }
    return false;
}

uint32_t co_lptimer_get_left(uint8_t timer_id)
{
    uint32_t elapsed;
    uint8_t  id = timer_id - 1;
    co_lptimer_node_t* p_node;
    co_lptimer_ctrl_t* p_ctrl = &g_co_lptimer_ctrl;

    if(!((1<<id) & p_ctrl->used_bitmap) )
    {
        sys_log_print(LOG_LEVEL_ERR, LOG_MOD_TIMER, "get left, invalid tmr id\n\r");
        return CO_ERR_INVALID_PARAM;
    }

    elapsed = p_ctrl->min_left - bt_ctrl_timer_get_left();
    p_node = &p_ctrl->node_array[id];
    
    return p_node->init_ms - elapsed;

}

