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
 * @file    hal_ticks.c
 *
 * @brief    -
 *
 *****************************************************************************
*/

#include "co_types.h"
#include "register.h"
#include "core_irq_number.h"
#include "hal_timers.h"
#include "hal_irq.h"
#include "hal_sys.h"

#define portNVIC_SYSTICK_CTRL       ( ( volatile uint32_t *) 0xe000e010 )
#define portNVIC_SYSTICK_LOAD       ( ( volatile uint32_t *) 0xe000e014 )
#define portNVIC_SYSTICK_CURR       ( ( volatile uint32_t *) 0xe000e018 )

#define portNVIC_INT_CTRL           ( ( volatile uint32_t *) 0xe000ed04 )
#define portNVIC_SYSPRI2            ( ( volatile uint32_t *) 0xe000ed20 )
#define portNVIC_SYSTICK_CLK        0x00000004
#define portNVIC_SYSTICK_INT        0x00000002
#define portNVIC_SYSTICK_ENABLE     0x00000001
#define portNVIC_PENDSVSET          0x10000000
#define portMIN_INTERRUPT_PRIORITY	( 255UL )
#define portNVIC_PENDSV_PRI         ( portMIN_INTERRUPT_PRIORITY << 16UL )
#define portNVIC_SYSTICK_PRI        ( portMIN_INTERRUPT_PRIORITY << 24UL )

void (*g_sys_tick_irq_cb)(void);

void hal_ms_delay(uint16_t ms)
{
    uint32_t us = ms*1000;
    {
        us = us<<3;
    }
    
    while(us--);

}

void hal_sys_tick_irq_handler( void )
{
    if(g_sys_tick_irq_cb != NULL)
    {
        g_sys_tick_irq_cb();
    }
}
/*-----------------------------------------------------------*/

/*
 * Setup the systick timer to generate the tick interrupts at the required
 * frequency.
 */
uint8_t hal_sys_enable_tick_timer(uint32_t ms, void(*usr_cb)(void))
{
    uint32_t freq = 32000000;
    uint32_t ms_p = 1000/ms;

    if(ms > 1000)
    {
    //shoud not max than 1S
        return CO_ERR_INVALID_PARAM;
    }

    HAL_DISABLE_IRQ(SysTick_IRQn);

    freq = freq/ms_p;
    
    g_sys_tick_irq_cb = usr_cb;
    
	/* Configure SysTick to interrupt at the requested rate. */
    *(portNVIC_SYSTICK_CURR) = 0;
	*(portNVIC_SYSTICK_LOAD) = freq - 1UL;
	*(portNVIC_SYSTICK_CTRL) = portNVIC_SYSTICK_CLK | portNVIC_SYSTICK_INT | portNVIC_SYSTICK_ENABLE;

    NVIC_SetPriority(SysTick_IRQn, 1);
    HAL_IRQ_HANDLER_SET(SysTick_IRQn, (uint32_t)hal_sys_tick_irq_handler);
    HAL_ENABLE_IRQ(SysTick_IRQn);

    return CO_ERR_SUCCESS;
}

void hal_sys_disable_tick_timer(void)
{
    HAL_DISABLE_IRQ(SysTick_IRQn);

    *(portNVIC_SYSTICK_CTRL) &= ~(portNVIC_SYSTICK_CLK | portNVIC_SYSTICK_INT | portNVIC_SYSTICK_ENABLE);
}

void hal_sys_enable_tick_counter(bool enable)
{
    if( enable )
    {
        *(portNVIC_SYSTICK_CURR) = 0;
    	*(portNVIC_SYSTICK_LOAD) = 0xFFFFFFUL;
    	*(portNVIC_SYSTICK_CTRL) = portNVIC_SYSTICK_CLK | portNVIC_SYSTICK_ENABLE;
    }
    else
    {
        *(portNVIC_SYSTICK_CTRL) &= ~(portNVIC_SYSTICK_CLK | portNVIC_SYSTICK_ENABLE);
    }
}

uint32_t hal_sys_read_tick_count(void)
{
    uint32_t cur = *portNVIC_SYSTICK_CURR;
    
    return 0xFFFFFF - cur;
}


