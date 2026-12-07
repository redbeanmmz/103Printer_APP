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
 * @file    dev_info_service.c
 *
 * @brief    -
 *
 *****************************************************************************
*/

#include "co_types.h"
#include "bt_types.h"
#include "bt_stack_config.h"
#include "bt_stack_api.h"

#include "ble_uuid_def.h"
#include "ble_srv_api.h"

#include "ble_app_config.h"

#if BLE_APP_DEVICE_INFO_SERVICE_SUPPORT == 1


#ifdef DIS_MANUFACTURER_NAME
static const u_int8 device_mns[]     = DIS_MANUFACTURER_NAME;
GATT_DEF_SHORT_CHARACTER(device_mns, UUID_CHARA_MANUFACTURER_NAME, ATT_CHARA_PROP_READ);
#endif


#ifdef DIS_MODEL_NUMBER
static const u_int8 device_mn[]   = DIS_MODEL_NUMBER;
GATT_DEF_SHORT_CHARACTER(device_mn, UUID_CHARA_MODEL_NUMBER, ATT_CHARA_PROP_READ);
#endif

#ifdef DIS_SERIAL_NUMBER
static const u_int8 device_sn[]     = DIS_SERIAL_NUMBER;
GATT_DEF_SHORT_CHARACTER(device_sn, UUID_CHARA_SERIAL_NUMBER, ATT_CHARA_PROP_READ);
#endif

#ifdef DIS_HARDWARE_REVISION
static const u_int8 device_hr[]     = DIS_HARDWARE_REVISION;
GATT_DEF_SHORT_CHARACTER(device_hr, UUID_CHARA_HARDWARE_REVISION, ATT_CHARA_PROP_READ);
#endif

#ifdef DIS_FIRMWARE_REVISION
static const u_int8 device_fr[]     = DIS_FIRMWARE_REVISION;
GATT_DEF_SHORT_CHARACTER(device_fr, UUID_CHARA_FIRMWARE_REVISION, ATT_CHARA_PROP_READ);
#endif

#ifdef DIS_SOFTWARE_REVISION
static const u_int8 device_sr[]     = DIS_SOFTWARE_REVISION;
GATT_DEF_SHORT_CHARACTER(device_sr, UUID_CHARA_SOFTWARE_REVISION, ATT_CHARA_PROP_READ);
#endif

#ifdef DIS_SYSTEM_ID
static const u_int8 device_si[]     = DIS_SYSTEM_ID;
GATT_DEF_SHORT_CHARACTER(device_si, UUID_CHARA_SYSTEM_ID, ATT_CHARA_PROP_READ);
#endif

#ifdef DIS_REGISTRATION_CERT_DATA
static const u_int8 device_rcd[]     = DIS_REGISTRATION_CERT_DATA;
GATT_DEF_SHORT_CHARACTER(device_rcd, UUID_CHARA_REGISTRATION_CERTIFICATE, ATT_CHARA_PROP_READ);
#endif

#ifdef DIS_PNPID_VENDOR_ID_SOURCE
static const u_int8 device_pnp[]     = {DIS_PNPID_VENDOR_ID_SOURCE, (DIS_VENDOR_ID & 0xFF), (DIS_VENDOR_ID>>8), 
                                            (DIS_PRODUCT_ID & 0xFF), (DIS_PRODUCT_ID>>8), (DIS_PRODUCT_VERSION & 0xFF), (DIS_PRODUCT_VERSION>>8)};
GATT_DEF_SHORT_CHARACTER(device_pnp, UUID_CHARA_PNP_ID, ATT_CHARA_PROP_READ);
#endif


//Device Information Service
GATT_DEF_SERVICE(dev_info_service, UUID_SERVICE_DEVICE_INFORMATION);
const gatt_attribute_t g_dev_info_service[] =
{
    GATT_DECLARE_SERVICE(dev_info_service),

#ifdef DIS_MANUFACTURER_NAME	
	//manufacturer name characteristic declaration
	GATT_DECLARE_CHARACTER(device_mns),
    GATT_DECLARE_CHAR_STR_VALUE(device_mns, GATT_READABLE, UUID_CHARA_MANUFACTURER_NAME, 0, NULL),
#endif

#ifdef DIS_MODEL_NUMBER
	//model number characteristic declaration
	GATT_DECLARE_CHARACTER(device_mn),
    GATT_DECLARE_CHAR_STR_VALUE(device_mn, GATT_READABLE, UUID_CHARA_MODEL_NUMBER, 0, NULL),
#endif

#ifdef DIS_SERIAL_NUMBER
	//model serial number characteristic declaration
	GATT_DECLARE_CHARACTER(device_sn),
    GATT_DECLARE_CHAR_STR_VALUE(device_sn, GATT_READABLE, UUID_CHARA_SERIAL_NUMBER, 0, NULL),
#endif

#ifdef DIS_HARDWARE_REVISION
	//model hardware revision characteristic declaration
	GATT_DECLARE_CHARACTER(device_hr),
    GATT_DECLARE_CHAR_STR_VALUE(device_hr, GATT_READABLE, UUID_CHARA_HARDWARE_REVISION, 0, NULL),
#endif

#ifdef DIS_FIRMWARE_REVISION
	//model firmware revision characteristic declaration
	GATT_DECLARE_CHARACTER(device_fr),
    GATT_DECLARE_CHAR_STR_VALUE(device_fr, GATT_READABLE, UUID_CHARA_FIRMWARE_REVISION, 0, NULL),
#endif

#ifdef DIS_SOFTWARE_REVISION
	//model software revision characteristic declaration
	GATT_DECLARE_CHARACTER(device_sr),
    GATT_DECLARE_CHAR_STR_VALUE(device_sr, GATT_READABLE, UUID_CHARA_SOFTWARE_REVISION, 0, NULL),
#endif

#ifdef DIS_SYSTEM_ID
	//model system ID characteristic declaration
	GATT_DECLARE_CHARACTER(device_si),
    GATT_DECLARE_CHAR_VALUE(device_si, GATT_READABLE, UUID_CHARA_SYSTEM_ID, 0, NULL),
#endif

#ifdef DIS_REGISTRATION_CERT_DATA
	//model registeration cert data characteristic declaration
	GATT_DECLARE_CHARACTER(device_rcd),
    GATT_DECLARE_CHAR_VALUE(device_rcd, GATT_READABLE, UUID_CHARA_REGISTRATION_CERTIFICATE, 0, NULL),
#endif

#ifdef DIS_PNPID_VENDOR_ID_SOURCE
    //device pnp characteristic declaration
	GATT_DECLARE_CHARACTER(device_pnp),
    GATT_DECLARE_CHAR_VALUE(device_pnp, GATT_READABLE, UUID_CHARA_PNP_ID, 0, NULL),
#endif

};

void device_info_service_init(void)
{
    ble_add_service(g_dev_info_service, sizeof(g_dev_info_service)/sizeof(gatt_attribute_t));
}

#endif

