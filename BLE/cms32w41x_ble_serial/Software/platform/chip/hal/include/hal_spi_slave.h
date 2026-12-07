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
 * @file    hal_spi_slave.h
 *
 * @brief    -
 *
 *****************************************************************************
*/

#ifndef __HAL_SPI_SLAVE_H__
#define __HAL_SPI_SLAVE_H__

/**
* @brief  SPI0 Slave Mode Initialize Function
* @param  transfer_mode SPI Transceiver Mode, see enum SPI_TRX_MODE
* @param  spi_mode SPI Mode, see enum CPOL_CPHA_MODE
* @return none
*/   
void spi_slave_init( void/**/ );
/**
* @brief  SPI0 slave set user-defined interrupt mask
* @param  SPI0 slave interrupt mask, see enum SPI_ISR_MASK
* @return none
*/ 
void spi_slave_set_mask( void/**/);
    
/**
* @brief  SPI Slave mode switch
* @param  transfer_mode SPI Transceiver Mode, see enum SPI_TRX_MODE
* @return none
*/   
void spi0_slave_mode_set( void/**/ );

/**
 * @brief  SPI slave dma configuration init
 * @param  none
 * @return none
 */
void spi_slave_dma_init( void );

#endif

/**
 * @}
 * @}
 */
