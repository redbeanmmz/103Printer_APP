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
 * @file    sys_trace.c
 *
 * @brief    -
 *
 *****************************************************************************
*/

#include "co_types.h"
#include "co_mem.h"

#include <stdio.h>
#include "sys_trace.h"
#include "hal_irq.h"
#include "hal_uart.h"

#include "board_cfg.h"

// 只有打印机BLE串口板显式关闭日志，其他板卡继续沿用SDK原有输出行为。
#ifndef BOARD_TRACE_UART_LOG_ENABLE
#define BOARD_TRACE_UART_LOG_ENABLE 1
#endif

#ifdef SYS_DEBUG

#define SYS_TRACE_BUF_SIZE       128

#if BOARD_TRACE_UART_LOG_ENABLE
static uint8_t   g_log_level   = LOG_LEVEL_NONE; // 当前允许输出的日志级别
static uint16_t  g_log_module  = 0; // 当前允许输出的模块位掩码
static char      g_log_buf[SYS_TRACE_BUF_SIZE]; // 仅日志启用时分配的格式化缓冲区
#endif
const char       g_h2c_map[16] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'A', 'B', 'C', 'D', 'E', 'F'};

#if BOARD_TRACE_UART_LOG_ENABLE
/*
- sys_log_print_plat：生成带模块名称前缀的串口诊断文本。
- 1. 选择模块标签；2. 拼接并格式化内容；3. 发送到诊断UART。
- 入参：module为模块掩码，fmt为格式串，args为已初始化的可变参数列表。
- 返回值：无；仅在板级允许UART日志时编译此函数。
*/
static void sys_log_print_plat(uint16_t module, const char*fmt, va_list args)
{
    char *buf;
    char *str;
    int i;

    buf = g_log_buf;
    
    if(module & LOG_MOD_HAL)
    {
        str = "HAL";
    }
    else if(module & LOG_MOD_AUDIO)
    {
        str = "AUDIO";
    }
    else if(module & LOG_MOD_MEM)
    {
        str = "MEM";
    }
    else if(module & LOG_MOD_TIMER)
    {
        str = "TIMER";
    }
    else if(module & LOG_MOD_NVRAM)
    {
        str = "NVRAM";
    }
    else if(module & LOG_MOD_MSG)
    {
        str = "MSG";
    }
    else if(module & LOG_MOD_CHARGER)
    {
        str = "CHARGER";
    }
    else if(module & LOG_MOD_APP)
    {
        str = "APP";
    }
    else if(module & LOG_MOD_GPKEY)
    {
        str = "GPKEY";
    }
    else
    {
        str = "USR";
    }
    
    i = sprintf(buf,"[%s]", str);
    i+= vsnprintf(buf + i, SYS_TRACE_BUF_SIZE-i-1, fmt, args);

    buf[i] = '\0';
    hal_uart_puts(TRACE_UART, buf);
}

#endif

/*
- sys_log_module_init：在允许串口诊断的板卡上记录日志过滤条件。
- 1. 根据板级开关决定是否记录；2. 启用时保存级别和模块掩码。
- 入参：level为日志级别，module为允许输出的模块位掩码。
- 返回值：无；打印机透传板不启用任何串口日志。
*/
void sys_log_module_init(uint8_t level, uint16_t module)
{
    #if BOARD_TRACE_UART_LOG_ENABLE
    g_log_level = level;
    g_log_module= module;
    #else
    (void)level;
    (void)module;
    #endif
}

/*
- sys_log_print：按板级串口开关、日志级别和模块掩码输出日志。
- 1. 判断串口是否允许日志；2. 匹配级别和模块后格式化并输出。
- 入参：level为级别，module为模块位掩码，fmt及可变参数为日志内容。
- 返回值：无；日志关闭或条件不匹配时不输出任何字节。
*/
void sys_log_print(uint8_t level, uint16_t module, const char* fmt, ...)
{
    #if BOARD_TRACE_UART_LOG_ENABLE
    va_list args;
    
    if((level <= g_log_level) && (module & g_log_module))
    {
        va_start(args, fmt);
        sys_log_print_plat(module, fmt, args);
        va_end(args);
    }
    #else
    (void)level;
    (void)module;
    (void)fmt;
    #endif
}

/*
- co_printf：在板级允许时输出格式化诊断文本。
- 1. 检查日志开关；2. 格式化到共享缓冲区并发送UART。
- 入参：fmt为格式字符串，可变参数为待格式化的值。
- 返回值：无；打印机透传板关闭日志时直接返回，不干扰二进制数据。
*/
void co_printf(const char* fmt, ...)
{
    #if BOARD_TRACE_UART_LOG_ENABLE
    int i;
    char* buf;
    va_list args;

    buf = g_log_buf; 
    va_start(args, fmt);
    i = vsnprintf(buf, SYS_TRACE_BUF_SIZE-1, fmt, args);
    va_end(args);

    buf[i] = '\0';
    hal_uart_puts(TRACE_UART, buf);
    #else
    (void)fmt;
    #endif
}

/*
- co_printf_n：在板级允许时输出限定长度的文本及换行。
- 1. 检查日志开关；2. 输出至终止符或n字节；3. 追加SDK原有换行。
- 入参：str为文本起始地址，n为最多输出的字符数。
- 返回值：无；打印机透传板关闭日志时不发送文本或换行。
*/
void co_printf_n(const char* str, uint8_t n)
{
    #if BOARD_TRACE_UART_LOG_ENABLE
    while(*str && n)
    {
        hal_uart_putc(TRACE_UART, *str);
        str++;
        n--;
    }
    hal_uart_puts(TRACE_UART, "\n\r");
    #else
    (void)str;
    (void)n;
    #endif
}


/*
- co_dump：在板级允许时输出带地址的十六进制诊断数据。
- 1. 检查日志开关；2. 每16字节格式化一行；3. 输出剩余字节。
- 入参：data为数据地址，length为数据字节数。
- 返回值：无；打印机透传板关闭日志时不访问或输出诊断数据。
*/
void co_dump(uint8_t* data, uint16_t length)
{
    #if BOARD_TRACE_UART_LOG_ENABLE
    char* buf = g_log_buf;
    int index = 0;

    while(length > 16)
    {
        index = sprintf(buf, "%08x: ", (uint32_t)data);
        for(int i = 0; i < 16; i++)
        {
            buf[index++] = g_h2c_map[data[i] >> 4];
            buf[index++] = g_h2c_map[data[i] & 0xF];
            buf[index++] = ' ';

            if(i == 7)
            {
                buf[index++] = ' ';
                buf[index++] = ' ';
            }
        }

        buf[index++] = '\n';
        buf[index++] = '\r';
        buf[index++] = 0;

        hal_uart_puts(TRACE_UART, buf);

        index = 0;
        length -= 16;
        data += 16;
    }

    if( length )
    {
        index = sprintf(buf, "%08x: ", (uint32_t)data);
        for(int i = 0; i < length; i++)
        {
            buf[index++] = g_h2c_map[data[i] >> 4];
            buf[index++] = g_h2c_map[data[i] & 0xF];
            buf[index++] = ' ';

            if(i == 7)
            {
                buf[index++] = ' ';
            }
        }

        buf[index++] = '\n';
        buf[index++] = '\r';
        buf[index] = 0;

        hal_uart_puts(TRACE_UART, buf);
        
        buf[0] = 0;
    }
    #else
    (void)data;
    (void)length;
    #endif
}

#endif

/*
- bt_log_out：按板级开关控制蓝牙协议栈的诊断字符串输出。
- 1. 判断SYS_DEBUG及板级串口日志开关；2. 仅允许诊断时发送UART。
- 入参：s为以零结尾的蓝牙日志字符串。
- 返回值：无；打印机透传板不向UART发送协议栈日志。
*/
void bt_log_out(const char* s)
{
    #if defined(SYS_DEBUG) && BOARD_TRACE_UART_LOG_ENABLE
    hal_uart_puts(TRACE_UART, s);
    #else
    (void)s;
    #endif
}

