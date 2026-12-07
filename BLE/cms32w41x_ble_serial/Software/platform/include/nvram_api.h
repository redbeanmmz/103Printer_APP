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
 * @file    nvram_api.h
 *
 * @brief    -
 *
 *****************************************************************************
*/

#ifndef __NVRAM_API_H__
#define __NVRAM_API_H__


/*nvram storage item type*/
enum NVRAM_ID_TYPES
{
    NVRAM_ID_FACTORY                = 1,
    NVRAM_ID_BTSTACK                = 2,
    NVRAM_ID_MESH_INFO              = 3,
    NVRAM_ID_RF_VALUE               = 4,
    NVRAM_ID_XTAL_CONFIG            = 5,
    NVRAM_ID_USER_DEFINE            = 6,

 

    // the following NVRAM ID was reserved.
    NVRAM_ID_MAX,
};

typedef struct
{
    uint16_t        id;
    uint16_t        length;
}nvram_header_t;

typedef struct
{
    uint8_t         bt_addr[6];
    uint8_t         bt_name[32];
}nvram_factory_t;

typedef struct
{
    uint8_t         coarse;
    uint8_t         fine;
    uint8_t         pad[2];
}nvram_xtal_cfg_t;


/**
 **************************************************************************************
 * @brief  This function is used to retrieve the data from NVRAM.
 *
 * @param  id, see @enum NVRAM_ID_TYPES.
 *
 * @param  buf, a block memory to store the data from NVRAM.
 *
 * @param  length, memory size of the buf point to.
 *
 * @return see enum COMMON_ERR_CODES.
 *************************************************************************************
 */
uint8_t nvram_get_item_data(uint16_t id, uint8_t * buf, uint16_t length);


/**
 **************************************************************************************
 * @brief  This function is used to store data into the NVRAM.
 *
 * @param  id, see @enum NVRAM_ID_TYPES.
 *
 * @param  buf, a pointer to data to be stored.
 *
 * @param  length, memory size of the buf point to.
 *
 * @return see enum COMMON_ERR_CODES.
 *************************************************************************************
 */
uint8_t nvram_store_item_data(uint16_t id, const uint8_t* buf, uint16_t length);


/**
 **************************************************************************************
 * @brief  This function is used to clear all items.
 *
 * @return none.
 *************************************************************************************
 */
void nvram_clear_all(void);

#endif

