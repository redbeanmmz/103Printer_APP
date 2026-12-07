/**
 *****************************************************************************
 * @file     ble_smp_api.h
 * @brief    -
 * @author   yupingtan
 * @version  V1.0
 * @date     2019-7-1
 *****************************************************************************
 * @attention
 *
 *         Copyright (C) Cmsemicon 2019-2023, all rights reserved
 *****************************************************************************/

#ifndef _BLE_SMP_API_H_
#define _BLE_SMP_API_H_

#ifdef __cplusplus
extern "C" {
#endif

enum BLE_SMP_ERROR_CODES
{
    SMP_ERR_SUCCESS                     = 0x00,
    SMP_ERR_PASSKEY_ENTRY_FAILED        = 0x01,
    SMP_ERR_OOB_NOT_AVAILABLE           = 0x02,
    SMP_ERR_AUTHENTICATION_REQ          = 0x03,
    SMP_ERR_CONFIRM_VALUE_FAILED	    = 0x04,
    SMP_ERR_PAIRING_NOT_SUPPORT		    = 0x05,
    SMP_ERR_ENCRYPTION_KEY_SIZE		    = 0x06,
    SMP_ERR_COMMAND_NOT_SUPPORTED	    = 0x07,
    SMP_ERR_UNSPECIFIED_REASON		    = 0x08,
    SMP_ERR_REPEATED_ATTEMPTS		    = 0x09,
    SMP_ERR_INVALID_PARAMETERS		    = 0x0A,
    SMP_ERR_DHKEY_CHECK_FAILD		    = 0x0B,
    SMP_ERR_NUMERIC_COMPARISON_FAILED   = 0x0C,
    SMP_ERR_BREDR_PAIRING_INPROGRESS	= 0x0D,
    SMP_ERR_CROSS_DERIVATION_NOT_ALLOWED= 0x0E,
    SMP_ERR_NO_RESOURCES                = 0x0F,
    SMP_ERR_PAIRING_TIMEOUT             = 0xFF,
};


u_int8  ble_smp_start_pair(u_int16 link_handle);

void    ble_smp_set_oob_data(u_int8 * oob_data);

void    ble_smp_passkey_response(u_int16 link_handle, u_int32 key);

/**
 **************************************************************************************
 * @brief  ble_smp_set_pin_mode is used to set a default display PIN code, the BT_SMP_IO_CAPABILITY
 *              in bt_stack_config.h must be set to IO_DISPLAY_ONLY.
 *
 * @param  mode, 1: use preset PIN code, 0: use random PIN code.
 *
 * @param  pin,  6 digits decimal code, e.g: 123456.
 *
 * @return see @enum BT_API_ERROR_CODES
 *************************************************************************************
 */
void    ble_smp_set_pin_mode(u_int8 mode, u_int32 pin);

void    ble_smp_get_pin_mode(u_int8 *mode, u_int32 *pin);

u_int8  ble_smp_cancel_pair(u_int16 link_handle);

/**
 **************************************************************************************
 * @brief  ble_smp_change_capability is used to change IO capability.
 *
 * @param  iocap_mst,  IO capability for master role.
 *
 * @param  iocap_slv,  IO capability for slave role.
 *
 * @return see @enum BT_API_ERROR_CODES
 *************************************************************************************
 */
void    ble_smp_change_capability(u_int8 iocap_mst, u_int8 iocap_slv);

#ifdef __cplusplus
} /* extern "C" { */
#endif

#endif

