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
 * @file    co_types.h
 *
 * @brief    -
 *
 *****************************************************************************
*/

#ifndef __CO_TYPES_H__
#define __CO_TYPES_H__

#ifndef BIT
#define BIT(x)            (1 << (x))
#endif

#ifndef BIT0
#define BIT0              (1ul << 0)
#define BIT1              (1ul << 1)
#define BIT2              (1ul << 2)
#define BIT3              (1ul << 3)
#define BIT4              (1ul << 4)
#define BIT5              (1ul << 5)
#define BIT6              (1ul << 6)
#define BIT7              (1ul << 7)
#define BIT8              (1ul << 8)
#define BIT9              (1ul << 9)
#define BIT10             (1ul << 10)
#define BIT11             (1ul << 11)
#define BIT12             (1ul << 12)
#define BIT13             (1ul << 13)
#define BIT14             (1ul << 14)
#define BIT15             (1ul << 15)
#define BIT16             (1ul << 16)
#define BIT17             (1ul << 17)
#define BIT18             (1ul << 18)
#define BIT19             (1ul << 19)
#define BIT20             (1ul << 20)
#define BIT21             (1ul << 21)
#define BIT22             (1ul << 22)
#define BIT23             (1ul << 23)
#define BIT24             (1ul << 24)
#define BIT25             (1ul << 25)
#define BIT26             (1ul << 26)
#define BIT27             (1ul << 27)
#define BIT28             (1ul << 28)
#define BIT29             (1ul << 29)
#define BIT30             (1ul << 30)
#define BIT31             (1ul << 31)
#endif

#ifndef NULL
#define NULL                0
#endif

#ifndef TRUE
#define TRUE                1
#endif

#ifndef FALSE
#define FALSE               0
#endif

#define FUNC_CALLER         __builtin_return_address(0)

#define PACKED              __attribute__((packed))

#define __RAM_CODE__        __attribute__((section("ram_code")))


enum COMMON_ERR_CODES
{
    CO_ERR_SUCCESS          = 0x00,
    CO_ERR_INVALID_PARAM    = 0x01,
    CO_ERR_INVALID_STATE    = 0x02,
    CO_ERR_OUT_OF_MEMORY    = 0x03,
    CO_ERR_NOT_FOUND        = 0x04,
    CO_ERR_WRITE_FLASH      = 0x05,
    CO_ERR_EXCEED_LIMITS    = 0x06,
    CO_ERR_NOT_ALIGNED      = 0x07,
    CO_ERR_EMPTY_QUEUE      = 0x08,
    CO_ERR_TIMEOUT          = 0x09,
    CO_ERR_HW_BUSY          = 0x0A,
    CO_ERR_UNKNOW           = 0x0B,
    CO_ERR_CONFIG_FAILED    = 0x0C,
};



#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include <stdarg.h>
#include <stdlib.h>

#define WRITE_LE_UINT16(ptr,val)	(((*((uint8_t *)(ptr)))=((uint8_t)(val))),((*((uint8_t *)((ptr)+1)))=((uint8_t)((val)>>8))))
#define WRITE_LE_UINT24(ptr,val)	(((*((uint8_t *)(ptr)))=((uint8_t)(val))),((*((uint8_t *)((ptr)+1)))=((uint8_t)((val)>>8))),((*((uint8_t *)((ptr)+2)))=((uint8_t)((val)>>16))))
#define WRITE_LE_UINT32(ptr,val)	(((*((uint8_t *)(ptr)))=((uint8_t)(val))),((*((uint8_t *)((ptr)+1)))=((uint8_t)((val)>>8))),((*((uint8_t *)((ptr)+2)))=((uint8_t)((val)>>16))),((*((uint8_t *)((ptr)+3)))=((uint8_t)((val)>>24))))

#define READ_LE_UINT16(ptr)     ((uint16_t)(((uint16_t)(*((uint8_t *)(ptr))))|((*((uint8_t *)((ptr)+1)))<<8)))
#define READ_LE_UINT24(ptr)     ((uint32_t)(((uint32_t)(*((uint8_t *)(ptr))))|((*((uint8_t *)((ptr)+1)))<<8)|((*((uint8_t *)((ptr)+2)))<<16)))
#define READ_LE_UINT32(ptr)     ((uint32_t)(((uint32_t)(*((uint8_t *)(ptr))))|((*((uint8_t *)((ptr)+1)))<<8)|((*((uint8_t *)((ptr)+2)))<<16)|((*((uint8_t *)((ptr)+3)))<<24)))

#define READ_BE_UINT16(ptr)     ((uint16_t)(((uint16_t)(*((uint8_t *)((ptr)+1))))|((*((uint8_t *)((ptr))))<<8)))
#define READ_BE_UINT32(ptr)     ((uint32_t)(((*((uint8_t *)((ptr))))<<24)|((*((uint8_t *)((ptr)+1)))<<16)|((*((uint8_t *)((ptr)+2)))<<8)|((*((uint8_t *)((ptr)+3)))<<0)))
#define WRITE_BE_UINT32(ptr,val)  (((*((uint8_t *)((ptr)+3)))=((uint8_t)(val))),((*((uint8_t *)((ptr)+2)))=((uint8_t)((val)>>8))),((*((uint8_t *)((ptr)+1)))=((uint8_t)((val)>>16))),((*((uint8_t *)((ptr))))=((uint8_t)((val)>>24))))

#endif

