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
 * @file    co_osapi.h
 *
 * @brief    -
 *
 *****************************************************************************
*/

#ifndef __CO_OSAPI_H__
#define __CO_OSAPI_H__

typedef void* os_handle;
typedef void(*os_task_entry_t)(void* args);

#define RTOS_KERNEL_DFT_CHOICE      RTOS_KERNEL_FREERTOS

#define OS_WAIT_ENDLESS             0xFFFFFFFF

enum RTOS_KERNEL_TYPES
{
    RTOS_KERNEL_FREERTOS        = 0,
    RTOS_KERNEL_XXX
};

os_handle co_task_create(os_task_entry_t entry, void* args, const char* const task_name, uint16_t stack_size, uint8_t priority);

void* co_task_delete(os_handle handle);

os_handle co_task_get_current(void);

os_handle co_mutex_create(void);

void  co_mutex_lock(os_handle mutex);

void  co_mutex_unlock(os_handle mutex);

void  co_mutex_delete(os_handle mutex);

os_handle co_semaphore_create(uint16_t max_count, uint16_t init_count);

void  co_semaphore_wait(os_handle sema, uint32_t timeout);

void  co_semaphore_give(os_handle sema);

void  co_semaphore_delete(os_handle sema);


os_handle co_group_bits_create(void);

uint32_t  co_group_bits_wait(os_handle grp_handle, uint32_t bits_to_wait);

#endif

