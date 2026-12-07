/**
 *****************************************************************************
 * @file     ble_scan_api.h
 * @brief    -
 * @author   yupingtan
 * @version  V1.0
 * @date     2019-7-1
 *****************************************************************************
 * @attention
 *
 *         Copyright (C) Cmsemicon 2019-2023, all rights reserved
 *****************************************************************************/

#ifndef _BLE_SCAN_API_H_
#define _BLE_SCAN_API_H_

#ifdef __cplusplus
extern "C" {
#endif

/* 4x0.625ms, 2.5ms*/
#define LE_SCAN_INTVL_MIN               4

/* 10.24s*/
#define LE_SCAN_INTVL_MAX               0x4000

enum BLE_SCAN_DUPLICATE_TYPE
{
    LE_SCAN_DUPLICATE_DISABLE   = 0,
    LE_SCAN_DUPLICATE_ENABLE    = 1
};

enum BLE_SCAN_TYPE
{
    /*Passive Scanning. No scanning PDUs shall be sent*/
    LE_PASSIVE_SCAN             = 0,

	/*Active scanning. Scanning PDUs may be sent.*/
    LE_ACTIVE_SCAN              = 1,

	LE_RESERVED_SCAN
};

enum BLE_SCAN_FILTER_TYPE
{
    /*Accept all advertising packets except directed advertising packets not
    addressed to this device (default).*/
    LE_SCAN_ACCEPT_ALL          = 0,

    /*Accept only advertising packets from devices where the advertiser's
    address is in the White List. Directed advertising packets which are not
    addressed to this device shall be ignored.*/
    LE_SCAN_FILTER_TYPE1        = 1,

    /*Accept all advertising packets except directed advertising packets
    where the initiator's identity address does not address this device.
    Note: Directed advertising packets where the initiator's address is a
    resolvable private address that cannot be resolved are also accepted.*/
    LE_SCAN_FILTER_TYPE2        = 2,

    /*Accept all advertising packets except:
    . advertising packets where the advertiser's identity address is not in the White List; and
    . directed advertising packets where the initiator's identity address does not address this device
    Note: Directed advertising packets where the initiator's address is a
    resolvable private address that cannot be resolved are also accepted.*/
    LE_SCAN_FILTER_TYPE3        = 3,
};

enum BLE_SCAN_PHYS_TYPE
{
    LE_1M_UNCODED_PHY           = 1,
    LE_1M_CODED_PHY             = 4,
};

typedef struct
{
    /*see @enum BLE_SCAN_TYPE */
    u_int8              scan_type;

    /*see @enum BLE_ADDR_TYPE*/
    u_int8              own_addr_type;

    /*see @enum BLE_SCAN_FILTER_TYPE*/
    u_int8              scan_filter;

    /*see @enum enum BLE_SCAN_PHYS_TYPE*/
    u_int8              scan_phys;

    /*see @enum BLE_SCAN_DUPLICATE_TYPE */
    u_int8              dup_type;

    /*range: 0x04~0x4000(2.5ms~10240ms)*/
    u_int16             scan_intvl;

    /*range: 0x04~0x4000, and less than or equal to scan_intvl*/
    u_int16             scan_win;

    /*unit: 10ms, 0, scan continuosly; 0x1~0xFFFF, scan duration.*/
    u_int16             scan_duration;

    /*unit: 1.28s, 0, periodic scan disabled; 0x01~0xFFFF, periodic scan interval.
      note, the scan_duration should not set to 0 when user wants to use this function*/
    u_int16             scan_period;              
}ble_scan_req_t;

typedef struct
{
    u_int8             *adv_data;
    u_int8              adv_data_len;
    u_int8              adv_type;
    u_int8              primary_phy;
    u_int8              second_phy;
    s_int8              rssi;
    u_int8              addr_type;
    bt_addr_t           address;
}ble_scan_result_t;

/**
 **************************************************************************************
 * @brief  The function ble_start_scan is used to start scanning. It would use extended
 *           scanning if the local controller support this feature, or else would use
 *            legacy scanning only on 1M uncoded PHY.
 *
 * @param  scan_req, a pointer to structure ble_scan_req_t, can not be set to NULL.
 *
 * @return see enum BT_API_ERROR_CODES.
 *************************************************************************************
 */
u_int8  ble_start_scan(ble_scan_req_t * scan_req);

/**
 **************************************************************************************
 * @brief  The function ble_stop_scan is used to stop scanning.
 *
 * @return see enum BT_API_ERROR_CODES.
 *************************************************************************************
 */
u_int8  ble_stop_scan(void);

/**
 **************************************************************************************
 * @brief  The function ble_set_scan_channel is used to set a fix channel to 
 *              perform scanning. Note that this API should be called before start scanning.
 *
 * @param  ch_idx,  should be 37(2402M), 38(2426M) or 39(2480M) 
 *
 * @return see enum BT_API_ERROR_CODES.
 *************************************************************************************
 */
u_int8  ble_set_scan_channel(u_int8 ch_idx);


/**
 **************************************************************************************
 * @brief  ble_get_scan_state is used to get scanning state from internal host stack.
 *
 * @return 0, idle.
           1, starting
           2, started.
           3, stopping.
 *************************************************************************************
 */
u_int8 ble_get_scan_state(void);

#ifdef __cplusplus
}
#endif

#endif
