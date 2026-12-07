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
 * @file    nvram_api.c
 *
 * @brief    -
 *
 *****************************************************************************
*/

#include "co_types.h"
#include "co_mem.h"
#include "sys_trace.h"

#include "drv_flash_api.h"
#include "chip_defs.h"
#include "nvram_api.h"
#include "board_cfg.h"

#include "hal_irq.h"
#include "hal_ahb_cache.h"


#define NVRAM_BASE                  ( FLASH_CACHE_BASE + USER_DATA_BASE )

#define NVRAM_END                   ( NVRAM_BASE + USER_DATA_SIZE )

#define NVRAM_ID_INVALID            0xFFFF

nvram_header_t *g_nvram_tail = NULL;

static void nvram_init(void)
{
    bool    err = false;
    nvram_header_t *it = (nvram_header_t*)NVRAM_BASE;

    drv_flash_open(false, FLASH_SIZE);

    /*traverse user data space.*/
    while(it->id != NVRAM_ID_INVALID)
    {
        if(it->id == 0 || it->length == 0 || it->id >= NVRAM_ID_MAX)
        {
            //invalid data exist
            err = true;
            break;
        }
        
        it = (nvram_header_t*) ((uint8_t*)it + sizeof(nvram_header_t) + it->length);

        if((uint32_t)it >= NVRAM_END)
        {
            err = true;
            break;
        }
    }
    
    if((uint32_t)it < NVRAM_END && !err)
    {
        g_nvram_tail = it;
    }
    else
    {
        sys_log_print(LOG_LEVEL_ERR, LOG_MOD_NVRAM, "user data space is dirty, re-init user data\n\r");
        nvram_clear_all();
    }
}

static nvram_header_t* nvram_find_item(uint16_t id)
{
    nvram_header_t *it = (nvram_header_t*)NVRAM_BASE;

    /*traverse user data space.*/
    while(it->id != NVRAM_ID_INVALID)
    {
        if(it->id >= NVRAM_ID_MAX || it->id == 0)
        {
            sys_log_print(LOG_LEVEL_ERR, LOG_MOD_NVRAM, "user data space is dirty\n\r");
            nvram_clear_all();
            break;
        }
        
        if(it->id == id)
        {
            return it;
        }
        
        it = (nvram_header_t*) ((uint8_t*)it + sizeof(nvram_header_t) + it->length);
        if((uint32_t)it > (NVRAM_END - sizeof(nvram_header_t)))
        {
            /*check boundary*/
            break;
        }
    }

    return NULL;    
}

uint8_t nvram_get_item_data(uint16_t id, uint8_t * buf, uint16_t length)
{
    nvram_header_t *it;

    if(id >= NVRAM_ID_MAX)
    {
        sys_log_print(LOG_LEVEL_DBG, LOG_MOD_NVRAM, "get invalid id:%d\n\r", id);
        return CO_ERR_INVALID_PARAM;
    }

    if(g_nvram_tail == NULL)
    {
        nvram_init();
    }
    
    it = nvram_find_item(id);
    if(it == NULL)
    {
        //sys_log_print(LOG_LEVEL_DBG, LOG_MOD_NVRAM, "not found id:%d\n\r", id);
        return CO_ERR_NOT_FOUND;
    }

    memcpy(buf, (uint8_t*)it + sizeof(nvram_header_t), length);
    
    return CO_ERR_SUCCESS;
}

uint8_t nvram_store_item_data(uint16_t id, const uint8_t* buf, uint16_t length)
{
    nvram_header_t *it;
    
    if(id >= NVRAM_ID_MAX)
    {
        sys_log_print(LOG_LEVEL_DBG, LOG_MOD_NVRAM, "store invalid id:%d\n\r", id);
        return CO_ERR_INVALID_PARAM;
    }
    
    if(g_nvram_tail == NULL)
    {
        nvram_init();
    }
    
    it = nvram_find_item(id);
    
    if(it == NULL)
    {
        uint32_t  size;
        uint8_t * ptemp;
        nvram_header_t *new_item;

        size = sizeof(nvram_header_t) + ((length + 3) & (~3));
        
        /*check boundary*/
        if( ((uint32_t)g_nvram_tail + size) > NVRAM_END )
        {
            sys_log_print(LOG_LEVEL_ERR, LOG_MOD_NVRAM, "exceed user data space\n\r");
            return CO_ERR_EXCEED_LIMITS;
        }

        new_item = (nvram_header_t*)g_nvram_tail;
        if(new_item->id != NVRAM_ID_INVALID)
        {
            sys_log_print(LOG_LEVEL_ERR, LOG_MOD_NVRAM, "flash data damaged.\n\r");
            return CO_ERR_UNKNOW;
        }
        
        // to reduce times of writing flash.
        ptemp = co_malloc(size);
        if(ptemp == NULL)
        {
            sys_log_print(LOG_LEVEL_ERR, LOG_MOD_NVRAM, "nvram malloc fail\n\r");
            return CO_ERR_OUT_OF_MEMORY;
        }
        new_item = (nvram_header_t*)ptemp;
        new_item->id     = id;
        new_item->length = (length + 3) & (~3);

        memcpy(ptemp + sizeof(nvram_header_t), buf, length);
        
        drv_flash_write((uint32_t)g_nvram_tail, ptemp, size);
        g_nvram_tail = (nvram_header_t*)((uint32_t)g_nvram_tail + size);
        hal_cache_invalid_range(NVRAM_BASE, NVRAM_END);
        
        co_free(ptemp);
    }
    else
    {
        uint8_t *   ptemp;
        uint32_t    size;
        uint32_t    start_addr = 0;

        /*check if length bigger than item's length*/
        if(length > it->length)
        {
            sys_log_print(LOG_LEVEL_ERR, LOG_MOD_NVRAM, "invaid data length to store.\n\r");
            return CO_ERR_EXCEED_LIMITS;
        }

        // calc how many valid bytes in this sector. 
        size = (uint32_t)g_nvram_tail & (FLASH_SECTOR_SIZE -1);
        
        ptemp = (uint8_t*)co_malloc(size);
        if(ptemp == NULL)
        {
            sys_log_print(LOG_LEVEL_DBG, LOG_MOD_NVRAM, "store malloc fail\n\r");
            return CO_ERR_OUT_OF_MEMORY;
        }

        /*this sector's start address*/
        start_addr = (uint32_t)it & (~(FLASH_SECTOR_SIZE-1));

        /*copy the valid bytes.*/
        memcpy(ptemp, (uint8_t*)start_addr, size);

        /*update target buf*/
        memcpy(ptemp + ((uint32_t)it & (FLASH_SECTOR_SIZE-1)) + sizeof(nvram_header_t), buf, length);
        
        HAL_SYS_DISABLE_IRQ();
        drv_flash_unit_erase(FLASH_ERASE_SECTOR, start_addr);
        HAL_SYS_ENABLE_IRQ();
        
        drv_flash_write(start_addr, ptemp, size);
        hal_cache_invalid_range(NVRAM_BASE, NVRAM_END);

        co_free(ptemp);
    }

    return CO_ERR_SUCCESS;
}

void nvram_clear_all(void)
{
    HAL_SYS_DISABLE_IRQ();
    drv_flash_unit_erase(FLASH_ERASE_SECTOR, NVRAM_BASE);
    HAL_SYS_ENABLE_IRQ();

    hal_cache_invalid_range(NVRAM_BASE, NVRAM_END);
    g_nvram_tail = (nvram_header_t*)NVRAM_BASE;
}

