 /**
 *****************************************************************************
 * @file     bt_adv_api.h
 * @brief    -
 * @author   yupingtan
 * @version  V1.0
 * @date     2019-7-1
 *****************************************************************************
 * @attention
 *
 *         Copyright (C) Cmsemicon 2019-2023, all rights reserved
*****************************************************************************/


#ifndef _BT_ADV_API_H_
#define _BT_ADV_API_H_

#ifdef __cplusplus
extern "C" {
#endif

#define ALL_ADV_PRIMARY_CHN             0x07

#define MAX_LEGACY_ADV_DATA_LEN         31

#define ADV_UNLIMITED                   0

//GAP AD type from Generic Access Profile
enum GAP_AD_TYPE_VALUE
{
    ADTYPE_FLAGS                        = 0x01,     //Discovery Mode: @ref GAP_ADTYPE_FLAGS_MODES
    ADTYPE_16BIT_MORE                   = 0x02,     //Service: More 16-bit UUIDs available
    ADTYPE_16BIT_COMPLETE               = 0x03,     //Service: Complete list of 16-bit UUIDs
    ADTYPE_32BIT_MORE                   = 0x04,     //Service: More 32-bit UUIDs available
    ADTYPE_32BIT_COMPLETE               = 0x05,     //Service: Complete list of 32-bit UUIDs
    ADTYPE_128BIT_MORE                  = 0x06,     //Service: More 128-bit UUIDs available
    ADTYPE_128BIT_COMPLETE              = 0x07,     //Service: Complete list of 128-bit UUIDs
    ADTYPE_LOCAL_NAME_SHORT             = 0x08,     //Shortened local name
    ADTYPE_LOCAL_NAME_COMPLETE          = 0x09,     //Complete local name
    ADTYPE_POWER_LEVEL                  = 0x0A,     //TX Power Level: 0xXX: -127 to +127 dBm
    ADTYPE_OOB_CLASS_OF_DEVICE          = 0x0D,     //Simple Pairing OOB Tag: Class of device (3 octets)
    ADTYPE_OOB_SIMPLE_PAIRING_HASHC     = 0x0E,     //Simple Pairing OOB Tag: Simple Pairing Hash C (16 octets)
    ADTYPE_OOB_SIMPLE_PAIRING_RANDR     = 0x0F,     //Simple Pairing OOB Tag: Simple Pairing Randomizer R (16 octets)
    ADTYPE_SM_TK                        = 0x10,     //Security Manager TK Value
    ADTYPE_SM_OOB_FLAG                  = 0x11,     //Secutiry Manager OOB Flags
    ADTYPE_SLAVE_CONN_INTERVAL_RANGE    = 0x12,     //Min and Max values of the connection interval (2 octets Min, 2 octets Max) (0xFFFF indicates no conn interval min or max)
    ADTYPE_SIGNED_DATA                  = 0x13,     //Signed Data field
    ADTYPE_SERVICES_LIST_16BIT          = 0x14,     //Service Solicitation: list of 16-bit Service UUIDs
    ADTYPE_SERVICES_LIST_128BIT         = 0x15,     //Service Solicitation: list of 128-bit Service UUIDs
    ADTYPE_SERVICE_DATA                 = 0x16,     //Service Data
    ADTYPE_PUBLIC_TARGET_ADDRESS        = 0x17,     //Public Target Address
    ADTYPE_RANDOM_TARGET_ADDRESS        = 0x18,     //Random Target Address
    ADTYPE_APPEARANCE                   = 0x19,     //Appearance
    ADTYPE_ADVERTISING_INTERVAL         = 0x1A,	    //Advertising Interval
    ADTYPE_LE_BLUETOOTH_DEVICE_ADDRESS  = 0x1B,     //LE Bluetooth Device Address
    ADTYPE_LE_ROLE                      = 0x1C,     //LE Role
    ADTYPE_SIMPLE_PAIRING_HASH_C256     = 0x1D,     //
    ADTYPE_SIMPLE_PAIRING_RANDOMIZER    = 0x1E,     //
    ADTYPE_32BIT_SERVICE_SOLICITATION   = 0x1F,     //list of 32-bit Service Solicitation UUID
    ADTYPE_32BIT_SERVICE_DATA           = 0x20,     //service data 32-bit UUID
    ADTYPE_128BIT_SERVICE_DATA          = 0x21,
    ADTYPE_LE_SC_COMFIRMATION_VALUE     = 0x22,     //LE secure connections confirmation value
    ADTYPE_LE_SC_RANDOM_VALUE           = 0x23,
    ADTYPE_URI                          = 0x24,
    ADTYPE_INDOOR_POSITIONING           = 0x25,
    ADTYPE_TRANSPORT_DISCOVERY_DATA     = 0x26,
    ADTYPE_LE_SUPPORTED_FEATURES        = 0x27,
    ADTYPE_CHN_MAP_UPDATE_IND           = 0x28,
    ADTYPE_PB_ADV                       = 0x29,
    ADTYPE_MESH_MESSAGE                 = 0x2A,
    ADTYPE_MESH_BEACON                  = 0x2B,
    ADTYPE_3D_INFORMATION_DATA          = 0x3D,
    ADTYPE_MANUFACTURER_SPECIFIC        = 0xFF    //!< Manufacturer Specific Data: first 2 octets contain the Company Identifier Code followed by the additional manufacturer specific data
};


enum BLE_ADV_TYPE
{
    /*connectable and scanable adv*/
	ADV_IND                 = 0x00,

    /*connectable high duty cycle directed adv*/
	ADV_DIRECT_HIGH_IND     = 0x01,

    /*scanable undirected adv*/
	ADV_SCAN_IND            = 0x02,

    /*Non connectable undirected adv*/
	ADV_NONCONN_IND         = 0x03,

    /*Connectable low duty cycle directed adv*/
	ADV_DIRECT_LOW_IND      = 0x04,

	/*scan response*/
	ADV_SCAN_RSP			= 0x04,

    ADV_RESERVED_TYPE
};

/*advertising PHY types, used for extended advertising*/
enum BLE_ADV_PHY_TYPE
{
    /*used for primary and secondary advertising*/
    BLE_ADV_1M_PHY          = 1,

    /*used for secondary advertising only*/
    BLE_ADV_2M_PHY          = 2,

    /*used for primary and secondary advertising*/
    BLE_ADV_1M_CODED_PHY    = 3,
};

enum BLE_ADV_FILTER_TYPE
{
    /*Process scan and connection requests from all devices (i.e., the White List
    is not in use) (default).*/
    ADV_ACCEPT_ALL          = 0,

    /*Process connection requests from all devices and only scan requests from
    devices that are in the White List.*/
    ADV_FILTER_TYPE1        = 1,

    /*Process scan requests from all devices and only connection requests from
    devices that are in the White List.*/
    ADV_FILTER_TYPE2        = 2,

    /*Process scan and connection requests only from devices in the White List.*/
    ADV_FILTER_TYPE3        = 3,

    ADV_RESERVED_FILTER_TYPE
};

///Advertising event properties masks
enum BLE_EXTEND_ADV_PROPERTIES
{
    /*Connectable advertising*/
    ADV_CON                 = 0x01,
    
    /*Scannable advertising, it is mutually exclusive with ADV_CON*/
    ADV_SCAN                = 0x02,

    /*Directed advertising*/
    ADV_DIRECT              = 0x04,

    /*High Duty Cycle Directed Connectable advertising*/
    ADV_HIGH_DUTY           = 0x08,

    ADV_LEGACY              = 0x10,

    /*Omit advertiser's address from all PDUs ("anonymous advertising")*/
    ADV_ANONYMOUS           = 0x20,

    /*Include TxPower in the extended header of the advertising PDU*/
    ADV_TX_PWR              = 0x40,
};

enum BLE_ADV_ENABLE_ENUMERATION
{
    /*disable advertising*/
    DISABLE_ADV             = 0,

    /*enable advertising*/
    ENABLE_ADV              = 1
};
    

typedef struct
{
    /*advertising filter type, see enum BLE_ADV_FILTER_TYPE*/
    u_int8                  filter;

    /*advertising type, see enum BLE_ADV_TYPE*/
    u_int8                  adv_type;

    /*local address type, see enum BLE_ADDR_TYPE defined in bt_stack_api.h*/
    u_int8                  addr_type;

    /*peer address type, see enum BLE_ADDR_TYPE defined in bt_stack_api.h, 
    if adv_type was set to ADV_DIRECT_HIGH_IND or ADV_DIRECT_LOW_IND this parameter would be used*/
    u_int8                  peer_addr_type;

    /*advertising channel map, bit0:37, bit1: 38, bit2:39, other bits would be ignored.*/
    u_int8                  ch_map;

    /*peer address.*/
    bt_addr_t               peer_addr;
    
    /*advertising interval, RANGE:0x0020~0x4000, unit:0.625ms*/
    u_int16                 interval;

    /*The number of significant octets in the Advertising_Data*/
    u_int8                  adv_data_len;
    u_int8                  adv_data[31];
    
    u_int8                  scan_rsp_data_len;
    u_int8                  scan_rsp_data[31];

    /*The scan_notify_enable parameter indicates whether the
    stack shall send notifications upon the receipt of a scan request PDU.*/
    u_int8                  scan_notify_enable;
}ble_adv_param_t;


typedef struct
{
    /*specified by user, should be 0~0xEF*/
    u_int8                  adv_handle;
    
    /*advertising filter type, see @enum BLE_ADV_FILTER_TYPE*/
	u_int8                  filter;

    /*primary advertising phy, see @enum BLE_ADV_PHY_TYPE*/
    u_int8                  primary_phy;

    /*primary advertising channel map, bit0:37, bit1: 38, bit2:39, other bits would be ignored.*/
    u_int8                  ch_map;

    /*secondary advertising phy, see @enum BLE_ADV_PHY_TYPE*/
    u_int8                  secondary_phy;

    /*local address type, see enum BLE_ADDR_TYPE defined in ble_stack_api.h*/
    u_int8                  addr_type;

    /*peer address type, if adv_type was set to ADV_DIRECT_HIGH_IND or ADV_DIRECT_LOW_IND
    this parameter would be used*/
    u_int8                  peer_addr_type;

    /*peer address.*/
    bt_addr_t               peer_addr;

    /*local random address*/
    bt_addr_t               random_addr;

    /*advertising properties, see enum BLE_EXTEND_ADV_PROPERTIES*/
    u_int16                 adv_prop;

    /*advertising interval, RANGE:0x0020~0xFFFFFF, interval*0.625ms*/
	u_int32                 interval;

    /*The number of significant octets in the Advertising_Data*/
    u_int8                  adv_data_len;
    u_int8                  adv_data[251];

    /*The scan_notify_enable parameter indicates whether the
    stack shall send notifications upon the receipt of a scan request PDU.*/
    u_int8                  scan_notify_enable;
}ble_extend_adv_param_t;


typedef struct
{
    /*the advertising set handle*/
    u_int8      adv_handle;

    u_int8      scanner_addr_type;
    bt_addr_t   scanner_addr;
}ble_scanner_info_t;


/**
 **************************************************************************************
 * @brief  ble_generate_adv_data is a helper API to construct legacy advertising data.
 *           And it will automatically append device name and appearance which configured
 *           in file ble_app_config.h.
 *
 * @param  adv_buffer, the buffer used to store the constructed advertising data.
 *
 * @param  adv_type, see enum BLE_ADV_TYPE.
 * 
 * @param  uuid_list, an array of 16-bit service UUID.
 * 
 * @param  uuid_num, the number of 16-bit UUID in UUID array.
 *
 * @return 0 indicates generate failed or else indicates the length of the advertising data.
 *************************************************************************************
 */
u_int8  ble_generate_adv_data(u_int8* adv_buffer,       u_int8 adv_type, u_int16* uuid_list, u_int8 uuid_num);


/**
 **************************************************************************************
 * @brief  ble_set_advertising_parameter is used to set advertising parameters.
 *
 * @param  adv, see structure ble_adv_param_t
 *
 * @return BT_ERR_SUCCESS indicates set advertising parameters successfully.
 *         BT_ERR_NULL_POINTER indicates parameter adv is NULL.
 *         BT_ERR_INVALID_PARAM indicates at least one of member in adv was invalid. 
 *************************************************************************************
 */
u_int8  ble_set_advertising_parameter(ble_adv_param_t *adv);

/**
 **************************************************************************************
 * @brief  ble_enable_advertising is used to start/stop advertising, 
            ble_set_advertising_parameter should be called first before this API
 *          be called.
 *
 * @param  enable, see enum BLE_ADV_ENABLE_ENUMERATION.
 *
 * @return BT_ERR_SUCCESS indicates set advertising parameters successfully.
 *         BT_ERR_NULL_POINTER indicates parameter adv is NULL.
 *         BT_ERR_INVALID_PARAM indicates at least one of member in adv was invalid. 
 *************************************************************************************
 */
u_int8  ble_enable_advertising(u_int8 enable);

/**
 **************************************************************************************
 * @brief  ble_update_adv_data is used to update advertising data and no need to stop
 *            advertising before this API be called.
 *
 * @param  data_len, the actual data's length, the maximum length is 31.
 *
 * @param  adv_data, advertising data.
 *
 * @return see @enum BT_API_ERROR_CODES
 *************************************************************************************
 */
u_int8  ble_update_adv_data(u_int8 data_len, u_int8* adv_data);

/**
 **************************************************************************************
 * @brief  ble_update_scan_response_data is used to update advertising response data 
 *            and no need to stop advertising before this API be called.
 *
 * @param  data_len, the actual data's length, the maximum length is 31.
 *
 * @param  rsp_data, a pointer to advertising response data.
 *
 * @return see @enum BT_API_ERROR_CODES
 *************************************************************************************
 */
u_int8  ble_update_scan_response_data(u_int8 data_len, u_int8* rsp_data);

/**
 **************************************************************************************
 * @brief  ble_set_extend_advertising_parameter is used to set parameters of
 *                   one of extend advertising set.
 *
 * @param  param, see @ble_extend_adv_param_t
 *
 * @return see @enum BT_API_ERROR_CODES
 *************************************************************************************
 */
u_int8  ble_set_extend_advertising_parameter(ble_extend_adv_param_t *param);

/**
 **************************************************************************************
 * @brief  ble_enable_extend_advertising is used to enable/disable someone extend
 *                      advertising set.
 *
 * @param  adv_handle, advertising set handle.
 *
 * @param  enable,  enable\disable.
 *
 * @param  max_adv_times, maximum advertising times before stopped.
 *
 * @return see @enum BT_API_ERROR_CODES
 *************************************************************************************
 */
u_int8  ble_enable_extend_advertising(u_int8 adv_handle, u_int8 enable, u_int8 max_adv_times);

/**
 **************************************************************************************
 * @brief  ble_enable_adv_frame_report is used to enable/disable adv frame report function.
 *             When this report function enabled, stack would send a msg which named 
 *             BLE_ADV_FRAME_END_MSG to upper layer.
 *
 * @param  enable,  1: enable, 0: disable
 *
 * @return see @enum BT_API_ERROR_CODES
 *************************************************************************************
 */
u_int8  ble_enable_adv_frame_report(u_int8 enable);


/**
 **************************************************************************************
 * @brief  ble_get_adv_state is used to get advertising state from internal host stack.
 *
 * @return 0, ADV parameters not set.
           1, ADV parameters have been set.
           2, ADV is starting.
           3, ADV was started.
           4, ADV is stopping.
           
 *************************************************************************************
 */
u_int8 ble_get_adv_state(void);


#ifdef __cplusplus
};
#endif

#endif

