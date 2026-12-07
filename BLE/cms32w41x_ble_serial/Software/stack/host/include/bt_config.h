/**
 *****************************************************************************
 * @file     bt_config.h
 * @brief    -
 * @author   yupingtan
 * @version  V1.0
 * @date     2019-7-1
 *****************************************************************************
 * @attention
 *
 *         Copyright (C) Cmsemicon 2019-2023, all rights reserved
*****************************************************************************/

#ifndef _BT_CONFIG_H_
#define _BT_CONFIG_H_

#ifdef __cplusplus
extern "C" {
#endif


/**********************NOTICE, DO NOT edit following content*******************************/

//GAP Appearance Characteristic from Assigned Numbers of Bluetooth.org
/*The values are composed of a category (10-bits) and sub-categories (6-bits)!!!.*/

#define GAP_GEN_APPEARANCE_VALUE(cat, sub_cat)                         ( (((cat) & 0x3FF) << 6) | ((sub_cat) & 0x3F) )

#define GAP_APPEARANCE_UNKNOW                                           0
#define GAP_APPEARANCE_GENERIC_PHONE                                    1
#define GAP_APPEARANCE_GENERIC_COMPUTER                                 2

#define GAP_APPEARANCE_GENERIC_WATCH                                    3
#define GAP_APPEARANCE_SUB_SPORTS_WATCH                                 1

#define GAP_APPEARANCE_GENERIC_CLOCK                                    4
#define GAP_APPEARANCE_GENERIC_DISPLAY                                  5
#define GAP_APPEARANCE_GENERIC_REMOTE_CONTROL                           6
#define GAP_APPEARANCE_GENERIC_EYE_GLASSES                              7
#define GAP_APPEARANCE_GENERIC_TAG                                      8
#define GAP_APPEARANCE_GENERIC_KEYRING                                  9
#define GAP_APPEARANCE_GENERIC_MEDIA_PLAYER                             10
#define GAP_APPEARANCE_GENERIC_BARCODE_SCANNER                          11

#define GAP_APPEARANCE_GENERIC_THERMOMETER                              12
#define GAP_APPEARANCE_SUB_THERMOMETER_EAR                              1

#define GAP_APPEARANCE_GENERIC_HEART_RATE_SENSOR                        13
#define GAP_APPEARANCE_SUB_HEART_RATE_SENSOR_BELT                       1

#define GAP_APPEARANCE_GENERIC_BLOOD_PRESSURE                           14
#define GAP_APPEARANCE_SUB_BLOOD_PRESSURE_ARM                           1
#define GAP_APPEARANCE_SUB_BLOOD_PRESSURE_WRIST                         2

#define GAP_APPEARANCE_GENERIC_HID                                      15
#define GAP_APPEARANCE_SUB_HID_KEYBOARD                                 1
#define GAP_APPEARANCE_SUB_HID_MOUSE                                    2
#define GAP_APPEARANCE_SUB_HID_JOYSTICK                                 3
#define GAP_APPEARANCE_SUB_HID_GAMEPAD                                  4
#define GAP_APPEARANCE_SUB_HID_DIGITIZER_TABLET                         5
#define GAP_APPEARANCE_SUB_HID_CARD_READER                              6
#define GAP_APPEARANCE_SUB_HID_DIGITAL_PEN                              7
#define GAP_APPEARANCE_SUB_HID_BARCODE_SCANNER                          8

#define GAP_APPEARANCE_GENERIC_GLUCOSE_METER                            16

#define GAP_APPEARANCE_GENERIC_RUNNING_WALKING_SENSOR                   17
#define GAP_APPEARANCE_SUB_RUNNING_WALKING_SENSOR_IN_SHOE               1
#define GAP_APPEARANCE_SUB_RUNNING_WALKING_SENSOR_ON_SHOE               2
#define GAP_APPEARANCE_SUB_RUNNING_WALKING_SENSOR_ON_HIP                3

#define GAP_APPEARANCE_GENERIC_CYCLING                                  18
#define GAP_APPEARANCE_SUB_CYCLING_COMPUTER                             1
#define GAP_APPEARANCE_SUB_CYCLING_SPEED_SENSOR                         2
#define GAP_APPEARANCE_SUB_CYCLING_CADENCE_SENSOR                       3
#define GAP_APPEARANCE_SUB_CYCLING_POWER_SENSOR                         4
#define GAP_APPEARANCE_SUB_CYCLING_SPEED_CADENCE_SENSOR                 5

#define GAP_APPEARANCE_GENERIC_PULSE_OXIMETER                           49
#define GAP_APPEARANCE_SUB_OXIMETER_FINGERTIP                           1
#define GAP_APPEARANCE_SUB_OXIMETER_WRIST_WORMN                         2

#define GAP_APPEARANCE_GENERIC_WEIGHT_SCALE                             50

#define GAP_APPEARANCE_GENERIC_OUTDOOR_SPORTS_ACTIVITY                  81
#define GAP_APPEARANCE_SUB_LOCATION_DISPLAY_DEVICE                      1
#define GAP_APPEARANCE_SUB_LOCATION_NAVIGATION_DISPLAY_DEVICE           2
#define GAP_APPEARANCE_SUB_LOCATION_POD                                 3
#define GAP_APPEARANCE_SUB_LOCATION_NAVIGATION_POD                      4


// The Vendor ID Source field designates which organization assigned the value used in the Vendor ID field value.
// 0x01 --Bluetooth SIG
// 0x02 --USB Implementer’s Forum
#define DIS_VENDOR_ID_SOURCE_BLUETOOTH                                  1
#define DIS_VENDOR_ID_SOURCE_USB                                        2


#define BLE_DEVICE_NAME_MAX_LENGTH                                      32


enum BLE_BONDING_MODE
{
    LE_NONBONDABLE_MODE             = 0,
    LE_BONDABLE_MODE
};


enum BLE_IO_CAPABILITY
{
    IO_DISPLAY_ONLY                 = 0x00,
    IO_DISPLAY_YESNO                = 0x01,
    IO_KEYBOARD_ONLY                = 0x02,
    IO_NOIN_NOOUT                   = 0x03,
    IO_KEYBOARD_DISP                = 0x04
};


enum BLE_PHY_TYPE
{
    BLE_1M_UNCODED                  = 1,
    BLE_2M_UNCODED                  = 2,
    BLE_1M_CODED                    = 4,
};


enum
{
    MESH_ROLE_COMMON_NODE           = 0x01,
    MESH_ROLE_LP_NODE               = 0x02,
    MESH_ROLE_PROVISIONER           = 0x04,
};

enum
{
    MESH_OOB_INFO_OTHER             = (1<<0),
    MESH_OOB_INFO_ELECTRONIC_URI    = (1<<1),
    MESH_OOB_INFO_2D_MACHINE_CODE   = (1<<2),
    MESH_OOB_INFO_BAR_CODE          = (1<<3),
    MESH_OOB_INFO_NFC               = (1<<4),
    MESH_OOB_INFO_NUMBER            = (1<<5),
    MESH_OOB_INFO_STRING            = (1<<6),
    MESH_OOB_INFO_ON_BOX            = (1<<11),
    MESH_OOB_INFO_INSIDE_BOX        = (1<<12),
    MESH_OOB_INFO_ON_PAPER          = (1<<13),
    MESH_OOB_INFO_INSIDE_MANUAL     = (1<<14),
    MESH_OOB_INFO_ON_DEVICE         = (1<<15)
};

enum MESH_PRO_CAPABILITY_TYPE
{
    OUT_OOB_ACTION_BLINK            = (1<<0),
    OUT_OOB_ACTION_BEEP             = (1<<1),
    OUT_OOB_ACTION_VIBRATE          = (1<<2),
    OUT_OOB_ACTION_NUMERIC          = (1<<3),
    OUT_OOB_ACTION_ALPHANUMERIC     = (1<<4),
    INPUT_OOB_ACTION_PUSH           = (1<<0),
    INPUT_OOB_ACTION_TWIST          = (1<<1),
    INPUT_OOB_ACTION_NUMERIC        = (1<<2),
    INPUT_OOB_ACTION_ALPHANUMERIC   = (1<<3),
};


typedef struct 
{
    /*maximum timers for host stack.*/
    u_int8              max_timers;

    /*maximum messages the host stack can cache.*/
    u_int8              max_message;
}generic_config_t;


typedef struct
{
    u_int8              max_acl_pkt_num;
    u_int8              max_cmd_pkt_num;
    u_int16             max_pkt_size;

    /*max connections this controller support.*/
    u_int8              max_acl_links;

    /*max default connection data length*/
    u_int8              dft_data_length;
}hci_config_t;


typedef struct 
{
    u_int8              multi_role_support;
    u_int16             device_appearance;
}gap_config_t;


typedef struct
{
    /*prefered connection parameters for slave, and these 
    parameters would be filled into GAP service.*/
    u_int16             min_conn_intv;
    u_int16             max_conn_intv;
    u_int16             slave_latency;
    u_int16             conn_timeout;

    /*default transmitter and receiver PHY for connections.*/
    u_int8              pref_tx_phy;
    u_int8              pref_rx_phy;
    u_int8              dft_coded_tx_phy;

    /*maximum free milliseconds to disconnect the connection,
      if this field set to 0, the host shall not disconnect the connection automatically*/
    u_int16             max_idle_time;
}link_config_t;

typedef struct
{
    u_int8              max_scan_result;
    u_int8              max_adv_data_len;
}scan_config_t;

typedef struct
{
    u_int8              io_capability;
    u_int8              oob_flag;
    u_int8              bond_mode;
    u_int8              max_key_size;
    u_int8              min_key_size;
    u_int8              using_sc;
    u_int8              using_irk;
    u_int8              using_csrk;
}smp_config_t;

typedef struct
{
    u_int8              max_nodes;
}mesh_pvnr_cfg_t;

typedef struct
{
    u_int8              max_element;
    u_int8              max_main_network;
    u_int8              max_net_key;
    u_int8              max_app_key;
    u_int8              max_app_model_bond;
    u_int8              max_subscription;
    u_int8              max_proxy_flt_num;
    u_int8              max_lp_nodes;
    u_int16             oob_info;
}mesh_node_cfg_t;


typedef struct
{
    mesh_node_cfg_t     node_cfg;
    mesh_pvnr_cfg_t     pvnr_cfg;
    u_int8              network_cache_size;
    u_int8              friendship_size;
    u_int8              subscription_list_size;
    u_int8              pdu_list_size;
    u_int8              gatt_enable;
    u_int8              mesh_feature;
    u_int8              relay;
    u_int8              relay_cnt;
    u_int8              relay_interval;
}mesh_config_t;

typedef struct
{
    /*MAX service number can cache for each device(link)*/
    u_int8              max_service_num;		
}gatt_cli_config_t;

typedef struct
{
    u_int8              max_client_num;
    u_int8              max_pp_write_queue;
}gatt_srv_config_t;

typedef struct 
{
    generic_config_t    generic_cfg;
    hci_config_t        hci_cfg;
    scan_config_t       scan_cfg;
    smp_config_t        smp_cfg;
    gatt_cli_config_t   gatt_cli_cfg;
    gatt_srv_config_t   gatt_srv_cfg;
    mesh_config_t       mesh_cfg;
}stack_cfg_t;


typedef struct 
{
    gap_config_t        gap_cfg;
    link_config_t       link_cfg;
}app_cfg_t;

void ble_stack_set_config(const stack_cfg_t *p_stack_cfg, const app_cfg_t *p_app_cfg);

const stack_cfg_t *ble_stack_get_config(void);

const app_cfg_t * ble_stack_get_app_config(void);

#ifdef __cplusplus
};
#endif


#endif

