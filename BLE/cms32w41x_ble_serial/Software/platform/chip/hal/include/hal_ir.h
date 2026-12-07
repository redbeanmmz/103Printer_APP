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
 * @file    hal_ir.h
 *
 * @brief    -
 *
 *****************************************************************************
*/

#ifndef __HAL_IR_H__
#define __HAL_IR_H__

#define IR_RX_MODE	0
#define IR_TX_MODE	1

#define  IR_MODE_NEC   1 
#define  IR_MODE_9012  2

typedef struct
{
	uint8_t sw_hw_mode;
	uint8_t ir_mode;
	uint8_t clk_sel;
	uint8_t rx_tx_mode;
	uint16_t carry_high;
	uint16_t carry_low;
} hal_ir_cfg_t; 

/**
**************************************************************************************
* @brief  IR Initial module
* @param  GPIO_PIN : input parameters, GPIO_0 ~ GPIO_21
          IR_MODE  : input parameters, IR_MODE_NEC, IR_MODE_9012
          IR_TX_RX : input parameters, IR_RX_MODE, IR_TX_MODE
* @return none
**************************************************************************************
*/
void ir_initial(uint32_t GPIO_PIN, uint32_t IR_MODE, uint32_t IR_TX_RX);

/**
**************************************************************************************
* @brief  IR Send data module
* @param  Usercode : input parameters, need to Send Usercode
          Datacode : input parameters, need to Send Datacode
          Timeout  : input parameters, Wait TX_OK flag time, max Default 0x600000
* @return bool     : Correct = true; Error = false
**************************************************************************************
*/
bool ir_send_data(uint32_t Usercode, uint32_t Datacode, uint32_t Timeout);

/**
**************************************************************************************
* @brief  IR Get data module
* @param  Usercode : output parameters, Save Usercode
          Datacode : output parameters, Save Datacode
          Timeout  : input parameters, Wait RX_OK flag time, max Default 0x600000
* @return bool     : Correct = true; Error = false
**************************************************************************************
*/
bool ir_get_data(uint32_t *Usercode, uint32_t *Datacode, uint32_t Timeout);

/**
**************************************************************************************
* @brief  Enable ir module
* @return none
**************************************************************************************
*/
void ir_enable( void );

/**
**************************************************************************************
* @brief  Disable ir module
* @return none
**************************************************************************************
*/
void ir_disable( void );

/**
**************************************************************************************
* @brief  Clear interrupt flag when enter INT routine
* @return none
**************************************************************************************
*/
void ir_clear_interrupt_flag(void);

/**
**************************************************************************************
* @brief  Set interrupt INT routine
* @param  ir_read_cb : input parameters, void ir_read_cb(void) interrupt routine
* @return none
**************************************************************************************
*/
void ir_set_interrupt(void(*ir_read_cb)(void));


/**
**************************************************************************************
* @brief  Initial ir module
* @param  cfg:parameters
* @return none
**************************************************************************************
*/
void hal_ir_init(hal_ir_cfg_t *cfg);
/**
**************************************************************************************
* @brief  ir enable
* @param  en:1 enable,0 disable
* @return none
**************************************************************************************
*/
void hal_ir_enable(bool en);
/**
**************************************************************************************
* @brief  send one byte data used software mode
* @param  ch: data
* @return ch
**************************************************************************************
*/
uint8_t hal_ir_swsend_one_byte(uint8_t ch);
/**
**************************************************************************************
* @brief  send user code and data code used hardware mode
* @param  user_code: user data
					data_code: data 	
* @return lenght of send data
**************************************************************************************
*/
uint8_t hal_ir_hwsend_one_byte(uint8_t user_code,uint8_t data_code);
/**
**************************************************************************************
* @brief  read user and data code used hardware mode
* @param  user_code: address
					data_code:address
* @return length of read data
**************************************************************************************
*/
uint8_t hal_ir_hwread_one_byte(uint8_t *user_code,uint8_t *data_code);
/**
**************************************************************************************
* @brief  get status of ir module
* @param  
* @return status
**************************************************************************************
*/
uint32_t hal_ir_get_fsm(void);
/**
**************************************************************************************
* @brief  send ir data used dma mode
* @param  data: address of data
					len:length of data
* @return length
**************************************************************************************
*/
uint32_t hal_ir_send_data_with_dma(uint8_t *data,uint32_t len);
#endif

