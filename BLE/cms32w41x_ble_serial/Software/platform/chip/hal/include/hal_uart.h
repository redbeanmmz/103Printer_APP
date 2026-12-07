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
 * @file    hal_uart.h
 *
 * @brief    -
 *
 *****************************************************************************
*/

#ifndef __HAL_UART_H__
#define __HAL_UART_H__

enum HAL_UART_ID
{
    HAL_UART_0                              = 0,
    HAL_UART_1                              = 1,
    HAL_UART_ID_MAX,
};


enum HAL_UART_DATA_BITS_TYPES
{
    /*Data is 7 bits*/
    HAL_UART_7_DATA_BITS                    = 0,

    /*Data is 8 bits*/
    HAL_UART_8_DATA_BITS                    = 1,
};

enum HAL_UART_STOP_BITS_TYPES
{
    /*There is 1 stop bit*/
    HAL_UART_1_STOP_BIT                     = 0,

    /*There are 2 stop bits*/
    HAL_UART_2_STOP_BITS                    = 1,
};

enum HAL_UART_PARITY_CHECK_TYPES
{
    /* No parity check */
    HAL_UART_NO_PARITY                      = 0,
    
    /* Parity check is odd */
    HAL_UART_ODD_PARITY                     = 1,
    
    /* Parity check is even */
    HAL_UART_EVEN_PARITY                    = 2,

    /*Parity check is always 0 (space)*/
    HAL_UART_SPACE_PARITY                   = 3,

    /* Parity check is always 1 (mark)*/
    HAL_UART_MARK_PARITY                    = 4,
};


enum HAL_UART_BAUD_RATE
{
    HAL_UART_BAUD_RATE_9600                 = 0x00,
    HAL_UART_BAUD_RATE_19200                = 0x01,
    HAL_UART_BAUD_RATE_38400                = 0x02,
    HAL_UART_BAUD_RATE_57600                = 0x03,
    HAL_UART_BAUD_RATE_115200               = 0x04,
    HAL_UART_BAUD_RATE_460800               = 0x05,
    HAL_UART_BAUD_RATE_921600               = 0x06,
    HAL_UART_BAUD_RATE_1843200              = 0x07,
    HAL_UART_BAUD_RATE_2000000              = 0x08,
    HAL_UART_BAUD_RATE_3000000              = 0x09,
    HAL_UART_BAUD_RATE_4000000              = 0x0A,
    HAL_UART_BAUD_RATE_USER_DEFINE          = 0x0B,
    HAL_UART_BAUD_RATE_RESERVED,
};


enum HAL_UART_RX_TRIGGER_CFG
{
    /*One data received in the Rx FIFO*/
    HAL_UART_RX_TRIG_1                      = 0x00000000,
    
    /*1/4 of the Rx FIFO is full*/
    HAL_UART_RX_TRIG_QUARTER                = 0x00000007,
    
    /*1/2 of the Rx FIFO is full*/
    HAL_UART_RX_TRIG_HALF                   = 0x0000000F,

    /*3/4 of the Rx FIFO is full*/
    HAL_UART_RX_TRIG_3QUARTER               = 0x00000017,

    /*Rx FIFO is almost full*/
    HAL_UART_RX_TRIG_NEARFULL               = 0x0000001E
};



enum HAL_UART_TX_TRIGGER_CFG
{
    /*Tx FIFO empty*/
    HAL_UART_TX_TRIG_EMPTY                  = 0x00000000,
    
    /*Less than 1/4 of the Tx FIFO left to send*/
    HAL_UART_TX_TRIG_QUARTER                = 0x00000003,
    
    /*Less than 1/2 of the Tx FIFO left to send*/
    HAL_UART_TX_TRIG_HALF                   = 0x00000007,
    
    /*Less than 3/4 of the Tx FIFO left to send*/
    HAL_UART_TX_TRIG_3QUARTER               = 0x0000000B
};


typedef struct
{
    /*see enum HAL_UART_DATA_BITS_TYPES*/
    uint8_t         data_bits;
    
    /*see enum HAL_UART_STOP_BITS_TYPES*/
    uint8_t         stop_bits;

    /*see enum HAL_UART_PARITY_CHECK_TYPES*/
    uint8_t         parity;

    /*enum enum HAL_UART_BAUD_RATE*/
    uint8_t         baudrate;
} hal_uart_cfg_t;


/**
 **************************************************************************************
 * @brief  	hal_uart_open is used to enables the Uart.
 *
 * @param   id, Identifier of the UART for which the function is called.
 *
 * @param   uart_cfg_p, a poniter to Uart configuration structure
 *
 * @return 	see @enum COMMON_ERR_CODES
 **************************************************************************************
 */
uint8_t hal_uart_open(uint8_t id, const hal_uart_cfg_t* uart_cfg_p);

/**
 **************************************************************************************
 * @brief  	hal_uart_close is used to disable the Uart
 *
 * @param  	id, Identifier of the UART for which the function is called.
 *
 * @return 	none
 **************************************************************************************
 */ 
void hal_uart_close(uint8_t id);

/**
 **************************************************************************************
 * @brief   hal_uart_set_baudrate is used to set/change Baudrate 
 *
 * @param   id, Identifier of the UART for which the function is called.
 *
 * @param   baudrate, see enum HAL_UART_BAUD_RATE.
 *
 * @return see @enum COMMON_ERR_CODES
 **************************************************************************************
 */
uint8_t hal_uart_set_baudrate(uint8_t id, uint8_t baudrate);

/**
 **************************************************************************************
 * @brief  hal_uart_set_baudrate_ex is used to set Baudrate; For those uncommon Baudrates,
 *            user should use a tool named baud_calc.exe which included in SDK to work out 
 *            following three parameters. If user want to use this API, the parameter baudrate
 *            in hal_uart_cfg_t should be set to HAL_UART_BAUD_RATE_CONFIG_LATER.
 * @param  denom and num were worked out by XTAL_TYPE, Baudrate and Divisor_mode.
 *
 * @return none.
 *************************************************************************************
 */
uint8_t hal_uart_set_baudrate_ex(uint8_t id, uint16_t denom, uint16_t num, uint8_t divisor_mode);

/**
 **************************************************************************************
 * @brief 	hal_uart_send is used to send data.
 *
 * @param  	id,  Identifier of the UART for which the function is called.
 *
 * @param 	data, a pointer to the data to be sent.
 *
 * @param 	length, the length of the data to be sent.
 *
 * @return	bytes has been sent.
 *************************************************************************************
 */
uint32_t hal_uart_send(uint8_t id, const uint8_t* data, uint32_t length);

/**
 **************************************************************************************
 * @brief  hal_uart_recv is used to receive data from uart port.
 *
 * @param  id, Identifier of the UART for which the function is called.
 *
 * @param  buf, the buffer is used to receive data.
 * 
 * @param  buf_len, the buffer size.
 *
 * @param  end_char, a non-zero byte is used to specify a ending condition, receive 
 *                       would be ended when received this byte.
 *                    
 * @param  rx_done_cb, the callback function which would be called when the receive buffer
                        is full or meet the end_char.
 * @return see @enum COMMON_ERR_CODES
 *************************************************************************************
 */
uint8_t hal_uart_recv(uint8_t id, uint8_t *buf, uint16_t buf_len, uint8_t end_char, void(*rx_done_cb)(uint16_t length));

/**
 **************************************************************************************
 * @brief   hal_uart_flush_fifo is used to flush tx/rx fifo.
 *
 * @param  	id Identifier of the UART for which the function is called.
 *
 * @return 	none
 **************************************************************************************
 */ 
void hal_uart_flush_fifo(uint8_t id);

/**
 **************************************************************************************
 * @brief 	hal_uart_set_rts
 *
 * @param 	id Identifier of the UART for which the function is called.
 * 
 * @param 	ready, used to specify uart is ready or not to receive data.
 *
 * @return	none
 **************************************************************************************
 */
void hal_uart_set_rts(uint8_t id, bool ready);

/**
 **************************************************************************************
 * @brief  	hal_uart_putc
 *
 * @param  	id Identifier of the UART for which the function is called..
 *
 * @param   ch, the char to be sent out.
 *
 * @return 	none
 **************************************************************************************
 */ 
char hal_uart_putc(uint8_t id, char ch);

/**
 **************************************************************************************
 * @brief  	hal_uart_puts
 *
 * @param  	id Identifier of the UART for which the function is called..
 *
 * @param   s, the string to be sent out.
 *
 * @return 	none
 **************************************************************************************
 */ 
void hal_uart_puts(uint8_t id, const char* s);

/**
 **************************************************************************************
 * @brief  hal_uart_dma_recv is used to receive data from uart port by DMA, only HAL_UART_0
 *                   has DMA function.
 *
 * @param  id, ONLY HAL_UART_0 is valid.
 *
 * @param  buf, the buffer is used to receive data.
 * 
 * @param  buf_len, the buffer size.
 *                    
 * @param  rx_done_cb, the callback function which would be called when the receive buffer
                        is full or receive timeout.
 * @return see @enum COMMON_ERR_CODES
 *************************************************************************************
 */
uint8_t hal_uart_dma_recv(uint8_t id, uint8_t *buf, uint16_t buf_len, void(*rx_done_cb)(uint16_t length));

/**
 **************************************************************************************
 * @brief  hal_uart_dma_send is used to send data by DMA, only HAL_UART_0
 *                   has DMA function.
 *
 * @param  id, ONLY HAL_UART_0 is valid.
 *
 * @param  buf, a pointer to the data to be sent.
 * 
 * @param  buf_len, the length of the data to be sent.
 *                    
 * @param  tx_done_cb, the callback function which would be called when the 
 *              data has been sent out.
 *
 * @return see @enum COMMON_ERR_CODES
 *************************************************************************************
 */
uint8_t hal_uart_dma_send(uint8_t id, uint8_t *buf, uint16_t buf_len, void(*tx_done_cb)(uint16_t status));

/**
 **************************************************************************************
 * @brief  hal_uart_is_sending is used to retrieve uart module's TX state, busy or not.
 *
 * @param  id, Identifier of the UART for which the function is called..
 *
 * @return true,   uart module is busy
 *         false,  uart module is idle
 *************************************************************************************
 */
bool hal_uart_is_sending(uint8_t id);

bool hal_uart_is_recv(uint8_t id);

/**
 **************************************************************************************
 * @brief  hal_uart_is_open is used to retrieve uart module's state, initilized or not.
 *
 * @param  id, Identifier of the UART for which the function is called..
 *
 * @return true,   uart module is initilized
 *         false,  uart module is chaos.
 *************************************************************************************
 */
bool hal_uart_is_open(uint8_t id);


void hal_uart_fast_reopen(uint8_t id);

uint8_t hal_uart_write(uint8_t id,uint8_t *data, uint32_t size, void (*tx_done_cb) (uint16_t length));
#endif

