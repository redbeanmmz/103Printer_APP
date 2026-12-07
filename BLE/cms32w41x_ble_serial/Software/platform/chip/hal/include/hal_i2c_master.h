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
 * @file    hal_i2c_master.h
 *
 * @brief    -
 *
 *****************************************************************************
*/

#ifndef __HAL_I2CM_H__
#define __HAL_I2CM_H__


/// @defgroup i2c HAL I2C Driver
/// I2C is a serial bus protocol. The API provides blocking functions to send
/// an write one byte at a time, or read and write bytes to or from 
/// a register in a slave device's memory map. (The slave being connected
/// on the I2C bus.
///
/// @par
/// The I2C master has a FIFO of one byte. The API allows to write or
/// read several bytes using #hal_I2cSendData or #hal_I2cGetData.
///
/// @{


// ============================================================================
// TYPES
// ============================================================================

#define I2C_STOP    (uint32_t)(1<<9)
#define I2C_RESART  (uint32_t)(1<<10)
#define I2C_READ    (uint32_t)(1<<8)


enum IC_TX_ABRT_SOURCE
{
	TX_NO_ERROR        = ( 0 ),
	ABRT_7B_ADDR_NOACK = (1<<0),
	ABRT_TXDATA_NOACK  = (1<<3),
	TX_TIME_OUT        =  0xFF,
};

// ============================================================================
// HAL_I2C_BPS_T
// ----------------------------------------------------------------------------
/// That type describes the supported frequencies for the I2C bus.
/// They are sustained as long as the driver is opened.
// ============================================================================
enum HAL_I2C_BPS
{
    HAL_I2C_BPS_100K,
    HAL_I2C_BPS_400K

};
/**
**************************************************************************************
* @brief  initial I2C module
* @param  speed: speed
					slave_addr	
* @return none
**************************************************************************************
*/
uint8_t hal_i2c_master_init(uint8_t speed, uint32_t slave_addr);

/**
**************************************************************************************
* @brief  I2C restart transfer
* @param  data: transfer data	
* @return none
**************************************************************************************
*/
void hal_i2c_master_restart(uint8_t data);

/**
**************************************************************************************
* @brief  I2C enable
* @param  	
* @return none
**************************************************************************************
*/
void hal_i2c_enable(void);

/**
**************************************************************************************
* @brief  I2C disable
* @param  	
* @return none
**************************************************************************************
*/
void hal_i2c_disable(void);

/**
**************************************************************************************
* @brief  read data when system state master role
* @param  mem_addr: save address of memory
					len: length of data
					timeout: max time for reading no data
* @return none
**************************************************************************************
*/

uint8_t hal_i2c_master_read(uint32_t mem_addr, uint8_t len,uint16_t timeout);
/**
**************************************************************************************
* @brief  I2C write data when system is master role 
* @param  mem_addr: address for data
					len: length of data
					timeout:max time for reading no data
* @return none
**************************************************************************************
*/
uint8_t hal_i2c_master_write(uint32_t mem_addr, uint8_t len ,uint16_t timeout);

/**
**************************************************************************************
* @brief  detect status of I2C 
* @param  	
* @return true:active,fasle:inactive
**************************************************************************************
*/
bool i2c_activity(void);

#endif

