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
 * @file    drv_flash_api.h
 *
 * @brief    -
 *
 *****************************************************************************
*/

#ifndef __DRV_FLASH_API_H__
#define __DRV_FLASH_API_H__

#define FLASH_SECTOR_SIZE       4096

enum DRV_FLASH_ERASE_UNIT_TYPE
{
    FLASH_ERASE_SECTOR          = 0,
    FLASH_ERASE_BLOCK32         = 1,
    FLASH_ERASE_BLOCK64         = 2,
    FLASH_ERASE_PAGE            = 3,
    FLASH_ERASE_ALL_CHIP        = 4,

    FLASH_ERASE_UNIT_RESERVED
};

/**
 **************************************************************************************
 * @brief  This function is used to erase flash, it can erase a sector, a 32K block, a 64K 
 *              block or all chip at a time.
 *
 * @param  unit_type, see @enum DRV_FLASH_ERASE_UNIT_TYPE.
 * 
 * @param  start_addr, start address of the block to be erased, and it should be aligned
 *              to the block size depends on parameter unit_type, except FLASH_ERASE_ALL_CHIP
 *              used.
 *
 * @return see enum COMMON_ERR_CODES.
 *************************************************************************************
 */
uint8_t drv_flash_unit_erase(uint8_t unit_type, uint32_t start_addr);

/**
 **************************************************************************************
 * @brief  This function is used to write data into flash.
 *
 * @param  start_addr, the start address that data to be written, and it can be any 
 *                  address in the flash space.
 *
 * @param  data, a poniter to the data to be written.
 * 
 * @param  length, the legth of the data to be written.
 *
 * @return see enum COMMON_ERR_CODES.
 *************************************************************************************
 */
uint8_t drv_flash_write(uint32_t start_addr, const uint8_t* data, uint32_t length);

/**
 **************************************************************************************
 * @brief  This function is used to read data from flash.
 *
 * @param  start_addr, the start address that data to be read, and it can be any 
 *                  address in the flash space.
 *
 * @param  buf, receive data buffer.
 * 
 * @param  length, the legth of the data to be read.
 *
 * @return see enum COMMON_ERR_CODES.
 *************************************************************************************
 */
uint8_t drv_flash_read(uint32_t start_addr, uint8_t* buf, uint32_t length);


uint8_t drv_flash_open(bool quard_mode, uint32_t flash_size);

/**
 **************************************************************************************
 * @brief  This function is used to read flash unique ID.
 *
 * @param  id, buf to store flash ID.
 * 
 * @param  length, the legth of the data to be read, typical value is 16.
 *
 * @return see enum COMMON_ERR_CODES.
 *************************************************************************************
 */
uint8_t drv_flash_read_unique_id(uint8_t* id, uint8_t length);


/**
 **************************************************************************************
 * @brief  This function is used to enable software protected against 
 *                       Program and Erase commands for all area.
 *
 * @param  enable    1, enable sw protected.
 *                   0, disable sw protected.
 *
 * @return see enum COMMON_ERR_CODES.
 *************************************************************************************
 */
uint8_t drv_flash_enable_write_protect(bool enable);

/**
 **************************************************************************************
 * @brief  This function is used to query whether sw protect is enabled.
 *
 * @return status of sw protected.
 *         true     sw protected.
 *         false    not in sw protected.
 *************************************************************************************
 */
bool drv_flash_is_protect_enabled(void);

#endif

