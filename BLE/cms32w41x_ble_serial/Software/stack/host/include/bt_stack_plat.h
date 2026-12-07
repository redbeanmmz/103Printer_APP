 /**
 *****************************************************************************
 * @file     bt_stack_plat.h
 * @brief    -
 * @author   yupingtan
 * @version  V1.0
 * @date     2019-7-1
 *****************************************************************************
 * @attention
 *
 *         Copyright (C) Cmsemicon 2019-2023, all rights reserved
*****************************************************************************/


#ifndef _BT_STACK_PLAT_H_
#define _BT_STACK_PLAT_H_

#ifdef __cplusplus
extern "C" {
#endif


#define BLE_TASK_STACK_SIZE      1024
#define BLE_TASK_NAME           "bt_stack_task"

#define HCIT_TYPE_UART          0
#define HCIT_TYPE_USB           1


u_int8 ble_hcit_init(u_int8 hcit_type, u_int8 serial_port, u_int32 baudrate);

u_int8 ble_hcit_deinit(u_int8 hcit_type);

u_int8 bt_stack_recv_data(u_int8* buf, u_int8 hci_type, u_int16 buf_len);

void stack_exit_critical(void);

void stack_enter_critical(void);

void* stack_mutex_create(void);

int stack_mutex_lock(void* mutex);

int stack_mutex_unlock(void* mutex);

void stack_assert(char* info);

u_int16 bt_plat_gen_rand16(u_int16 *data);

u_int32 bt_plat_gen_rand32(void);

u_int8* bt_plat_gen_rand64(u_int8* buf);

u_int8* bt_plat_gen_rand128(u_int8* buf);

void bt_plat_print(u_int16 module, const char*fmt, va_list args);

void bt_plat_dump(u_int8* data, u_int16 length);


#ifdef __cplusplus
}
#endif


#endif

