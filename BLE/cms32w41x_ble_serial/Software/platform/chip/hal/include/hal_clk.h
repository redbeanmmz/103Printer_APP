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
 * @file    hal_clk.h
 *
 * @brief    -
 *
 *****************************************************************************
*/

#ifndef __HAL_CLK_H__
#define __HAL_CLK_H__

/**
**************************************************************************************
* @brief  set spiflash controller module clock and enable it
* @param  src_clk: xtal
					clock : 
					en		: 1-enable; 0-disable
* @return none
**************************************************************************************
*/

void hal_clk_spiflash_cfg(uint8_t src_clk,uint32_t clock,bool en);
/**
*******************************************************************************
*******
* @brief  set spi master module clock and enable it
* @param  src_clk: xtal
					clock : 
					en		: 1-enable; 0-disable
* @return none
*******************************************************************************
*******
*/

void hal_clk_syswdt_cfg(uint8_t src_clk,uint32_t clock,bool en);
/**
**************************************************************************************
* @brief  set I2C module clock and enable it
* @param  src_clk: xtal
					clock : 
					en		: 1-enable; 0-disable
* @return none
**************************************************************************************
*/

void hal_clk_i2c_dw_cfg(uint8_t src_clk,uint32_t clock,bool en);
/**
**************************************************************************************
* @brief  set ir module clock and enable it
* @param  src_clk: xtal
					clock : 
					en		: 1-enable; 0-disable
* @return none
**************************************************************************************
*/

void hal_clk_ir_cfg(uint8_t src_clk,uint32_t clock,bool en);
/**
**************************************************************************************
* @brief  set uart module clock and enable it
* @param  src_clk: xtal
					clock : 
					en		: 1-enable; 0-disable
* @return none
**************************************************************************************
*/

void hal_clk_uart_cfg(uint8_t src_clk,uint32_t clock,bool en);
/**
**************************************************************************************
* @brief  set uart module clock and enable it use for ir,efuse lpo54M hf1
* @param  src_clk: xtal
					clock : 
					en		: 1-enable; 0-disable
* @return none
**************************************************************************************
*/

void hal_clk_clk4m_cfg(uint8_t src_clk,uint32_t clock,bool en);
/**
**************************************************************************************
* @brief  set uart module clock and enable it use for ir,efuse lpo54M hf1
* @param  src_clk: xtal
					clock : 
					en		: 1-enable; 0-disable
* @return none
**************************************************************************************
*/

void hal_clk_clkh0_cfg(uint8_t src_clk,uint32_t clock,bool en);
/**
**************************************************************************************
* @brief  set uart module clock and enable it use for ir,efuse lpo54M hf1
* @param  src_clk: xtal
					clock : 
					en		: 1-enable; 0-disable
* @return none
**************************************************************************************
*/

void hal_clk_clkh1_cfg(uint8_t src_clk,uint32_t clock,bool en);
/**
**************************************************************************************
* @brief  set pwm module clock and enable it
* @param  src_clk: xtal
					clock : 
					en		: 1-enable; 0-disable
* @return none
**************************************************************************************
*/

void hal_clk_pwm_root_cfg(uint8_t src_clk,uint32_t clock,bool en);
/**
**************************************************************************************
* @brief  set keypad module clock and enable it
* @param  src_clk: xtal
					clock : 
					en		: 1-enable; 0-disable
* @return none
**************************************************************************************
*/

void hal_clk_keypad_cfg(uint8_t src_clk,uint32_t clock,bool en);
/**
**************************************************************************************
* @brief  set qdec module clock and enable it
* @param  src_clk: xtal
					clock : 
					en		: 1-enable; 0-disable
* @return none
**************************************************************************************
*/

void hal_clk_qdec_cfg(uint8_t src_clk,uint32_t clock,bool en);
/**
**************************************************************************************
* @brief  set gp adc module clock and enable it
* @param  src_clk: xtal
					clock : 
					en		: 1-enable; 0-disable
* @return none
**************************************************************************************
*/

void hal_clk_gpadc_root_cfg(uint8_t src_clk,uint32_t clock,bool en);
/**
**************************************************************************************
* @brief  set spi master module clock and enable it
* @param  src_clk: xtal
					clock : 
					en		: 1-enable; 0-disable
* @return none
**************************************************************************************
*/
void hal_clk_spi_master_cfg(uint8_t src_clk,uint32_t clock,bool en);


void hal_clk_e32k(void);

void hal_clk_e32k_off(void);

void hal_clk_set_32m(void);

void hal_clk_set_64m(void);


#endif

