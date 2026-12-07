 /**
 *****************************************************************************
 * @file     bt_cli_api.h
 * @brief    -
 * @author   yupingtan
 * @version  V1.0
 * @date     2019-7-1
 *****************************************************************************
 * @attention
 *
 *         Copyright (C) Cmsemicon 2019-2023, all rights reserved
*****************************************************************************/


#ifndef _BT_CLI_API_H_
#define _BT_CLI_API_H_

#ifdef __cplusplus
extern "C" {
#endif


enum BLE_CONN_FILTER_TYPE
{
    CONN_FILTER_DONOT_USE_WL            = 0,

    CONN_FILTER_USE_WL                  = 1
};

enum BLE_WRITE_REQUEST_TYPE
{
    GATT_WRITE_WITHOUT_RSP			    = 0x01,
    GATT_SIGNED_WRITE       		    = 0x02,
    GATT_WRITE_REQUEST                  = 0x03,
    GATT_RELIABLE_WRITE	                = 0x04
};

enum BLE_CIS_PARAM_DEFINES
{
    BLE_CIS_MAX_SDU_MIN                 = 0,
    BLE_CIS_MAX_SDU_MAX                 = 0xFFF,

    BLE_CIS_SDU_INTV_MIN                = 0xFF,
    BLE_CIS_SDU_INTV_MAX                = 0xFFFFF,

    BLE_CIS_PACKING_SEQUENTIAL          = 0,
    BLE_CIS_PACKING_INTERLEAVED         = 1,

    BLE_CIS_FRAMING_UNFRAMED            = 0,
    BLE_CIS_FRAMING_FRAMED              = 1,

    BLE_CIS_LATENCY_MIN	                = 0x05,
    BLE_CIS_LATENCY_MAX	                = 0xFA0,

    BLE_CIS_RETRANSMIT_COUNT_MIN        = 0,
    BLE_CIS_RETRANSMIT_COUNT_MAX        = 0x0F,
};


typedef struct
{
    /*uuid of the Characteristic Descriptor*/
    u_int16             uuid;

    /*handle of the Characteristic Descriptor.*/
    u_int16             att_handle;
}ble_descriptor_t;

typedef struct st_ble_chara
{
    /*the number of descriptors in desc_array.*/
    u_int8              num_descriptor;

    /*see enum GATT_CHARACTERISTIC_PROPERTIES*/
    u_int8              property;

    /*attribute handle of the characteristic*/
    u_int16             att_handle;

    /*uuid of a characteristic, if uuid_l was not NULL, 
        this value should be igored.*/
    u_int16             uuid;

    /*handle of the characteristic value.*/
    u_int16             value_handle;

    /* 128-bit UUID used for this characteristic 
        when uuid_l was not NULL*/
    u_int8  *           uuid_l;

    /*descriptors belong to this characteristic*/
    ble_descriptor_t*   desc_array;

    /*pointer to next characteristic in the same service.*/
    struct st_ble_chara* next;
}ble_character_t;

typedef struct
{
    /*16-bit service UUID used for this service, and it
        should be ignored when uuid_l was not NULL*/
    u_int16             uuid;

    /*128-bit service UUID used for this service,
        when uuid_l was not NULL*/
    u_int8*             uuid_l;

    /*the first attribute handle in this service*/
    u_int16             start_handle;

    /*the last attribute handle in this service*/
    u_int16             end_handle;

    /*pointer to characteristics in this service*/
    ble_character_t*    chara_list;
}ble_service_t;

typedef struct
{
    /*16-bit service UUID*/
    u_int16             uuid;

    u_int16             att_handle;

    /*128-bit service UUID*/
    u_int8              uuid_l[16];

    /*the first attribute handle in this service*/
    u_int16             start_handle;

    /*the last attribute handle in this service*/
    u_int16             end_handle;
}ble_include_service_t;


typedef struct
{
    /*peer device's address*/
    bt_addr_t           peer_addr;

    /*see enum BLE_ADDR_TYPE, if you're going to use BLE_RANDOM_ADDR or BLE_RESOLVABLE_ADDR_TYPE2*/
    u_int8              local_addr_type;

    /*see enum BLE_ADDR_TYPE*/
    u_int8              peer_addr_type;

    /*White List option, see enum BLE_CONN_FILTER_TYPE*/
    u_int8              filter;

    u_int8              init_phy;

    /*connection interval, conn_interval x 1.25ms */
    u_int16             conn_interval;

    /*scan interval, scan_interval x 0.625ms*/
    u_int16             scan_interval;

    /*Supervision timeout for the connection, conn_timeout x 10ms*/
    u_int16             conn_timeout;

    /*Slave latency for the connection in number of connection events*/
    u_int16             conn_latency;
}ble_conn_param_t;


typedef struct
{
    /*The interval, in microseconds, of periodic SDUs, 0xFF ~ 0xFFFFF*/
    u_int32             sdu_intv;

    /*Maximum size, in octets, of the payload, 0x0 ~ 0xFFF*/
    u_int16             max_sdu;

    /*The parameter indicates the preferred method of arranging subevents
    of multiple CISes, 0:Sequential, 1:Interleaved */
    u_int8              packing;

    /*The Framing parameter indicates the format of CIS Data PDUs for all the
    CISes, 0:Unframed, 1:framed*/
    u_int8              framing;

    /*bit0, 1M phy, bit1, 2M phy, see @enum BLE_PHY_TYPE*/
    u_int8              preferred_phy;

    /*Maximum time, in milliseconds, for an SDU to be transported, 0x0005 ~ 0xFA0*/
    u_int8              latency;

    /*Maximum number of times every CIS Data PDU should be retransmitted, 0x00 ~ 0x0F*/
    u_int8              retrans_count;

	/*cis number, would be in the same group*/
    u_int8              link_num;
    u_int16             link_handle[16];
}ble_cis_param_t;

/**
 **************************************************************************************
 * @brief  ble_connect_device is used to connect to a specific peripheral.
 *
 * @param  conn_param, see @ble_conn_param_t.
 *
 * @return see @enum BT_API_ERROR_CODES
 *************************************************************************************
 */
u_int8  ble_connect_device(ble_conn_param_t *conn_param);


/**
 **************************************************************************************
 * @brief  ble_connect_cancel is used to cancel the create connection command
 *
 * @param  none
 *
 * @return see @enum BT_API_ERROR_CODES
 *************************************************************************************
 */
u_int8  ble_connect_cancel(void);

/**
 **************************************************************************************
 * @brief  ble_exchange_mtu is used to exchange MTU, but this API should not use usually,
 *                  cause host stack would exchange MTU immediately post connection setup.
 *
 * @param  link_handle, the handle of the ACL link between centeral and peripheral.
 *
 * @param  rx_mtu, how many octectes can receive for each PDU.
 *
 * @return see @enum BT_API_ERROR_CODES
 *************************************************************************************
 */
u_int8  ble_exchange_mtu(u_int16 link_handle, u_int16 rx_mtu);

/**
 **************************************************************************************
 * @brief  ble_discover_primary_service is used to retrieve all\specific of peer's service, 
 *            and would retrieve all of the characteristices' for each service, after all of the 
 *　　　　　   operations completed, host stack would post a msg named BLE_SERVICE_DISCOVERED_MSG 
 *           to upper layer. Note, to discover all of the service, set uuid to 0 and uuid_l to NULL,
 *           to retrieve a specific service, set uuid or uuid_l to UUID of the service.
 *
 * @param  link_handle, the handle of the ACL link between centeral and peripheral.
 *
 * @param  uuid, 16bit UUID for specific service.
 *
 * @param  uuid_l, a pointer to 128bit UUID for specific service, if this parameter set, parameter
 *                     uuid would be ignored.
 *
 * @return see @enum BT_API_ERROR_CODES
 *************************************************************************************
 */
u_int8  ble_discover_primary_service(u_int16 link_handle, u_int16 uuid, u_int8* uuid_l);


u_int8 ble_discover_include_service(u_int16 link_handle, u_int16 start_handle, u_int16 end_handle);


/**
 **************************************************************************************
 * @brief  ble_discover_all_characteristic_descriptors is used to retrieve all of the 
 *　　　　　　descriptors of a specific Characteristic.
 *
 * @param  link_handle, the handle of the ACL link between centeral and peripheral.
 *
 * @param  chara, the Characteristic whose descriptors to be discovered.
 *
 * @return see @enum BT_API_ERROR_CODES
 *************************************************************************************
 */
u_int8  ble_discover_all_characteristic_descriptors(u_int16 link_handle, ble_character_t* chara);

/**
 **************************************************************************************
 * @brief  ble_read_attribute_value is used to read value of the specific Characteristic,
 *             and specified by Characteristic Value Handle, or UUID of Characteristic.
 *
 * @param  link_handle, the handle of the ACL link between centeral and peripheral.
 *
 * @param  att_handle, the attribue handle, note that if uuid set to non zero or uuid_l set, this parameter 
 *                         would be ignored.
 *
 * @param  uuid, 16bit UUID for specific Characteristic.
 *
 * @param  uuid_l, a pointer to 128bit UUID for specific Characteristic, if this parameter set, parameter
 *                     uuid would be ignored.
 *
 * @return see @enum BT_API_ERROR_CODES
 *************************************************************************************
 */
u_int8  ble_read_attribute_value(u_int16 link_handle, u_int16 att_handle, u_int16 uuid, u_int8* uuid_l);

u_int8  ble_read_multiple_attribute_value(u_int16 link_handle, u_int16* handle_list, u_int8 handle_num);

/**
 **************************************************************************************
 * @brief  ble_write_attribute_value is used to write value to the specific Characteristic,
 *             and specified by Characteristic Value Handle.
 *
 * @param  link_handle, the handle of the ACL link between centeral and peripheral.
 *
 * @param  att_handle, the handle of the Characteristic Value.
 *
 * @param  write_type, see @enum BLE_WRITE_REQUEST_TYPE
 *
 * @param  length, the length of the data.
 *
 * @param  value, the pointer to the data.
 *
 * @return see @enum BT_API_ERROR_CODES
 *************************************************************************************
 */
u_int8  ble_write_attribute_value(u_int16 link_handle, u_int16 att_handle, u_int8 write_type, u_int8 length, u_int8* value);

/**
 **************************************************************************************
 * @brief  ble_ack_notification_indication is used to acknowledge the notification or 
 *             indication packet, and used to release memory, so this API must be called
 *             after notification\indication packet processed
 *
 * @param  value, the handle of the ACL link between centeral and peripheral.
 *
 * @return none
 *************************************************************************************
 */
void    ble_ack_notification_indication(u_int8* value);

u_int8  ble_create_cises(ble_cis_param_t *cis_params);


#ifdef __cplusplus
}
#endif

#endif

