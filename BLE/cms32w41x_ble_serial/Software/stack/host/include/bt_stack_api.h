 /**
 *****************************************************************************
 * @file     bt_stack_api.h
 * @brief    -
 * @author   yupingtan
 * @version  V1.0
 * @date     2019-7-1
 *****************************************************************************
 * @attention
 *
 *         Copyright (C) Cmsemicon 2019-2023, all rights reserved
*****************************************************************************/


#ifndef _BT_STACK_API_H_
#define _BT_STACK_API_H_

#ifdef __cplusplus
extern "C" {
#endif


#define CONNECTED                       1
#define DISCONNECTED                    0


#define BLE_IRK_SIZE                    16
#define BLE_CSRK_SIZE                   16
#define BLE_LINK_KEY_SIZE               16


enum BT_API_ERROR_CODES
{
    BT_ERR_SUCCESS                      = 0x00,
    BT_ERR_INVALID_PARAM                = 0x01,
    BT_ERR_BUSY_NOW                     = 0x02,
    BT_ERR_NULL_POINTER                 = 0x03,
    BT_ERR_LINK_DISCONNECTED            = 0x04,
    BT_ERR_PARAM_NOT_SET                = 0x05,
    BT_ERR_NO_RESOURCES                 = 0x06,
    BT_ERR_NOT_SUPPORT                  = 0x07,
    BT_ERR_OUT_OF_ORDER                 = 0x08,
    BT_ERR_AUTHENTICATE_FAILED          = 0x09,
    BT_ERR_INIT_FAILED                  = 0x0A,
    BT_ERR_HCI_READ_FAILED              = 0x0B,
    BT_ERR_HCI_WRITE_FAILED             = 0x0C,
    BT_ERR_INVALID_LENGTH               = 0x0D,
    BT_ERR_ALREADY_EXISTED              = 0x0E,
    BT_ERR_OUT_OF_MEMORY                = 0x0F,
    BT_ERR_INVALID_CHANNEL_ID           = 0x10,
    BT_ERR_NO_CREDITS_LEFT              = 0x11,
};

enum BLE_CONNECTION_ROLE
{
    LE_CONN_MASTER                      = 0,
        
    LE_CONN_SLAVE                       = 1,
};

enum BLE_ADDR_TYPE
{
    BLE_PUBLIC_ADDR                     = 0,

    BLE_RANDOM_ADDR                     = 1,

    /*Controller generates Resolvable Private Address based on the local 
    IRK from the resolving list. If the resolving list contains no matching 
    entry, use the public address.*/
    BLE_RESOLVABLE_ADDR_TYPE1           = 2,

    /*Controller generates Resolvable Private Address based on the local 
    IRK from the resolving list. If the resolving list contains no matching 
    entry, use the random address from LE_Set_Random_Address.*/
    BLE_RESOLVABLE_ADDR_TYPE2           = 3,

    BLE_RESERVED_ADDR_TYPE
};

enum BLE_DISCONNECTION_REASON
{
    BLE_CONN_TIMEOUT                    = 0x08,
    BLE_CONN_REMOTE_TERMINATED          = 0x13,
    BLE_CONN_LOCAL_TERMINATED           = 0x16,
    BLE_CONN_ESTABISH_FAIL              = 0x3e,
};

enum BT_LOG_LEVEL
{
    BT_LL_NONE      = 0,
    BT_LL_ERR       = 1,
    BT_LL_DBG       = 2,
    BT_LL_INFO      = 3,
};

enum BT_LOG_MODULE
{
    BT_LM_HCI       = 0x0001,
    BT_LM_GAP       = 0x0002,
    BT_LM_TIMER     = 0x0004,
    BT_LM_SMP       = 0x0008,
    BT_LM_GATT      = 0x0010,
    BT_LM_MESH      = 0x0020,
    BT_LM_L2CAP     = 0x0040,
    BT_LM_GENERIC   = 0x0080,
	BT_LM_ADAPTER	= 0x0100,
    BT_LM_ALL       = 0xFFFF,
};


typedef struct
{
    /*peer address used on this connection*/
    bt_addr_t           address;

     /*peer address type used on this connection, BLE_PUBLIC_ADDR or BLE_RANDOM_ADDR*/
    u_int8              addr_type;

    /*connection role, LE_CONN_MASTER or LE_CONN_SLAVE*/
    u_int8              role;

    /*latency of this connection*/
    u_int16             latency;

    /*connection interval.*/
    u_int16             interval;

    /*handle of this connection*/
    u_int16             link_handle;

    /*connection timeout*/
    u_int16             timeout;
}ble_conn_result_t;

typedef struct
{
    /*public or public indentity, static random indentity address*/
    bt_addr_t           address;

    /*peer address type, BLE_PUBLIC_ADDR or BLE_RANDOM_ADDR*/
    u_int8              addr_type;

    /* type of long term key.*/
    u_int8              key_type;

    /*the significant Octets of long term key. */
    u_int8              key_size;
    u_int8              flag;

    /*following fields were used to authenticate the link,  
      generate or resolve resolvable private address and authenticate writting operation.*/
    u_int16             ediv;
    u_int32             sign_counter;
    u_int8              rand[8];
    u_int8              ltk[BLE_LINK_KEY_SIZE];
    u_int8              peer_csrk[BLE_CSRK_SIZE];
    u_int8              peer_irk[BLE_IRK_SIZE];
}ble_device_entry_t;


//these info should be stored.
typedef struct
{
    /*local IRK*/
    u_int8              irk[BLE_IRK_SIZE];

    /*local CSRK*/
    u_int8              csrk[BLE_CSRK_SIZE];

    /*local public address.*/
    bt_addr_t           public_address;

    /*local static random address*/
    bt_addr_t           random_addr;

    /*local device name, would be used in adv and device name characteristic in GAP service*/
    char                device_name[BLE_DEVICE_NAME_MAX_LENGTH];
}ble_stack_info_t;

typedef void (*ble_sys_notify_func_t)(void);

typedef void (*ble_main_msg_handler_t)(u_int16 msg_id, u_int16 param1, u_int32 param2, u_int32 param3);

typedef void (*ble_stack_err_handler_t)(u_int16 param1, u_int32 param2, u_int32 param3);

/**
 **************************************************************************************
 * @brief  ble_stack_heap_init is used to setup heap for host stack.
 *
 * @param  buff, the buffer address to be used as heap base. 
 *
 * @param  size, the size of the memory block.
 *
 * @return see @enum BT_API_ERROR_CODES
 *************************************************************************************
 */
u_int8 ble_stack_heap_init(u_int8* buff, u_int32 size);

/**
 **************************************************************************************
 * @brief  ble_register_ext_msg_handler is used to register an external msg process 
 *               handler to host stack.
 *
 * @param  handler, the handler to be set to host stack.
 *
 * @return none
 *************************************************************************************
 */
void   ble_register_ext_msg_handler(ble_main_msg_handler_t handler);

void   ble_register_err_msg_handler(ble_stack_err_handler_t handler);

/**
 **************************************************************************************
 * @brief  ble_stack_init is used to setup host stack, and post setup complete, host
 *               stack would send message BLE_STACK_SETUP_COMPLETE_MSG to upper layer,
 *               and this message should be proceessed in external message handler 
 *               that registered into host stack.
 *
 * @param  stack_info, those basic stack information to setup host stack, and it loads
 *               from NVRAM generally.
 *
 * @param  devs_info, the data of those bonded devices' information.
 * 
 * @param  devs_num, the number of bonded devices.
 *
 * @param  request_sch, the callback function for host stack, whenever host stack requests
 *                 CPU, the callback function would be called.
 *
 * @return see @enum BT_API_ERROR_CODES
 *************************************************************************************
 */
u_int8  ble_stack_init(ble_stack_info_t *stack_info, ble_device_entry_t* devs_info, u_int8 devs_num, ble_sys_notify_func_t request_sch);

/**
 **************************************************************************************
 * @brief  ble_stack_deinit is used to close host stack, and post that complete, host
 *               stack would send message BLE_STACK_CLOSE_COMPLETE_MSG to upper layer.
 *
 * @return see @enum BT_API_ERROR_CODES
 *************************************************************************************
 */
u_int8  ble_stack_deinit(void);


/**
 **************************************************************************************
 * @brief  ble_set_random_address is used to set a random address for stack.
 *
 * @param  addr, a pointer to the random address.
 *
 * @return none
 *************************************************************************************
 */
void    ble_set_random_address(bt_addr_t *addr);

/**
 **************************************************************************************
 * @brief  ble_get_local_address is used to get local address which used by specified link.
 *
 * @param  link_handle, the handle of the ACL link between centeral and peripheral.
 *
 * @param  addr, a pointer to a bt_addr_t variable to receive BT address.
 *
 * @return none
 *************************************************************************************
 */
void    ble_get_local_address(u_int16 link_handle, bt_addr_t* addr);

/**
 **************************************************************************************
 * @brief  ble_stack_msg_handler is used to process inner msg of host stack, this API
 *                 would be called in event schduler.
 *
 * @return see @enum BT_API_ERROR_CODES
 *************************************************************************************
 */
u_int8  ble_stack_msg_handler(void);

/**
 **************************************************************************************
 * @brief  ble_update_conn_data_length is used to update packet data length on LL between
 *                      central and peripheral.
 *
 * @param  link_handle, the handle of the ACL link between centeral and peripheral.
 *
 * @param  length, the new LL data packet length to be set.
 *
 * @return see @enum BT_API_ERROR_CODES
 *************************************************************************************
 */
u_int8  ble_update_conn_data_length(u_int16 link_handle, u_int8 length);

/**
 **************************************************************************************
 * @brief  ble_update_conn_phy is used to change tx\rx PHY on LL layer between
 *                      central and peripheral.
 *
 * @param  link_handle, the handle of the ACL link between centeral and peripheral.
 *
 * @param  tx_phy, see @enum BLE_PHY_TYPE
 *
 * @param  rx_phy, see @enum BLE_PHY_TYPE
 *
 * @return see @enum BT_API_ERROR_CODES
 *************************************************************************************
 */
u_int8  ble_update_conn_phy(u_int16 link_handle, u_int8 tx_phy, u_int8 rx_phy);

/**
 **************************************************************************************
 * @brief  ble_update_conn_parameters is used to update link parameters on LL layer between
 *                      central and peripheral, just like interval, latency and time out.
 *
 * @param  link_handle, the handle of the ACL link between centeral and peripheral.
 *
 * @param  intvl_min, minimum connection interval
 *
 * @param  intvl_max, maximum connection interval
 *
 * @param  latency, slave latency.
 *
 * @param  timeout, new supervision timeout value.
 *
 * @return see @enum BT_API_ERROR_CODES
 *************************************************************************************
 */
u_int8  ble_update_conn_parameters(u_int16 link_handle, u_int16 intvl_min, u_int16 intvl_max, u_int16 latency, u_int16 timeout);

/**
 **************************************************************************************
 * @brief  ble_disconnect_link is used to disconnect the link between centeral and peripheral.
 *
 * @param  link_handle, the handle of the ACL link between centeral and peripheral.
 *
 * @return see @enum BT_API_ERROR_CODES
 *************************************************************************************
 */
u_int8  ble_disconnect_link(u_int16 link_handle);

/**
 **************************************************************************************
 * @brief  bt_log_module_init is used to configure log output level and module for host stack.
 *
 * @param  level, see @enum BT_LOG_LEVEL
 *
 * @param  module, see @enum BT_LOG_MODULE
 *
 * @return none
 *************************************************************************************
 */
void 	bt_log_module_init(u_int8 level, u_int16 module);

/**
 **************************************************************************************
 * @brief  ble_get_dft_channel_mtu is used to get MTU at default ATT channel.
 *
 * @param  link_handle, the handle of the ACL link between centeral and peripheral.
 *
 * @return default ATT channel's MTU of the specified link.
 *************************************************************************************
 */
u_int16 ble_get_dft_channel_mtu(u_int16 link_handle);

/**
 **************************************************************************************
 * @brief  ble_create_credit_channel is used to create a LE base credit l2cap channel
 *                      on the specified ACL link.
 *
 * @param  link_handle, the handle of the ACL link between centeral and peripheral.
 *
 * @return see @enum BT_API_ERROR_CODES.
 *************************************************************************************
 */
u_int8  ble_create_credit_channel(u_int16 link_handle, u_int16 rx_mtu);

/**
 **************************************************************************************
 * @brief  ble_send_l2cap_data is used to send data over credit based channel.
 *
 * @param  local_cid, id of the credit based channel.
 *
 * @return see @enum BT_API_ERROR_CODES
 *************************************************************************************
 */
u_int8  ble_send_l2cap_data(u_int8 local_cid, u_int8* data, u_int16 data_len);

/**
 **************************************************************************************
 * @brief  ble_register_l2cap_data_handler is used to register a callback function to
 *               stack. 
 *
 * @param  cb, callback function.
 *                   data,        pointer to l2cap header which known as CID.
 *                   link_handle, ACL link handle.
 *                   data_len,    packet length of this PDU including l2cap header.
 *
 * @return none.
 *************************************************************************************
 */
void 	ble_register_l2cap_data_handler(void(*cb)(u_int8* data, u_int16 link_handle, u_int16 data_len));

/**
 **************************************************************************************
 * @brief  ble_register_hci_event_handler is used to register a callback function to
 *               stack to receive hci events.
 *
 * @param  cb, callback function.
 *                   pdu,     pointer to hci event code.
 *                   length,  was the length of the whole event packet.
 *
 * @return none.
 *************************************************************************************
 */
void 	ble_register_hci_event_handler(void(*cb)(u_int8* pdu, u_int8 length));

/**
 **************************************************************************************
 * @brief  ble_get_link_last_rssi is used to retrieve the rssi value of the link which
 *                   specified by parameter link_handle.
 *
 * @param  link_handle,  the handle of this link.
 *
 * @return rssi value of the last OK packet.
 *************************************************************************************
 */
s_int8 	ble_get_link_last_rssi(u_int16 link_handle);

/**
 **************************************************************************************
 * @brief  ble_get_device_bond_entry is used to query bonded information entry by link_handle
 *               of the active connection.
 *
 * @param  link_handle,  the handle of this link.
 *
 * @return NULL or the specified bonded info entry.
 *************************************************************************************
 */
ble_device_entry_t* ble_get_device_bond_entry(u_int16 link_handle);

/**
 **************************************************************************************
 * @brief  ble_set_channel_classification is used to set channel map, to specify those
 *                     bad channels, and this API should be called post stack setup completed.
 *
 * @param  chn,  This parameter contains 37 1-bit fields.
 *  The nth such field (in the range 0 to 36) contains the value for the Link Layer channel index n.
 *  Channel n is bad = 0.
 *  Channel n is unknown = 1.
 *
 * @return NULL or the specified bonded info entry.
 *************************************************************************************
 */
void ble_set_channel_classification(const u_int8 chn[5]);


void ble_update_link_tx_power_level(u_int16 link_handle, u_int8 tx_pwr_level);


u_int32 ble_get_stack_heap_free_size(void);



#ifdef __cplusplus
}
#endif


#endif


