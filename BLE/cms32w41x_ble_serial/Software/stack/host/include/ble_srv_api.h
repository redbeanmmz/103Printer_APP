 /**
 *****************************************************************************
 * @file     bt_srv_api.h
 * @brief    -
 * @author   yupingtan
 * @version  V1.0
 * @date     2019-7-1
 *****************************************************************************
 * @attention
 *
 *         Copyright (C) Cmsemicon 2019-2023, all rights reserved
*****************************************************************************/

#ifndef _BT_SRV_API_H_
#define _BT_SRV_API_H_

#ifdef __cplusplus
extern "C" {
#endif


#define GATT_DEF_SERVICE(name, uuid)                                    static const u_int8 name##_uuid[2] = {((uuid) & 0xFF), (((uuid)>>8) & 0xFF)}

#define GATT_DEF_SHORT_CHARACTER(name, uuid, prop)                      static gatt_short_chara_t name##_chara = {{prop, 0, 0, ((uuid) & 0xFF), (((uuid)>>8) & 0xFF)}}

#define GATT_DEF_CHAR_DSCR_CCB(name, num)                               static gatt_chara_ccb_t name##_ccb[num] = {{0, INVALID_LINK_HANDLE}}


#define GATT_DECLARE_SERVICE(name)                                      {sizeof(name##_uuid), GATT_READABLE, GATT_UUID_PRIMARY, GATT_FMT_GROUPED, (void*)(name##_uuid), NULL}

#define GATT_DECLARE_CHARACTER(name)                                    {sizeof(name##_chara), GATT_READABLE, GATT_UUID_CHAR, 0, (void*)&(name##_chara), NULL}

#define GATT_DECLARE_CHAR_VALUE(value, permission, uuid, fmt, op_cb)    {sizeof(value), (permission), (u_int32)(uuid), (fmt), (void*)&(value), op_cb}

#define GATT_DECLARE_CHAR_STR_VALUE(value, permission, uuid, fmt, op_cb) {sizeof(value)-1, (permission), (u_int32)(uuid), (fmt), (void*)&(value), op_cb}

#define GATT_DECLARE_CHAR_DSCR(value, permission, uuid, fmt, op_cb)     {sizeof(value), (permission), uuid, (fmt), (void*)&(value), op_cb}

#define GATT_DECLARE_CHAR_DSCR_CCB(name, fmt, op_cb)                    {sizeof(name##_ccb), GATT_READABLE | GATT_WRITEABLE, GATT_UUID_CLIENT, fmt, (void*)&name##_ccb, op_cb}

#define GATT_GET_CHAR_VALUE_HANDLE(name)                                ( ((name##_chara).value[2]<<8) | (name##_chara).value[1])

#define GATT_IS_READ_NOTIFY(flag)                                       (flag & 0x80)

#define GATT_GET_NOTIFY_LINK_HANDLE(flag)                               (flag & 0x7F)



#define GATT_CCB_NOTIFICATION_BIT           0x01
#define GATT_CCB_INDICATION_BIT             0x02


#define GATT_FMT_INITIAL_LEN(x)             ((x<<23)&0xff800000)

enum GATT_MISC_ATTRIBUTE_FORMATS
{
    GATT_FMT_LONG_UUID                      = 0x00000001,
    GATT_FMT_VARIABLE_LENGTH                = 0x00000002,
    GATT_FMT_WRITE_NOTIFY                   = 0x00000004,
    GATT_FMT_GROUPED                        = 0x00000008,
    GATT_FMT_CONFIRM_NOTITY                 = 0x00000010,
    GATT_FMT_APPEND_WRITE                   = 0x00000020,
    GATT_FMT_READ_NOTIFY                    = 0x00000040,
    GATT_FMT_NOTIFY_BY_MSG                  = 0x00000080
};

//x should be in range [7-16]
#define GATT_ACCESS_KEY_SIZE(x)			(((x-7)<<12)&0xf000)

enum GATT_ACCESS_PERMISSIONS
{
    GATT_READABLE                           = 0x0001,
    GATT_WRITEABLE                          = 0x0002,
    GATT_READ_AUTHENT_REQUIRED              = 0x0004,
    GATT_READ_AUTHORIZE_REQUIRED            = 0x0008,
    GATT_READ_ENCRYPTION_REQUIRED           = 0x0010,
    GATT_READ_AUTHENT_MITM_REQUERED         = 0x0020,
    GATT_WRITE_AUTHENT_REQUIRED             = 0x0040,
    GATT_WRITE_AUTHORIZE_REQUIRED           = 0x0080,
    GATT_WRITE_ENCRYPTION_REQUIRED          = 0x0100,
    GATT_WRITE_AUTHENT_MITM_REQUERED        = 0x0200,
    GATT_BR_ACCESS_ONLY                     = 0x0400
};


enum GATT_CHARACTERISTIC_PROPERTIES
{
    ATT_CHARA_PROP_BROADCAST                = 0x01,
    ATT_CHARA_PROP_READ                     = 0x02,

    /* WWP short for "write without response*/
    ATT_CHARA_PROP_WWP                      = 0x04,
    ATT_CHARA_PROP_WRITE                    = 0x08,
    ATT_CHARA_PROP_NOTIFY                   = 0x10,
    ATT_CHARA_PROP_INDICATE                 = 0x20,

    /*ASW short for "Authenticated signed write"*/
    ATT_CHARA_PROP_ASW                      = 0x40,
    ATT_CHARA_PROP_EX_PROP                  = 0x80,
};

/*callback function type of read/write operation
    param,  was a pointer to a structure variable whose type is gatt_srv_notify_t . 
    flag,   BIT7 was read/write indicatior, 0 write; 1 read.
            BIT0~BIT6 was link handle.
    */
typedef u_int8 (*gatt_rw_cb_t)(void *param, u_int32 flag);

typedef struct
{
    //u_int8	    properties;
    //u_int16       handle;
    //u_int8        uuid[2];
    u_int8          value[5];
}gatt_short_chara_t;

typedef struct
{
    //u_int8	    properties;
    //u_int16       handle;
    //u_int8        uuid[16];
    u_int8          value[19];
}gatt_long_chara_t;

typedef struct
{
    u_int8          value[6];
}gatt_include_value_short_t;

typedef struct
{
    u_int8          value[20];
}gatt_include_value_long_t;

typedef struct
{
    u_int8          value[7];
}gatt_chara_format_t;

typedef struct
{
    u_int16	        cfg_bits;
    u_int16         link_handle;
}gatt_chara_ccb_t;

typedef struct
{
    /*the length of the attribute value for fixed length attribute, but
        the max length of the attribute value for variable length attribute.*/
    u_int16         length;

    /*access permissions of the attribute value, see enum GATT_ACCESS_PERMISSIONS*/
    u_int16         permission;

    /*UUID of this attribute.*/
    u_int32	        uuid;

    /*the formats of this attribute, see enum GATT_MISC_ATTRIBUTE_FORMATS*/
    u_int32         fmt;

    /*pointer to the attribute's value.*/
    void*           value;

    /*read/write callback function of this attribute.*/
    gatt_rw_cb_t	cb;
}gatt_attribute_t;

typedef struct
{
    u_int16             att_handle;
    u_int16             value_len;
    gatt_attribute_t *  attribute;
}gatt_srv_notify_t;

/**
 **************************************************************************************
 * @brief  ble_get_ni_buffer is used to allocate a packet buffer used for notification
 *                 from LL.
 *
 * @param  link_handle, the handle of the ACL link between centeral and peripheral.
 *
 * @param  length, the data length to be filled.
 *
 * @return a pointer to a packet buffer
 *************************************************************************************
 */
u_int8* ble_get_ni_buffer(u_int16 link_handle, u_int8 length);

/**
 **************************************************************************************
 * @brief  ble_send_ni_directly is used to send notification, and is always used along
 *                        with ble_get_ni_buffer.
 *
 * @param  link_handle, the handle of the ACL link between centeral and peripheral.
 *
 * @param  att_handle, Handle of Characteristic Value.
 *
 * @param  buf, the pointer to the data buffer.
 *
 * @param  length, the length of valid data.
 *
 * @return see @enum BT_API_ERROR_CODES
 *************************************************************************************
 */
u_int8  ble_send_ni_directly(u_int16 link_handle, u_int16 att_handle, u_int8* buf, u_int8 length);

/**
 **************************************************************************************
 * @brief  ble_send_notification is used to send notification packet to peer.
 *
 * @param  link_handle, the handle of the ACL link between centeral and peripheral.
 *
 * @param  att_handle, Handle of Characteristic Value.
 *
 * @param  value, the pointer to the notification data buffer.
 *
 * @param  value_len, the length of the notification data.
 *
 * @return see @enum BT_API_ERROR_CODES
 *************************************************************************************
 */
u_int8  ble_send_notification(u_int16 link_handle, u_int16 att_handle, u_int8* value, u_int8 value_len);

/**
 **************************************************************************************
 * @brief  ble_send_indication is used to send indication packet to peer.
 *
 * @param  link_handle, the handle of the ACL link between centeral and peripheral.
 *
 * @param  att_handle, Handle of Characteristic Value.
 *
 * @param  value, the pointer to the notification data buffer.
 *
 * @param  value_len, the length of the notification data.
 *
 * @return see @enum BT_API_ERROR_CODES
 *************************************************************************************
 */
u_int8  ble_send_indication(u_int16 link_handle, u_int16 att_handle, u_int8* value, u_int8 value_len);

/**
 **************************************************************************************
 * @brief  ble_add_service is used to add a group of attribute of a service to host stack,
 *                   host stack will maintains it in its attribute DB.
 *
 * @param  service,  an attributes' group belong to the same service.
 *
 * @param  attr_num, the number of the attributes belong to the service.
 *
 * @return see @enum BT_API_ERROR_CODES
 *************************************************************************************
 */
u_int8  ble_add_service(const gatt_attribute_t* service, u_int16 attr_num);

u_int8  ble_add_attribute(const gatt_attribute_t* att, u_int16 *att_handle);

/**
 **************************************************************************************
 * @brief  ble_add_service is used to remove a group of attribute from host stack's
 *                   attribute DB.
 *
 * @param  service,  an attributes' group belong to the same service.
 *
 * @param  attr_num, the number of the attributes belong to the service.
 *
 * @return see @enum BT_API_ERROR_CODES
 *************************************************************************************
 */
u_int8  ble_remove_service(const gatt_attribute_t* service, u_int16 attr_num);

/**
 **************************************************************************************
 * @brief  ble_update_attribute_value_length is used to update attribute's value length
 *                       whose value length was set to variable(GATT_FMT_VARIABLE_LENGTH).
 *
 * @param  att_handle,  attribute value's handle.
 *
 * @param  length, attribute value's length.
 *
 * @return see @enum BT_API_ERROR_CODES
 *************************************************************************************
 */
u_int8  ble_update_attribute_value_length(u_int16 att_handle, u_int16 length);


/**
 **************************************************************************************
 * @brief  ble_update_local_latency is used to set a new latency value to local stack,
 *                 and this value would no sense to centre device. Note that the new latency
 *                 should less than current latency.
 *
 * @param  link_handle, the handle of the ACL link between centeral and peripheral.
 *
 * @param  latency, the new latency value to be set.
 *
 * @return see @enum BT_API_ERROR_CODES
 *************************************************************************************
 */
u_int8 ble_update_local_latency(u_int16 link_handle, u_int16 latency);

/**
 **************************************************************************************
 * @brief  ble_update_local_latency is used to set a latency value to local stack,
 *                 and this value would no sense to centre device.
 *
 * @param  link_handle, the handle of the ACL link between centeral and peripheral.
 *
 * @param  latency, the latency value to be set.
 *
 * @return see @enum BT_API_ERROR_CODES
 *************************************************************************************
 */
u_int8 ble_set_local_latency(u_int16 link_handle, u_int16 latency);


/**
 **************************************************************************************
 * @brief  ble_read_loc_attribute_value is used to read attribute's current value, and
 *                  retrieve value's lenth.
 *
 * @param  att_handle, handle of the target attribute.
 *
 * @param  value_len, to store value's length.
 *
 * @return a pointer to the start position of the attribute's value.
 *************************************************************************************
 */
u_int8* ble_read_loc_attribute_value(u_int16 att_handle, u_int16 *value_len);

/**
 **************************************************************************************
 * @brief  ble_write_loc_attribute_value is used to update an attribute's value.
 *
 * @param  att_handle, handle of the target attribute.
 *
 * @param  value_len, to store value's length.
 *
 * @return a pointer to the start position of the attribute's value.
 *************************************************************************************
 */
u_int8  ble_write_loc_attribute_value(u_int16 att_handle, u_int8* value, u_int16 value_len);


#ifdef __cplusplus
}
#endif

#endif

