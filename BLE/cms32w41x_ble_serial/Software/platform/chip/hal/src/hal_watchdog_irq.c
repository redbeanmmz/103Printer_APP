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
 * @file    hal_watchdog_irq.c
 *
 * @brief    -
 *
 *****************************************************************************
*/

#include "co_types.h"
#include "register.h"
#include "core_irq_number.h"
#include "hal_irq.h"
#include "hal_sys.h"
#include "sys_trace.h"

void hal_watchdog_irq(void)
{
    hwp_timer->timer_irq_clr.b.wdtimer_clr = 1;
    hwp_timer->timer_irq_mask.b.wdtimer_mask = 0;
    co_printf("watchdog will restart system!!!\n");

    // stop watchdog
    hwp_timer->syswdtimer_ctrl.v |= TIMER_SYSWDTIMER_CTRL_STOP;
    
    for(int i = 0; i < 2000; i++);
    hal_sys_restart(HAL_SYS_RESTART_FAST);
}

void hal_watchdog_enable_irq_mode(bool enable)
{
    hwp_timer->syswdtimer_ctrl.b.wdt_mode = 0;
    
    hwp_timer->timer_irq_mask.b.wdtimer_mask = 1;
    
    HAL_IRQ_HANDLER_SET(HW_Timer_IRQn, (uint32_t)hal_watchdog_irq);
    
    HAL_ENABLE_IRQ(HW_Timer_IRQn);
}
