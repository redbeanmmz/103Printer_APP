/**
 *****************************************************************************
 * @file     bt_msg.h
 * @brief    -
 * @author   yupingtan
 * @version  V1.0
 * @date     2019-7-1
 *****************************************************************************
 * @attention
 *
 *         Copyright (C) Cmsemicon 2019-2023, all rights reserved
 *****************************************************************************/

#ifndef __BT_MSG_H__
#define __BT_MSG_H__


enum
{
    //api layer msg to bt stack task
    BLE_STACK_SETUP_REQ = 0x0001,
    BLE_ADD_SERVICE_REQ,
    BLE_SET_ADV_PARAM_REQ,
    BLE_START_ADV_REQ,
    BLE_SEND_NOTIFY_REQ,
    BLE_SEND_INDICATE_REQ,

    BLE_START_SCAN_REQ,
    BLE_STOP_SCAN_REQ,
    BLE_CONNECT_REQ,
    BLE_DISCOVER_SERVICE_REQ,
    BLE_READ_ATT_VALUE_REQ,
    BLE_WRITE_ATT_VALUE_REQ,
    BLE_WRITE_DESC_VALUE_REQ,

/***************************** bt stack msg to external***************************************/

    /**************************************************************************
     * BLE_STACK_SETUP_COMPLETE_MSG
     * this message would be sent when BLE host stack initialized completely. 
     * param1: status of host init.
     * param2: useless, should be ignored.
     * param3: useless, should be ignored.
     **************************************************************************/
    BLE_STACK_SETUP_COMPLETE_MSG = 0x1000,

    /**************************************************************************
     * BLE_ADVERTISING_IND_MSG
     * this message would be sent at two conditions: 1, user called ble_set_advertising_parameter
     *   but failed. 2, user called ble_enable_advertising to enable/disable advertising.
     * param1: CMD opcode
     * param2: hci status code.
     * param3: 0, advertising disabled; 1, advertising enabled.
     **************************************************************************/    
    BLE_ADVERTISING_IND_MSG,

    /**************************************************************************
     * BLE_SCAN_STATUS_IND_MSG
     * this message would be sent when user called start/stop scanning.
     * param1: 0, scanning disabled or disable failed depends hci status.
     *         1, scanning enabled or enable failed depends hci status.
     * param2: hci status code.
     * param3: useless, should be ignored.
     **************************************************************************/ 
    BLE_SCAN_STATUS_IND_MSG,

    /**************************************************************************
     * BLE_SCAN_RESULT_IND_MSG
     * this message would be sent when advertising packet received at each time.
     * param1: useless, should be ignored.
     * param2: a pointer to an variable of ble_scan_result_t
     * param3: useless, should be ignored.
     **************************************************************************/
    BLE_SCAN_RESULT_IND_MSG,

    /**************************************************************************
     * BLE_CONNECT_IND_MSG
     * this is a connection complete message.
     * param1: hci status.
     * param2: a pointer to an variable of ble_conn_result_t
     * param3: useless, should be ignored.
     **************************************************************************/
    BLE_CONNECT_IND_MSG,

    /**************************************************************************
     * BLE_MTU_EXCHANGE_IND_MSG
     * this is the MTU exchanged message for specified connection.
     * param1: link handle.
     * param2: tx mtu for the connetion.
     * param3: useless, should be ignored.
     **************************************************************************/    
    BLE_MTU_EXCHANGE_IND_MSG,

    /**************************************************************************
     * BLE_DISCONNECT_IND_MSG
     * this is the disconnection complete message for specified connection.
     * param1: link handle.
     * param2: disconnection reason.
     * param3: an pointer to an variable of ble_conn_result_t.
     **************************************************************************/
    BLE_DISCONNECT_IND_MSG,
    
    /**************************************************************************
     * BLE_CONN_PARAM_UPDATED_IND_MSG
     * this is a connection parameters updated indication message.
     * param1: supervision timeout for this connection.
     * param2: an pointer to an variable of ble_conn_result_t.
     * param3: useless, should be ignored.
     **************************************************************************/
    BLE_CONN_PARAM_UPDATED_IND_MSG,
    
    /**************************************************************************
     * BLE_LINK_ENCRYPTION_IND_MSG
     * this is a link encryption indication message.
     * param1: link handle.
     * param2: useless, should be ignored.
     * param3: useless, should be ignored.
     **************************************************************************/
    BLE_LINK_ENCRYPTION_IND_MSG,

    /**************************************************************************
     * BLE_REMOTE_USED_FEATURE_IND_MSG
     * this message is sent when host has gotten peer's LE features.
     * param1: useless, should be ignored.
     * param2: a pointer to ble_conn_result_t.
     * param3: useless, should be ignored.
     **************************************************************************/    
    BLE_REMOTE_USED_FEATURE_IND_MSG,

    /**************************************************************************
     * BLE_PHY_UPDATED_IND_MSG
     * this is a PHY updated indication message.
     * param1: link handle.
     * param2: tx PHY now used.
     * param3: rx PHY now used.
     **************************************************************************/
    BLE_PHY_UPDATED_IND_MSG,

    /**************************************************************************
     * BLE_SMP_PASSKEY_DISPLAY_MSG
     * this is a passkey display request message.
     * param1: link handle.
     * param2: 6-digital passkey.
     * param3: useless, should be ignored.
     **************************************************************************/
    BLE_SMP_PASSKEY_DISPLAY_MSG,

    /**************************************************************************
     * BLE_SMP_PASSKEY_CONFIRM_MSG
     * this is a passkey confirm request message.
     * param1: link handle.
     * param2: 6-digital passkey.
     * param3: useless, should be ignored.
     **************************************************************************/
    BLE_SMP_PASSKEY_CONFIRM_MSG,
    
    /**************************************************************************
     * BLE_SMP_PASSKEY_INPUT_MSG
     * this is a passkey input request message.
     * param1: link handle.
     * param2: useless, should be ignored.
     * param3: useless, should be ignored.
     **************************************************************************/
    BLE_SMP_PASSKEY_INPUT_MSG,

    /**************************************************************************
     * BLE_SMP_PAIR_RESULT_MSG
     * this is a pairing result indication message.
     * param1: link handle.
     * param2: pairing result, see @enum BLE_SMP_ERROR_CODES.
     * param3: useless, should be ignored.
     **************************************************************************/
    BLE_SMP_PAIR_RESULT_MSG,

    /**************************************************************************
     * BLE_SERVICE_DISCOVERED_MSG
     * this is the service discovered indication message.
     * param1: link handle.
     * param2: a pointer to an array of ble_service_t.
     * param3: the number of service discovered.
     **************************************************************************/
    BLE_SERVICE_DISCOVERED_MSG,

    /**************************************************************************
     * BLE_READ_VALUE_COMPLETE_MSG
     * this is a reading complete message.
     * param1: link handle.
     * param2: a pointer to attribute's value.
     * param3: the length of the attribute's value.
     **************************************************************************/
    BLE_READ_VALUE_COMPLETE_MSG,

    /**************************************************************************
     * BLE_WRITE_VALUE_COMPLETE_MSG
     * this is a writting complete message.
     * param1: link handle.
     * param2: result of writting operation
     * param3: useless, should be ignored.
     **************************************************************************/
    BLE_WRITE_VALUE_COMPLETE_MSG,

    /**************************************************************************
     * BLE_DESCRIPTOR_DISCOVERED_MSG
     * this is a message for descriptor descovered of some Characteristic. 
     * param1: link handle.
     * param2: a pointer to a variable of ble_character_t whose descriptors were discovered.
     * param3: useless, should be ignored.
     **************************************************************************/
    BLE_DESCRIPTOR_DISCOVERED_MSG,

    /**************************************************************************
     * BLE_INCLUDE_SERVICE_DISCOVERED_MSG
     * this is a message for include service descovered. 
     * param1: link handle.
     * param2: a pointer to a variable of ble_include_service_t.
     * param3: useless, should be ignored.
     **************************************************************************/
    BLE_INCLUDE_SERVICE_DISCOVERED_MSG,

    /**************************************************************************
     * BLE_INDICATION_NOTIFICATION_MSG
     * this is a writting complete message.
     * param1: link handle.
     * param2: a pointer to value of indication/notification value, contains attribute's handle.
     * param3: the value's length of this indication/notification.
     **************************************************************************/
    BLE_INDICATION_NOTIFICATION_MSG,

    /**************************************************************************
     * BLE_GATT_ACCESS_NOTIFY_MSG
     * this is an indication message for an attribute's property GATT_FMT_WRITE_NOTIFY/
     *   GATT_FMT_READ_NOTIFY was set and whose value has been read/written.
     * param1: link handle.
     * param2: pointer to an variable of structure gatt_srv_notify_t.
     * param3: BIT0, 0, write notification; 1, read notification.
     *         BIT1~BIT31 reserved for furture.
     **************************************************************************/
    BLE_GATT_ACCESS_NOTIFY_MSG,

    /**************************************************************************
     * BLE_ADD_WHITE_LIST_STATUS_MSG
     * this is an indication message for hci CMD add device to white list.
     * param1: hci cmd opcode.
     * param2: hci cmd status.
     * param3: useless, should be ignored.
     **************************************************************************/
   	BLE_EDIT_WHITE_LIST_STATUS_MSG,

    
    BLE_BONDED_CONNECTION_IND_MSG,

    
    /**************************************************************************
     * BLE_STACK_CLOSE_COMPLETE_MSG
     * this message would be sent when BLE host stack shutdown completely. 
     * param1: useless, should be ignored.
     * param2: useless, should be ignored.
     * param3: useless, should be ignored.
     **************************************************************************/
    BLE_STACK_CLOSE_COMPLETE_MSG,

    /**************************************************************************
     * BLE_SCAN_REQ_NOTIFY_MSG
     * this message an indication message would be sent when an advertising set 
     *     received scan request.
     * param1: useless, should be ignored.
     * param2: a pointer to an variable of structure ble_scanner_info_t.
     * param3: useless, should be ignored.
     **************************************************************************/
    BLE_SCAN_REQ_NOTIFY_MSG,

    /**************************************************************************
     * BLE_LINK_KEY_MISSING_IND_MSG
     * this is an indication message would be sent when local work as master and 
     *      start encryption failed because peer's key was missing.
     * param1: link handle.
     * param2: useless, should be ignored.
     * param3: useless, should be ignored.
     **************************************************************************/
    BLE_LINK_KEY_MISSING_IND_MSG,

    /**************************************************************************
     * BLE_RF_TEST_RESULT_IND_MSG
     * this is an indication message would be sent post test end or failed to start
     *     rf tx/rx testing.
     * param1: status.
     * param2: number of packets.
     * param3: useless, should be ignored.
     **************************************************************************/
    BLE_RF_TEST_RESULT_IND_MSG,

    /**************************************************************************
     * BLE_INDICATION_CFM_MSG
     * this message would be sent when received indication confirmation packet.
     * param1: link handle.
     * param2: a pointer to gatt_srv_notify_t.
     * param3: useless, should be ignored.
     **************************************************************************/
    BLE_INDICATION_CFM_MSG,

    /**************************************************************************
     * BLE_ADV_FRAME_END_MSG
     * this message would be sent when each broadcast frame is end.
     * param1: useless, should be ignored.
     * param2: useless, should be ignored.
     * param3: useless, should be ignored.
     **************************************************************************/
    BLE_ADV_FRAME_END_MSG,

    /**************************************************************************
     * BLE_MALLOC_FAILED_IND_MSG
     * this message would be sent when memory allocation failed
     * param1: minimum ever free bytes remaining
     * param2: free bytes remaining.
     * param3: the caller who wants to allocate memory.
     **************************************************************************/
    BLE_MALLOC_FAILED_IND_MSG,

     /**************************************************************************
     * BLE_CONN_DATA_LENGTH_UPDATE_MSG
     * this is a connection data length updated indication message.
     * param1: link handle.
     * param2: tx parameter information, format as this:tx length(high 16bit) | tx time(low 16bit)
     * param3: rx parameter information, format as this:rx length(high 16bit) | rx time(low 16bit)
     **************************************************************************/
    BLE_CONN_DATA_LENGTH_UPDATE_MSG,
};

#endif
