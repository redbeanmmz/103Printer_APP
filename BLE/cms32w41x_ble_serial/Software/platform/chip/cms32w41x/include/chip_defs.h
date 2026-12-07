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
 * @file    chip_defs.h
 *
 * @brief    -
 *
 *****************************************************************************
*/

#ifndef __CHIP_DEF_H__
#define __CHIP_DEF_H__


#define	FLASH_BASE	                        0x11000000
#define FLASH_CODE_BASE                     0x11001000

/*cache address*/
#define FLASH_CACHE_BASE                    0x10000000

#if BLE_APP_OTA_SERVICE_SUPPORT ==1
#if BLE_APP_OTA_USING_BACKUP_WAY ==1
#define FLASH_CACHE_CODE_BASE               0x10003000
#define FLASH_CACHE_CODE_ENTRY              0x10003021
#else
#define FLASH_CACHE_CODE_BASE               0x1000A000
#define FLASH_CACHE_CODE_ENTRY              0x1000A021
#endif
#elif BLE_APP_OTU_SUPPORT ==1
#define FLASH_CACHE_CODE_BASE               0x10004000
#define FLASH_CACHE_CODE_ENTRY              0x10004021
#else
#define FLASH_CACHE_CODE_BASE               0x10001000
#define FLASH_CACHE_CODE_ENTRY              0x10001021
#endif

#ifdef OTA_BOOT_SUPPORT
#if OTA_BOOT_USING_BACKUP_WAY ==1
#define FLASH_CACHE_MAIN_CODE_BASE          0x10003000
#define FLASH_CACHE_MAIN_CODE_ENTRY         0x10003021
#else
#define FLASH_CACHE_MAIN_CODE_BASE          0x1000A000
#define FLASH_CACHE_MAIN_CODE_ENTRY         0x1000A021
#endif
#endif

#if FLASH_SIZE == 0x80000
//512KB flash,  MAX APP Binary size 236KB
#define FLASH_OTA_BACKUP_APP_BASE           0x10043000
#define FLASH_OTA_BACKUP_APP_SIZE           0x3B000
#else
//256KB flash, (0x10003000 + 0x1E000), MAX APP Binary size 120KB
#define FLASH_OTA_BACKUP_APP_BASE           0x10021000
#define FLASH_OTA_BACKUP_APP_SIZE           0x1E000
#endif

#ifdef OTU_BOOT_SUPPORT
#define FLASH_CACHE_MAIN_CODE_BASE          0x10004000
#define FLASH_CACHE_MAIN_CODE_ENTRY         0x10004021

#define FLASH_OTU_BOOT_CODE_SIZE            0x3000
/*MAX APP flash size 116KB*/
#define FLASH_OTU_APP_CODE_SIZE             0x1D000

#define FLASH_OTU_APP_BACK_BASE             0x11021000

#define FLASH_OTU_FLAG_ADDR                 (FLASH_BASE)
#define FLASH_OTU_FLAG_PATTERN              (0x524D4943)

#endif


#define SYS_CACHE_SPACE_SIZE                0x00100000


#define FLASH_OTA_FLAG_ADDR                 (FLASH_BASE)
#define FLASH_OTA_FLAG_PATTERN              (0x524D4943)
#define FLASH_OTA_CREDIT_CODE_ADDR          (FLASH_OTA_FLAG_ADDR + 4)
#define FLASH_OTA_RANDOM_ADDRESS_ADDR       (FLASH_OTA_CREDIT_CODE_ADDR + 4)


#define FLASH_PROGRAMMED_PATTERN_ADDR       (FLASH_CODE_BASE)
#define FLASH_PATCH_START_ADDR_FLAG_ADDR    (FLASH_CODE_BASE+4)
#define FLASH_PATCH_SIZE_FLAG_ADDR          (FLASH_CODE_BASE+8)

#define FLASH_IMAGE_MIC_CODE_ADDR           (FLASH_BASE + 256)
#define FLASH_IMAGE_RF_CALIB_ADDR           (FLASH_BASE + 512)

#define FLASH_EXCEPTION_CODE_ADDR           (FLASH_CACHE_BASE+1536)


#define FLASH_PROGRAMMED_PATTERN            0x726D6963
#define FAST_WARM_RESET_PATTERN             0x726D6963
#define HCI_RESET_SYSTEM_PATTERN            0xA5A5A5A5


#define SYS_RAM_BASE1                       0x20000000
#define SYS_RAM_SIZE1                       0x00002000
#define SYS_RAM_BLOCK1_RET_OFF              (0x01)

#define SYS_RAM_BASE2                       0x20002000
#define SYS_RAM_SIZE2                       0x00002000
#define SYS_RAM_BLOCK2_RET_OFF              (0x02)

#define SYS_RAM_BASE22                      0x20004000
#define SYS_RAM_SIZE22                      0x00002000
#define SYS_RAM_BLOCK22_RET_OFF             (0x04)

#define SYS_RAM_BASE3                       0x20007000
#define SYS_RAM_SIZE3                       0x00001000
#define SYS_RAM_BLOCK3_RET_OFF              (0x10)

#define SYS_RAM_BASE4                       0x2000C000
#define SYS_RAM_SIZE4                       0x00002000
#define SYS_RAM_BLOCK4_RET_OFF              (0x80)

// memory block 5 has no retention function
#define SYS_RAM_BASE5                       0x20008000
#define SYS_RAM_SIZE5                       0x00002000

#define RAM_RUN_BASE		                0x20000000

#define SYS_STACK_BOTTOM_ADDR               (0x20006b9c)
#define SYS_STACK_DFT_PATTERN               (0xFDFDFDFD)

#define CHIP_ID_NUM                         (0x1200)

#define CHIP_ROM_VER                        (0x22)
#endif


