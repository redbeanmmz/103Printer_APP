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
 * @file    hal_spi_flash.h
 *
 * @brief    -
 *
 *****************************************************************************
*/

#ifndef __HAL_SPI_FLASH_H__
#define __HAL_SPI_FLASH_H__

#define HAL_SPI_FLASH_ADDR_MASK         0xFFFFFF

enum SPI_FLASH_CMD_ENUMERATION
{
    FLASH_CMD_WRITE_STATUS_REG          = 0x01,
    FLASH_CMD_PAGE_PROGRAM              = 0x02,
    FLASH_CMD_READ_STATUS_REG1          = 0x05,
    FLASH_CMD_WRITE_ENABLE              = 0x06,
    FLASH_CMD_SECTOR_ERASE              = 0x20,
    FLASH_CMD_READ_UNIQUE_ID            = 0x4B,
    FLASH_CMD_BLOCK32_ERASE             = 0x52,
    FLASH_CMD_CHIP_ERASE                = 0x60,
    FLASH_CMD_PAGE_ERASE                = 0x81,
    FLASH_CMD_REMS                      = 0x90,
    FLASH_CMD_BLOCK64_ERASE             = 0xD8,
    FLASH_CMD_RELEASE_POWER_DOWN        = 0xAB,
    FLASH_CMD_DISABLE_QPI               = 0xFF,
};

enum SPI_FLASH_READ_MODE
{
    SPI_FLASH_READ_SERIAL_MODE          = 0x0,
    SPI_FLASH_READ_DUAL_MODE            = 0x1,
    SPI_FLASH_READ_QUARD_MODE           = 0x2,
    SPI_FLASH_READ_MODE_RESERVED,
};

enum SPI_FLASH_CMD_MODE
{
    SPI_FLASH_CMD_SERIAL_MODE           = 0x0,
    SPI_FLASH_CMD_DUAL_MODE             = 0x1,
    SPI_FLASH_CMD_QUARD_MODE            = 0x2,
    SPI_FLASH_CMD_MODE_RESERVED,
};

void hal_spi_flash_init(uint8_t read_mode, uint8_t cmd_mode, uint8_t clk_div);

void hal_spi_flash_disable_read(void);
void hal_spi_flash_enable_read(void);

void hal_spi_flash_erase(uint8_t cmd, uint32_t addr);
void hal_spi_flash_send_command(uint8_t cmd);
void hal_spi_flash_page_program(uint8_t cmd, uint32_t addr);
bool hal_spi_flash_send_data(const uint8_t *data, uint32_t length, bool quard_flag);
uint8_t hal_spi_flash_read_status_register(uint8_t cmd);

bool hal_spi_flash_flush_fifo(bool clr_rx, bool clr_tx);
void hal_spi_flash_enable_continuous_mode(bool enable);

void hal_spi_flash_read_uid(uint8_t cmd, uint8_t* buf, uint8_t length);

uint32_t hal_spi_flash_recv_data(uint8_t* buf, uint32_t length);

#endif

