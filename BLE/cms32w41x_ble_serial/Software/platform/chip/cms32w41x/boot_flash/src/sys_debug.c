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
#include "chip_defs.h"
#include "sys_trace.h"
#include "hal_irq.h"

#include "board.h"

void fault_irq_handler(void* sp)
{
    #ifdef SYS_DEBUG
    uint32_t *sp_ptr = (uint32_t*)sp;
    #endif
    
    HAL_SYS_DISABLE_IRQ();

    co_printf("\n\rhardfault occured:\n\r");
    co_printf("r4  %08x\n\r", *sp_ptr++);
    co_printf("r5  %08x\n\r", *sp_ptr++);
    co_printf("r6  %08x\n\r", *sp_ptr++);
    co_printf("r7  %08x\n\r", *sp_ptr++);
    co_printf("r0  %08x\n\r", *sp_ptr++);
    co_printf("r1  %08x\n\r", *sp_ptr++);
    co_printf("r2  %08x\n\r", *sp_ptr++);
    co_printf("r3  %08x\n\r", *sp_ptr++);
    co_printf("r12 %08x\n\r", *sp_ptr++);
    co_printf("lr  %08x\n\r", *sp_ptr++);
    co_printf("epc %08x\n\r", *sp_ptr++);
    
    board_sys_fault_record(sp);
    
    while(1);
}

