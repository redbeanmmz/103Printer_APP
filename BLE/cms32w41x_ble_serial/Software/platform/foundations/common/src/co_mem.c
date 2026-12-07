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
 * @file    co_mem.c
 *
 * @brief    -
 *
 *****************************************************************************
*/

#include "co_types.h"
#include "co_msg.h"
#include "chip_defs.h"
#include "projdefs.h"
#include "portable.h"

#include "hal_irq.h"

#include "sys_trace.h"
#include "board_cfg.h"

void  co_mem_init(void)
{
    HeapRegion_t sys_heap[] = 
    {
        {(void*)SYS_MEM_HEAP_BASE,  SYS_MEM_HEAP_SIZE},
        {NULL, NULL},
    };
    
    vPortDefineHeapRegions(sys_heap);
}

void* co_malloc(uint32_t size)
{
    if(size > 0)
    {
        void* ptr;
        
        HAL_SYS_DISABLE_IRQ();
        ptr = pvPortMalloc(size);
        HAL_SYS_ENABLE_IRQ();

        SYS_ASSERT_ERR(ptr, 0);

        return ptr;
    }
    else
    {
        return NULL;
    }
}

void* co_calloc(uint32_t num, uint32_t size)
{
    size = num * size;

    if(size > 0)
    {
        void* ptr;

        HAL_SYS_DISABLE_IRQ();
        ptr = pvPortMalloc(size);
        HAL_SYS_ENABLE_IRQ();

        SYS_ASSERT_ERR(ptr, 0);

        memset(ptr, 0, size);

        return ptr;
    }
    else
    {
        return NULL;
    }
}


void  co_free(void* ptr)
{
    SYS_ASSERT_ERR(ptr, 0);
    
    HAL_SYS_DISABLE_IRQ();
    vPortFree(ptr);
    HAL_SYS_ENABLE_IRQ();
}

uint32_t co_mem_get_free_size(void)
{
    return xPortGetFreeHeapSize();
}

uint32_t co_mem_get_min_free_size(void)
{
    return xPortGetMinimumEverFreeHeapSize();
}

