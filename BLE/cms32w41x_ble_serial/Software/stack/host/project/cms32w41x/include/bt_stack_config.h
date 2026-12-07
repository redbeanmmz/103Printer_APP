#ifndef _BT_STACK_CONFIG_H_
#define _BT_STACK_CONFIG_H_

#include "bt_config.h"

#define BT_STACK_MAX_TIMER_NUM          5

#define BT_STACK_MAX_MESSAGE_NUM        10

#define BT_SCAN_MAX_RESULT_NUM          4

#define BT_MAX_ADV_DATA_LEN             100

#define BT_SMP_IO_CAPABILITY            IO_NOIN_NOOUT

#define BT_SMP_BOND_MODE                LE_BONDABLE_MODE

#define BT_SMP_MIN_KEY_SIZE             7

#define BT_SMP_MAX_KEY_SIZE             16

#define BT_SMP_USING_SC                 0

#define BT_SMP_USING_IRK                0

#define BT_SMP_USING_CSRK               0

#define BT_GATT_CLI_MAX_SERVICE_NUM     5

#define BT_GATT_SRV_MAX_PP_WRITE_NUM    8


#define MESH_MAX_ELEMENT_NUM            6

#define MESH_MAX_SUBSCRIPTION_NUM       10

#define MESH_MAX_NETWORK_KEY_NUM        5

#define MESH_MAX_APP_KEY_NUM            8

#define MESH_MAX_MAIN_NETWORK_NUM       1

#define MESH_APP_KEY_MODEL_MAP_SIZE     16

#define MESH_PROXY_FILTER_LIST_NUM      20

/*how many low power node we can hold*/
#define MESH_CFG_LP_NODE_NUM            3



#define BLE_STACK_CONFIG                                            \
{                                                                   \
        .generic_cfg    =                                           \
        {                                                           \
            .max_timers             = BT_STACK_MAX_TIMER_NUM,       \
            .max_message            = BT_STACK_MAX_MESSAGE_NUM,     \
        },                                                          \
        .hci_cfg        =                                           \
        {                                                           \
            .max_acl_pkt_num        = 11,                           \
            .max_cmd_pkt_num        = 5,                            \
            .max_pkt_size           = 251,                          \
            .max_acl_links          = 2,                            \
            .dft_data_length        = 251,                          \
        },                                                          \
        .scan_cfg       =                                           \
        {                                                           \
            .max_adv_data_len       = BT_MAX_ADV_DATA_LEN,          \
            .max_scan_result        = BT_SCAN_MAX_RESULT_NUM,       \
        },                                                          \
        .smp_cfg        =                                           \
        {                                                           \
            .io_capability          = BT_SMP_IO_CAPABILITY,         \
            .oob_flag               = 0x00,                         \
            .bond_mode              = BT_SMP_BOND_MODE,             \
            .max_key_size           = BT_SMP_MAX_KEY_SIZE,          \
            .min_key_size           = BT_SMP_MIN_KEY_SIZE,          \
            .using_sc               = BT_SMP_USING_SC,              \
            .using_irk              = BT_SMP_USING_IRK,             \
            .using_csrk             = BT_SMP_USING_CSRK,            \
        },                                                          \
        .gatt_cli_cfg   =                                           \
        {                                                           \
           .max_service_num         = BT_GATT_CLI_MAX_SERVICE_NUM,  \
        },                                                          \
        .gatt_srv_cfg   =                                           \
        {                                                           \
            .max_client_num         = 2,                            \
            .max_pp_write_queue     = BT_GATT_SRV_MAX_PP_WRITE_NUM, \
        },                                                          \
        .mesh_cfg       =                                           \
        {                                                           \
            {                                                       \
                .max_element        = MESH_MAX_ELEMENT_NUM,         \
                .max_main_network   = 1,                            \
                .max_net_key        = MESH_MAX_NETWORK_KEY_NUM,     \
                .max_app_key        = MESH_MAX_APP_KEY_NUM,         \
                .max_app_model_bond = MESH_APP_KEY_MODEL_MAP_SIZE,  \
                .max_subscription   = MESH_MAX_SUBSCRIPTION_NUM,    \
                .max_proxy_flt_num  = MESH_PROXY_FILTER_LIST_NUM,   \
                .max_lp_nodes       = MESH_CFG_LP_NODE_NUM,         \
                .oob_info           = 0,                            \
            },                                                      \
        }                                                           \
}

#endif

