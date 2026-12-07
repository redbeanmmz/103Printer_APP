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
 * @file    ble_app_config.h
 *
 * @brief    -
 *
 *****************************************************************************
*/

#ifndef __BLE_APP_CONFIG_H__
#define __BLE_APP_CONFIG_H__


#define BLE_STACK_HEAP_SIZE                         (2048)


#define BLE_APP_MAX_SLAVE_NUM                       1

/****************************Bluetooth SIG Adopted Services******************************/
#define BLE_APP_BASIC_SERVICE_SUPPORT               1

#define BLE_APP_DEVICE_INFO_SERVICE_SUPPORT         1
#define DIS_MANUFACTURER_NAME   "Cmsemicon"
#define DIS_MODEL_NUMBER        "serial-demo"  
#define DIS_SERIAL_NUMBER       "1200V20000000001"
#define DIS_HARDWARE_REVISION   "1.0.0"
#define DIS_FIRMWARE_REVISION   "1.0.0"
#define DIS_SOFTWARE_REVISION   "1.0.0"
#define DIS_SYSTEM_ID           {0x12,0x34,0x56,0xFF,0xFE,0x9A,0xBC,0xDE}
#define DIS_REGISTRATION_CERT_DATA  {0xFF,0xEE,0xDD,0xCC}

#define DIS_PNPID_VENDOR_ID_SOURCE  DIS_VENDOR_ID_SOURCE_USB
#define DIS_VENDOR_ID               0x045E
#define DIS_PRODUCT_ID              0x0040
#define DIS_PRODUCT_VERSION         0x0300  //0xJJMN --JJ.M.N


#define BLE_APP_BATTERY_SERVICE_SUPPORT             0
#define BLE_APP_BATTERY_LEVEL_NOTIFY_SUPPORT        1


/****************************Vendor Defined Services*************************************/
#define BLE_APP_OTA_SERVICE_SUPPORT                 0
#define BLE_APP_OTA_USING_BACKUP_WAY                0

#define BLE_APP_OTA_VERSION_NUMBER                  (0x0209)


#define BLE_APP_VENDOR_ID                           (0x0ac2)
#define BLE_APP_PROJECT_ID                          (0xFF87)
#define BLE_APP_VERSION                             (BLE_APP_OTA_VERSION_NUMBER)


/**************************** Configuration of Services*************************************/

#define BLE_DEVICE_VERSION                          10

#define BLE_DEVICE_NAME                             "ble_serial"

/****************************Advertising Parameters*************************************/

//bit0~bit2 corresponding to channel IDX 37, 38 and 39, respectively.
#define BLE_APP_ADV_CHANNELS                        7

//unit 0.625ms, Range:0x000020 to 0xFFFFFF
#define BLE_APP_ADV_INTERVAL                        1600

//see @enum BLE_ADDR_TYPE
#define BLE_APP_ADV_ADDR_TYPE                       BLE_PUBLIC_ADDR

//see @enum BLE_ADV_TYPE
#define BLE_APP_ADV_TYPE                            ADV_IND

//see @enum BLE_ADV_FILTER_TYPE
#define BLE_APP_ADV_FILTER_TYPE                     ADV_ACCEPT_ALL

// set 1 to enable advertising scanning request notification
#define BLE_APP_ADV_SCAN_NOTI_ENABLE                0


/****************************Slave Preferred Link Parameters*************************************/
//unit 1.25ms, Range: 0x0006 to 0x0C80
#define BT_SLAVE_CONN_PREF_MIN_INTV                 6 //80

//unit 1.25ms, Range: 0x0006 to 0x0C80
#define BT_SLAVE_CONN_PREF_MAX_INTV                 6 //80

//slave latency, Range: 0x0000 to 0x01F3
#define BT_SLAVE_CONN_LATENCY                       0

//unit 10ms, Range: 0x000A to 0x0C80
#define BT_SLAVE_CONN_TIMEOUT                       500

//see @enum BLE_PHY_TYPE
#define BT_LINK_PREF_TX_PHY                         BLE_1M_UNCODED

//see @enum BLE_PHY_TYPE
#define BT_LINK_PREF_RX_PHY                         BLE_1M_UNCODED

// set to 1 use 500kbps, set to 0 use 125kbps
#define BT_DEFAULT_CODED_RATE                       0


/****************************other device configurations *************************************/
/*char * would be replace by a random value.*/
#define BLE_DFT_PUBLIC_ADDRESS                      "72:6D:*:*:*:*"

#define BT_LINK_FREE_IDLE_TIME                      0

#define BT_MAX_BONDED_DEVICE_NUM                    1


#define BLE_APP_CONFIG                                          \
{                                                               \
    .gap_cfg        =                                           \
    {                                                           \
        .multi_role_support     = 0,                            \
        .device_appearance      = GAP_GEN_APPEARANCE_VALUE(GAP_APPEARANCE_UNKNOW, GAP_APPEARANCE_UNKNOW), \
    },                                                          \
    .link_cfg       =                                           \
    {                                                           \
        .min_conn_intv          = BT_SLAVE_CONN_PREF_MIN_INTV,  \
        .max_conn_intv          = BT_SLAVE_CONN_PREF_MAX_INTV,  \
        .slave_latency          = BT_SLAVE_CONN_LATENCY,        \
        .conn_timeout           = BT_SLAVE_CONN_TIMEOUT,        \
        .pref_tx_phy            = BT_LINK_PREF_TX_PHY,          \
        .pref_rx_phy            = BT_LINK_PREF_RX_PHY,          \
        .max_idle_time          = BT_LINK_FREE_IDLE_TIME,       \
        .dft_coded_tx_phy       = BT_DEFAULT_CODED_RATE,        \
    },                                                          \
}



#endif

