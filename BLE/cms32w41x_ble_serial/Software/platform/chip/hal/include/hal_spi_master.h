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
 * @file    hal_spi_master.h
 *
 * @brief    -
 *
 *****************************************************************************
*/

#ifndef __HAL_SPI_MASTER_H__
#define __HAL_SPI_MASTER_H__

// =============================================================================
// HAL_SPI_ID_T
// -----------------------------------------------------------------------------
/// Defines which SPI is used by a function of the SPI. Depending on the
/// hardware you are running on, some of those SPIs might not exist
// =============================================================================

enum CPOL_CPHA_MODE
{
	CPOL_CPHA_0_0 = 0,
    CPOL_CPHA_0_1 = 1,
	CPOL_CPHA_1_0 = 2, 
	CPOL_CPHA_1_1 = 3,
};

enum SPI_TRX_MODE
{
	TRX_DUPLEX = 0,
	TX_ONLY = 1,
	RX_ONLY = 2
};
enum SPI_DCX_MODE
{
    DCX_CMD = 0,
    DCX_DATA = 1,
};
enum SPI_LINE_TYPE
{
    LINE_4 = 0,
    LINE_3 = 1,
};

enum SPI_RATE
{
	SPI_RATE_16M = 0,
	SPI_RATE_8M = 1,
	SPI_RATE_4M = 3,
	SPI_RATE_2M = 7,
	SPI_RATE_1M = 15,
	SPI_RATE_500K = 31,
	SPI_RATE_100K = 159,
	SPI_RATE_31P25K = 639
};

enum SPI_ISR_MASK
{
	SPI_RX_TO        = ( 1 << 0 ),
	SPI_TFIFO_UNTH   = ( 1 << 1 ),
	SPI_TFIFO_EMPT   = ( 1 << 2 ),
	SPI_RFIFO_OVTH   = ( 1 << 3 ),
	SPI_RFIFO_OVFL   = ( 1 << 4 ),
	SPI_RFIFO_EMPT_N = ( 1 << 5 ),
	SPI_RFIFO_UDFL   = ( 1 << 6 ),
	SPI_TFIFO_UDFL   = ( 1 << 7 ),
	SPI_TFIFO_OVFL   = ( 1 << 8 ),
    SPI_RFIFO_FULL   = ( 1 << 9 ),
    SPI_TFIFO_FULL   = ( 1 << 10 ),
	SPI_ISR_NONE     =  0xFF
};

typedef struct
{
    uint8_t     spi_trx_mode; 
	
    uint8_t     spi_mode; 

    uint8_t     spi_lines;
    uint8_t     spi_input_sel;
   
    uint8_t     spi_frame_sizes;

    uint16_t    spi_rate; 
	
    uint16_t    spi_clk_freq; 

	uint8_t 	spi_cs_pulse;
    uint8_t     spi_clock_delay;
    uint8_t     spi_cs_delay;
    uint8_t     spi_before_tx_bit_num;
    uint8_t     spi_ch;
} hal_spi_master_cfg_t;


void hal_spi_isr(void);
/**
 **************************************************************************************
 * @brief  initialize peripheral_spi configure
 * @param  hal_spi_master_cfg_t
 * @return NONE
 **************************************************************************************
 */
void hal_spi_master_cfg(hal_spi_master_cfg_t *cfg);
/**
 **************************************************************************************
 * @brief  spi transfer data
 * @param  datatype
 * @param  p_tx_buf
 * @param  length
 * @param  spi_ch channel
 * @param  timeout
 * @return uint8_t
 **************************************************************************************
 */
uint8_t hal_spi_master_tx( uint8_t datatype,uint8_t* p_tx_buf, uint16_t length,uint8_t spi_ch,uint16_t timeout);
/**
 **************************************************************************************
 * @brief  spi receive 16bit value
 * @param  datatype
 * @param  spi_ch channel
 * @param  timeout
 * @return value
 **************************************************************************************
 */
uint16_t hal_spi_master_rx_16bit(  uint8_t datatype,uint8_t spi_ch,uint16_t timeout);

/**
 **************************************************************************************
 * @brief  initialize peripheral_spi configure
 * @param  transfer_mode communication mode, please see enum SPI_TRX_MODE
 * @param  spi_mode SPI mode, please see enum CPOL_CPHA_MODE
 * @param  clk_freq communication speed
 * @return NONE
 **************************************************************************************
 */
void hal_spi_master_init( uint8_t transfer_mode, uint8_t spi_mode, uint16_t clk_freq);
/**
 **************************************************************************************
 * @brief  spi0 master read and write function
 * @param  *p_tx_buf  the buffer used to send write data
 * @param  *p_rx_buf  the buffer used to save read data
 * @param  length  read-write length
 * @return  HAL_ERR_T
 **************************************************************************************
 */
uint8_t hal_spi_master_trx( uint8_t* p_tx_buf, uint8_t* p_rx_buf, uint16_t length,uint16_t timeout);
/**
 **************************************************************************************
 * @brief  check whether the rfifo is empty
 * @param  none
 * @return TRUE:empty; FALSE:not empty
 **************************************************************************************
 */
bool hal_spi_rfifo_is_empty( void );
/**
 **************************************************************************************
 * @brief  check whether the tfifo is full
 * @param  none
 * @return TRUE:full; FALSE:not full
 **************************************************************************************
 */
bool hal_spi_tfifo_is_full( void );
/**
 **************************************************************************************
 * @brief  set spi rx threshold.
 * @param  rx_threshhold: threshold value
 *               
 * @retval None
 **************************************************************************************
 */
void hal_spi_master_rx_threshold_IT(uint8_t rx_threshold);
/**
  **************************************************************************************

  * @brief  set spi tx threshold.
	* @param  tx_threshhold: threshold value
  *               
  * @retval None
  **************************************************************************************
  */
void hal_spi_master_tx_threshold_IT(uint8_t tx_threshold);
/**
  **************************************************************************************
  * @brief  set spi tx threshold.
	* @param  tx_threshhold: threshold value
  *               
  * @retval None
  **************************************************************************************
  */
void hal_spi_master_tx_dma_IT(void);
/**
  **************************************************************************************
  * @brief  set spi tx threshold.
	* @param  tx_threshhold: threshold value
  *               
  * @retval None
  **************************************************************************************
  */
void hal_spi_master_rx_dma_IT(void);
#endif //_HAL_SPI_H_






