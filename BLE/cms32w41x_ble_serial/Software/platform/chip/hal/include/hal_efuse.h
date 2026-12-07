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
 * @file    hal_efuse.h
 *
 * @brief    -
 *
 *****************************************************************************
*/

#ifndef __HAL_EFUSE_H__
#define __HAL_EFUSE_H__

//max number of bits can be written or read.
#define EFUSE_BIT_SIZE          64

//ms to wait writing or reading done
#define EFUSE_OP_TIMEOUT        50

/**************************************************************************************
* @brief  write efuse data.
*
* @param  bits_data0 and bits_data1, specify which bits to be write, make sure those 
*                                    bits as 1 and other bits as 0.
*
* @return 0: success; 
*         1: efuse busy;
*         2: open lock failed;
*         3: write timeout;
**************************************************************************************/
uint8_t hal_efuse_write(uint32_t bits_data0,  uint32_t bits_data1);


/**************************************************************************************
* @brief  write efuse using bits stream.
*
* @param  start_bit, 0~63.
*
* @param  bits_stream, bits to write.
*
* @param  length, number of bits to write.
*
* @return TRUE:success; FALSE:fail
**************************************************************************************/
//it would be implemented at upper layer.
//bool hal_efuse_write_bits(uint8_t start_bit, uint8_t* bits_stream, uint8_t length);


/**************************************************************************************
* @brief  read bits from efuse.
*
* @param  start_bit,  0~63
*
* @param  efuse_data[2], used to store bits read back, [0~(start_bit+length)) would be
*           returned.
*
* @param  length, number of bits to read
*
* @return 0: success;
*         1: invalid parameter(s);
*         2: efuse busy;
*         3: read timeout;
**************************************************************************************/
uint8_t hal_efuse_read(uint16_t start_bit, uint16_t length, uint32_t efuse_data[]);


#endif
