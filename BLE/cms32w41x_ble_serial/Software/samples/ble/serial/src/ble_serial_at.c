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
 * @file    ble_serial_at.c
 *
 * @brief    -
 *
 *****************************************************************************
*/

#include "co_types.h"
#include "co_mem.h"
#include "co_timer.h"
#include "co_event.h"
#include "co_sleep.h"
#include "co_msg.h"

#include "bt_types.h"
#include "bt_msg.h"
#include "bt_stack_config.h"
#include "bt_stack_api.h"
#include "bt_hci.h"

#include "hal_bt.h"
#include "hal_sys.h"
#include "nvram_api.h"

#include "ble_serial_api.h"

#define BLE_SERIAL_READ_MEM_LENGTH          240

typedef struct
{
    const char*     cmd_str;
    uint8_t         cmd_len;
    uint8_t (*cmd_handler)(const char * data, uint16_t data_len);
}ble_serial_at_entry_t;

uint8_t ble_serial_at_string_to_upper(char* str)
{
    char* ptemp = str;
    
    //this convert function would stop at '\n', '\r', '\0',  '=',  '?'
    while(*str++)
    {
        if( (*str == '=') || (*str == '?') || (*str == 0))
            return str - ptemp;
        
        if( (*str >= 'a') && (*str <= 'z') )
        {
            *str = *str - 0x20;
        }
    }
    return str - ptemp;
}

uint8_t ble_serial_at_enable_single_tone_handler(const char * data, uint16_t data_len)
{
    char     *  end;
    uint8_t     level;
    uint8_t     chn;
    uint32_t    timeout = 0;
    
    if(data[0] != '=')
    {
        return BLES_AT_ERR_INVALID_FMT;
    }
    
    level = strtoul(data + 1, NULL, 10);
    if( level > 7 )
    {
        return BLES_AT_ERR_INVALID_PARAM;
    }
    
    chn = strtoul(data + 3, &end, 10);
    if( chn > 39 )
    {
        return BLES_AT_ERR_INVALID_PARAM;
    }

    if(*end == ',')
    {
        timeout = strtoul(end+1, NULL, 10);
    }

    ble_serial_enable_single_tone(level, chn, timeout);

    return BLES_AT_ERR_SUCCESS;
}

uint8_t ble_serial_at_xtal_config_handler(const char * data, uint16_t data_len)
{
    uint8_t     coarse;
    uint8_t     fine;
    char *      end;

    if(data[0] != '=')
    {
        return BLES_AT_ERR_INVALID_FMT;
    }
    
    coarse = strtoul(data + 1, &end, 10);
    if(coarse > 0xF)
    {
        return BLES_AT_ERR_INVALID_PARAM;
    }

    fine = strtoul(end + 1, NULL, 10);
    if(fine > 0x3f)
    {
        return BLES_AT_ERR_INVALID_PARAM;
    }

    hal_sys_xtal_param_config(coarse, fine);
    
    return BLES_AT_ERR_SUCCESS;
}

uint8_t ble_serial_at_xtal_calib_cmpl_handler(const char * data, uint16_t data_len)
{
    uint8_t     coarse;
    uint8_t     fine;
    char *      end;
    nvram_xtal_cfg_t cfg;

    if(data[0] != '=')
    {
        return BLES_AT_ERR_INVALID_FMT;
    }
    
    coarse = strtoul(data + 1, &end, 10);
    if(coarse > 0xF)
    {
        return BLES_AT_ERR_INVALID_PARAM;
    }

    fine = strtoul(end + 1, NULL, 10);
    if(fine > 0x3f)
    {
        return BLES_AT_ERR_INVALID_PARAM;
    }

    hal_sys_xtal_param_config(coarse, fine);

    memset(&cfg, 0, sizeof(cfg));
    cfg.coarse = coarse;
    cfg.fine   = fine;
    nvram_store_item_data(NVRAM_ID_XTAL_CONFIG, (uint8_t*)&cfg, sizeof(cfg));
    
    return BLES_AT_ERR_SUCCESS;
}

void ble_serial_at_read_mem_timer(void* arg)
{
    uint8_t * addr = (uint8_t*)arg;

    ble_serial_send_data(addr, BLE_SERIAL_READ_MEM_LENGTH);
}

uint8_t ble_serial_at_read_mem_handler(const char* data, uint16_t data_len)
{
    uint32_t    address;

    if(data[0] != '=')
    {
        return BLES_AT_ERR_INVALID_FMT;
    }
    
    address = strtoul(data + 1, NULL, 16);
    if(address & 0x3)
    {
        // address should be 4-byte aligned.
        return BLES_AT_ERR_INVALID_PARAM;
    }

    co_lptimer_create(100, (void*)address, CO_LPTIMER_ONE_SHOT, ble_serial_at_read_mem_timer);

    return BLES_AT_ERR_SUCCESS;
}


const ble_serial_at_entry_t g_ble_at_cmd_table[] = 
{
    {"AT+SINGLETONE",       13,     ble_serial_at_enable_single_tone_handler}, 
    {"AT+XTALCFG",          10,     ble_serial_at_xtal_config_handler},
    {"AT+XTALCMPL",         11,     ble_serial_at_xtal_calib_cmpl_handler},
    {"AT+READMEM",          10,     ble_serial_at_read_mem_handler},
};

uint8_t ble_serial_at_cmd_parser(char* data, uint16_t data_len)
{
    int i = 0;
    int ret = 0;
    int cmd_len = 0;
    int cmd_num = sizeof(g_ble_at_cmd_table)/sizeof(ble_serial_at_entry_t);
    const ble_serial_at_entry_t * p_entry;
    
    cmd_len = ble_serial_at_string_to_upper(data);
    
    if( !((data[0] == 'A') && (data[1] == 'T') && (data[2] == '+')) )
    {
        //received an unexpected data, report to upper layer.
        return BLES_AT_ERR_INVALID_FMT;
    }
    
    for( ; i < cmd_num; i++)
    {
        p_entry = &g_ble_at_cmd_table[i];
        if((cmd_len == p_entry->cmd_len) && (strncmp(p_entry->cmd_str + 3, &data[3], cmd_len-3) == 0))
        {   
            ret = p_entry->cmd_handler(data + cmd_len, data_len - cmd_len);
            memset(data, 0, data_len);
            break;
        }
    }
    
    if( i == cmd_num )
    {
        return BLES_AT_ERR_INVALID_CMD;
    }

    if( ret == 0 )
    {
        return BLES_AT_ERR_SUCCESS;
    }
    else
    {
        return ret;
    }
}



