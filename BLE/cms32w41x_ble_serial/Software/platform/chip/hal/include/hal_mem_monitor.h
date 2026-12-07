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
 * @file    hal_mem_monitor.h
 *
 * @brief    -
 *
 *****************************************************************************
*/

#ifndef __HAL_MEM_SPY_H__
#define __HAL_MEM_SPY_H__

enum HAL_MEM_MONITOR_MODE
{
    HAL_MEM_MONITOR_READ    = 0,
    HAL_MEM_MONITOR_WRITE   = 1,
    HAL_MEM_MONITOR_RW      = 2
};

/**************************************************************************************
* This memory monitor module was designed to monitor a block of memory whether would be 
*
*  accessed(READ or WRITE) by DMA or CPU. It can monitor maximum HAL_MEM_SPY_SUPPORT_NUM
*
*  blocks at the same time.
*  
*  An interrput would be generated when a memory block monitor captured the target access
*
*    opertion, and the user IRQ handler, if configured, would be called. And the memory
*
*    block monitor would be disabled at the last of the IRQ process. 
**************************************************************************************/


/**************************************************************************************
* @brief  This function is used to initalize the memory spy module, and it would disable
* 
*           all of the memory block moniters, and clear user IRQ handler 
*
* @param  none.

* @return none.
**************************************************************************************/
void hal_mem_monitor_init(void);


/**************************************************************************************
* @brief  This function is used to setup a memory block monitor.
*
* @param  mode, it should be HAL_MEM_SPY_READ, HAL_MEM_SPY_WRITE or HAL_MEM_SPY_RW, 
*                   other values would be treated invalid.
*
*         start_addr, the start address of the target memory block.
*
*         end_addr, the end address of the target memory block.
*
*         irq_handler, user IRQ handler.
*
* @return 0: fail;  1~HAL_MEM_SPY_SUPPORT_NUM, handle of memory monitor.
**************************************************************************************/
uint8_t hal_mem_monitor_enable(uint8_t mode, uint32_t start_addr, uint32_t end_addr, void(*irq_handler)(uint32_t hit_addr));


/**************************************************************************************
* @brief  This function is used to disable a memory block monitor.
*
* @param  handle, the handle of a memory block monitor. 
*
* @return true: sucess, false: fail
**************************************************************************************/
bool hal_mem_monitor_disable(uint8_t handle);

#endif

