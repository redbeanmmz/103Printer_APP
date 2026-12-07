 /**
 *****************************************************************************
 * @file     bt_uuid_def.h
 * @brief    -
 * @author   yupingtan
 * @version  V1.0
 * @date     2019-7-1
 *****************************************************************************
 * @attention
 *
 *         Copyright (C) Cmsemicon 2019-2023, all rights reserved
*****************************************************************************/

#ifndef _BLE_UUID_DEF_H_
#define _BLE_UUID_DEF_H_

#ifdef __cplusplus
extern "C" {
#endif

enum UUID_TYPES_OF_SERVICE_CHARA
{
    GATT_UUID_PRIMARY               = 0x2800,
    GATT_UUID_SECONDARY             = 0x2801,
    GATT_UUID_INCLUDE               = 0x2802,
    GATT_UUID_CHAR                  = 0x2803
};

enum UUID_TYPES_OF_CHARA_DESCRIPTOR
{
    GATT_UUID_CHAR_EXT              = 0x2900,
    GATT_UUID_CHAR_USER             = 0x2901,
    GATT_UUID_CLIENT                = 0x2902,
    GATT_UUID_SERVER                = 0x2903,
    GATT_UUID_CHAR_FORMAT		    = 0x2904,
    GATT_UUID_CHAR_AGGREGATE        = 0x2905,
    GATT_UUID_EXTERNAL_REF		    = 0x2907,
    GATT_UUID_REPORT_REF            = 0x2908
};

//UUID for servie
enum
{
    UUID_SERVICE_GENERIC_ACCESS            = 0x1800,
    UUID_SERVICE_GENERIC_ATTRIBUTE         = 0x1801,
    UUID_SERVICE_IMMEDIATE_ALERT           = 0x1802,
    UUID_SERVICE_LINK_LOSS                 = 0x1803,
    UUID_SERVICE_TX_POWER                  = 0x1804,
    UUID_SERVICE_CURRENT_TIME              = 0x1805,
    UUID_SERVICE_REFERENCE_TIME_UPDATE     = 0x1806,
    UUID_SERVICE_NEXT_DST_CHANGE           = 0x1807,
    UUID_SERVICE_GLUCOSE                   = 0x1808,
    UUID_SERVICE_HEALTH_THERMOMETER        = 0x1809,
    UUID_SERVICE_DEVICE_INFORMATION        = 0x180A,
    UUID_SERVICE_HEART_RATE                = 0x180D,
    UUID_SERVICE_PHONE_ALERT_STATUS        = 0x180E,
    UUID_SERVICE_BATTERY                   = 0x180F,
    UUID_SERVICE_BLOOD_PRESSURE            = 0x1810,
    UUID_SERVICE_ALERT_NOTIFICATION        = 0x1811,
    UUID_SERVICE_HUMAN_INPUT_DEVICE        = 0x1812,
    UUID_SERVICE_SCAN_PARAMETERS           = 0x1813,
    UUID_SERVICE_RUNNING_SPEED_CADENCE     = 0x1814,
    UUID_SERVICE_AUTOMATION_IO             = 0x1815,
    UUID_SERVICE_CYCLING_SPEED_CADENCE     = 0x1816,
    UUID_SERVICE_CYCLING_POWER             = 0x1818,
    UUID_SERVICE_LOCATION_NAVIGATION       = 0x1819,
    UUID_SERVICE_ENVIRONMENTAL_SENSING     = 0x181A,
    UUID_SERVICE_BODY_COMPOSITION          = 0x181B,
    UUID_SERVICE_USER_DATA                 = 0x181C,
    UUID_SERVICE_WEIGHT_SCALE              = 0x181D,
    UUID_SERVICE_BOND_MANAGEMENT           = 0x181E,
    UUID_SERVICE_CONTINUE_GLUCOSE_MON      = 0x181F,
    UUID_SERVICE_INTERNET_PROTOCOL         = 0x1820,
    UUID_SERVICE_INDOOR_POSITIONING        = 0x1821,
    UUID_SERVICE_PULSE_OXIMETER            = 0x1822,
    UUID_SERVICE_HTTP_PROXY                = 0x1823,
    UUID_SERVICE_TRANSPORT_DISCOVERY       = 0x1824,
    UUID_SERVICE_OBJECT_TRANSFER           = 0x1825,
    UUID_SERVICE_FITNESS_MACHINE           = 0x1826,
    UUID_SERVICE_MESH_PROVISIONING         = 0x1827,
    UUID_SERVICE_MESH_PROXY                = 0x1828,
    UUID_SERVICE_RECONNECTION_CFG          = 0x1829,
    UUID_SERVICE_INSULIN_DELIVERY          = 0x183A,
    UUID_SERVICE_BINARY_SENSOR             = 0x183B,
    UUID_SERVICE_EMERGENCY_CFG             = 0x183C,

};

// characteristics' uuid of GATT & GAP service
#define UUID_CHARA_DEVICE_NAME              0x2A00
#define UUID_CHARA_APPEARANCE               0x2A01
#define UUID_CHARA_PRIVACY_FLAG             0x2A02
#define UUID_CHARA_RECONN_ADDR              0x2A03
#define UUID_CHARA_CONN_PARAMS              0x2A04   
#define UUID_CHARA_SERVICE_CHANGE           0x2A05
#define UUID_CHARA_ALERT_LEVEL              0x2A06
#define UUID_CHARA_CENTRAL_ADDR_RESOLVABLE  0x2AA6
#define UUID_CHARA_RESOLVABLE_PRIVACY       0x2AC9
#define UUID_CHARA_SERVER_SUPPORTED_FEATURE 0x2B3A

#define UUID_CHARA_GLUCOSE_MEASUREMENT      0x2A18
#define UUID_CHARA_BATTERY_LEVEL            0x2A19
#define UUID_CHARA_GLUCOSE_MEASURE_CONTEXT  0x2A34
#define UUID_CHARA_GLUCOSE_FEATURE          0x2A51
#define UUID_CHARA_RECORD_ACCESS_CONTROL    0x2A52


//characteristics' uuid of device information service
#define UUID_CHARA_SYSTEM_ID                0x2A23
#define UUID_CHARA_MODEL_NUMBER             0x2A24
#define UUID_CHARA_SERIAL_NUMBER            0x2A25
#define UUID_CHARA_FIRMWARE_REVISION        0x2A26
#define UUID_CHARA_HARDWARE_REVISION        0x2A27
#define UUID_CHARA_SOFTWARE_REVISION        0x2A28
#define UUID_CHARA_MANUFACTURER_NAME        0x2A29
#define UUID_CHARA_REGISTRATION_CERTIFICATE	0x2A2A
#define UUID_CHARA_PNP_ID				    0x2A50
#define UUID_CHARA_INDOOR_POSITION_CONFIG   0x2AAD

// characteristics' uuid of HID service
#define UUID_CHARA_HID_PROTOCOL_MODE        0x2A4E
#define UUID_CHARA_HID_REPORT               0x2A4D
#define UUID_CHARA_HID_REPORT_MAP           0x2A4B
#define UUID_CHARA_HID_KEY_INPUT            0x2A22
#define UUID_CHARA_HID_KEY_OUTPUT           0x2A32
#define UUID_CHARA_HID_MOUSE_INPUT          0x2A33
#define UUID_CHARA_HID_INFORMATION          0x2A4A
#define UUID_CHARA_HID_CONTROL              0x2A4C

// characteristics' uuid of Scan Parameters service
#define UUID_CHARA_SCAN_INTERVAL            0x2A4F
#define UUID_CHARA_SCAN_REFRESH             0x2A31

// characteristics' uuid of Tx Power service
#define UUID_CHARA_TX_POWER_LEVEL           0x2A07


#ifdef __cplusplus
}
#endif

#endif
