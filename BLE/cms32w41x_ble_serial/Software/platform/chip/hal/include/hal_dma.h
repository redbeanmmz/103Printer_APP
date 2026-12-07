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
 * @file    hal_dma.h
 *
 * @brief    -
 *
 *****************************************************************************
*/

#ifndef  __HAL_DMA_H__
#define  __HAL_DMA_H__


#define DMA_DST_ADDR_MGT_CONST_ADDR     (1<<20)

#define HAL_DMA_PREEMPT_THSLD           1024

#define HAL_DMA_INVALID_CHANNEL         0xFF

enum HAL_DMA_TRANSFER_BIT_WIDTH
{
    DMA_WIDTH_8_BITS    = 0,
    DMA_WIDTH_32_BITS   = 1 
};

enum HAL_DMA_REQUEST_SOURCE
{
    DMA_SRC_MDU_TX                  = 0, 
    DMA_SRC_MDU_RX,
    DMA_SRC_UART0_TX, 
    DMA_SRC_UART0_RX,
    DMA_SRC_IR_TX,
    DMA_SRC_IR_RX,
    DMA_SRC_SYS_ID_SPI_TX,
    DMA_SRC_SYS_ID_SPI_RX,
    DMA_SRC_UART1_TX, 
    DMA_SRC_UART1_RX,
    DMA_SRC_SYS_ID_I2C_TX,
    DMA_SRC_SYS_ID_I2C_RX,
    DMA_SRC_GPT_CH0_RX,
    DMA_SRC_GPT_CH1_RX,
    DMA_SRC_GPT_CH2_RX,
    DMA_SRC_GPT_CH3_RX,
    DMA_SRC_GPT_CH4_RX,
    DMA_SRC_GPT_CH5_RX
};


/**************************************************************************************
* @brief  This function is use to copy n bytes from src to dest. The caller should
*           make sure that src and dest has no overlapped area. And the src and dest 
*           should be 4 bytes aligned. 
*
* @param    dest, destination buffer
*
* @param    src, source buffer
*           
* @param    n, bytes to be copied, do not larger than 0x3FFFF
*
* @return   true: success; false: fail
**************************************************************************************/
bool hal_dma_mem_copy(uint32_t *dest, const uint32_t *src, uint32_t n);


/**************************************************************************************
* @brief  This function is use to fill n bytes with c starting at dest. 
*           The caller should make sure that dest should be 4 bytes aligned. 
*
* @param    dest, destination buffer
*
* @param    pattern, fill pattern.
*           
* @param    n, bytes to be filled, do not larger than 0x3FFFF
*
* @return   true: success; false: fail
**************************************************************************************/
bool hal_dma_mem_set(uint32_t *dest, uint32_t pattern, uint32_t n);


/**************************************************************************************
* @brief  This function is use to fill n bytes with c starting at dest. 
*           The caller should make sure that dest should be 4 bytes aligned. 
*
* @param    dest, destination buffer
*
* @param    c, fill pattern.
*           
* @param    n, bytes to be filled, do not larger than 0x3FFFF
*
* @return   fcs result.
**************************************************************************************/
uint32_t hal_dma_calc_fcs(uint32_t address, uint32_t size);


uint8_t hal_dma_get_channel(void);


void    hal_dma_start_transfer(uint8_t chn, uint8_t req_src, uint8_t bit_width, uint32_t size, uint8_t *addr);



#endif

