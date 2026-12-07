 /**
 *****************************************************************************
 * @file     bt_mesh_api.h
 * @brief    -
 * @author   yupingtan
 * @version  V1.0
 * @date     2019-7-1
 *****************************************************************************
 * @attention
 *
 *         Copyright (C) Cmsemicon 2019-2023, all rights reserved
*****************************************************************************/


#ifndef _BT_MESH_API_H_
#define _BT_MESH_API_H_

#ifdef __cplusplus
extern "C" {
#endif


enum
{
    MESH_KEY_TYPE_DEVICE        = 0,
    MESH_KEY_TYPE_APP           = BIT6,
    MESH_NET_KEY_SIZE           = 16,
    MESH_APP_KEY_SIZE           = 16,
    MESH_DH_KEY_SIZE            = 32,
};


typedef struct
{
    u_int8          nid;
    u_int8          key[MESH_NET_KEY_SIZE];
    u_int8          identity_key[MESH_NET_KEY_SIZE];
    u_int8          beacon_key[MESH_NET_KEY_SIZE];                       
    u_int8          privacy_key[MESH_NET_KEY_SIZE];
    u_int8          encryption_key[MESH_NET_KEY_SIZE];
    u_int8          network_id[8];
}net_key_t;


typedef struct
{
    u_int8          nid;
    u_int8          privacy_key[MESH_NET_KEY_SIZE];
    u_int8          encryption_key[MESH_NET_KEY_SIZE];    
}flp_key_t;


typedef struct
{
    u_int8          key_state;
    u_int16         lp_addr;
    u_int16         lp_counter;
    u_int16         frnd_addr;
    u_int16         frnd_counter;
    u_int16         net_key_index;
    flp_key_t       flp_key;
    flp_key_t       new_flp_key;
}mesh_flp_key_t;


typedef struct
{
    u_int16         key_index;
    u_int8          refresh_phase;
    u_int8          node_identity;
    net_key_t       net_key;
    net_key_t       new_net_key;
}mesh_net_key_t;

typedef struct
{
    /*application key id*/
    u_int8          aid;
    
    u_int8          key[MESH_APP_KEY_SIZE];
}app_key_t;

typedef struct
{
    /*key refresh phase.*/
    u_int8          refresh_phase;
    
    /*map to mesh_net_key_t array.*/
    u_int16         net_key_index;
    
    u_int16         key_index;
    
    app_key_t       app_key;
    app_key_t       new_app_key;
}mesh_app_key_t;

typedef struct
{
    /*which main network belongs to..*/
    //u_int8          main_network_id;

    /*which element this key bound to*/
    u_int8          element_id;

    /*app key index*/
    u_int16         key_index;

    /*which model this key bound to*/
    u_int32         model_id;
}key_model_map_t;

typedef struct
{
    mesh_net_key_t  net_key_array[MESH_MAX_NETWORK_KEY_NUM];
    mesh_app_key_t  app_key_array[MESH_MAX_APP_KEY_NUM];
    mesh_flp_key_t  flp_key_array[MESH_CFG_LP_NODE_NUM];
    u_int8          device_key[MESH_APP_KEY_SIZE];
}mesh_keys_t;

typedef struct
{
    u_int8          main_network_num;
    u_int8          key_model_num;
    mesh_keys_t     mesh_keys;
    key_model_map_t key_model[MESH_APP_KEY_MODEL_MAP_SIZE];
}mesh_keys_info_t;

typedef struct
{
    u_int8          enabled;
    u_int8          flags;
    u_int16         unicast_addr;
    u_int32         iv_index;
    u_int32         tx_seq;
}network_t;

typedef struct
{
    u_int8          filter_type;
    u_int16         list_num;
    u_int16         client_addr;
    u_int16         filter_list[MESH_PROXY_FILTER_LIST_NUM];
}mesh_proxy_t;

typedef struct
{
    //u_int8          main_network_id;
    u_int8          element_id;
    u_int16         address;
    u_int32         model_id;
    u_int8          label_uuid[16];
}mesh_subscription_t;

typedef struct
{
    u_int8                  num_subscribed;
    mesh_subscription_t     sub_list[MESH_MAX_SUBSCRIPTION_NUM];
}mesh_sublist_t;

typedef struct
{
    u_int8              uuid[16];
    u_int8              state;
    u_int8              role;
    network_t           net_info;
    mesh_keys_info_t    keys_info;
    mesh_proxy_t        proxy_info;
    mesh_sublist_t      sublist_info;
}ble_mesh_info_t;


u_int8  ble_mesh_start(ble_mesh_info_t *mesh_info);

u_int8  ble_mesh_stop(void);

u_int8  ble_mesh_start_secure_beacon(u_int8 enable);

u_int8  ble_mesh_network_send_data(u_int16 src, u_int16 dst, u_int8 ttl, u_int8* data, u_int8 data_len);

void    ble_mesh_access_send_data(u_int8 data_len, u_int16 dst, u_int8 ttl, u_int16 app_key_index);

u_int8  ble_mesh_start_node_identity_all_subnets(void);

void    ble_mesh_mark_test_faults(u_int8 element_id, u_int8* faults, u_int8 fault_num);

void    ble_mesh_refresh_netkey_state(u_int16 key_index, u_int8 state);

#ifdef __cplusplus
}
#endif

#endif
