/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : usb_device.c
  * @version        : v2.0_Cube
  * @brief          : This file implements the USB Device
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/

#include "usb_device.h"
#include "usbd_core.h"
#include "usbd_desc.h"
#include "usbd_printer.h"
#include "usbd_printer_if.h"

/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* USER CODE BEGIN PV */
/* Private variables ---------------------------------------------------------*/

/* USER CODE END PV */

/* USER CODE BEGIN PFP */
/* Private function prototypes -----------------------------------------------*/

/* USER CODE END PFP */

/* USB Device Core handle declaration. */
/*
hUsbDeviceFS
├── pDesc       → 去哪里获取设备和字符串描述符
├── pClass      → 当前使用哪个USB Class
├── pUserData   → Class调用哪些用户函数
├── pClassData  → Printer运行时缓冲区和发送状态
├── pData       → 底层USB硬件句柄
├── request     → 最近收到的Setup Packet
├── dev_state   → Default/Addressed/Configured
├── dev_address → 电脑分配的USB地址
├── ep_in[]     → IN端点状态
└── ep_out[]    → OUT端点状态
*/
USBD_HandleTypeDef hUsbDeviceFS;

/*
 * -- Insert your variables declaration here --
 */
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/*
 * -- Insert your external function declaration here --
 */
/* USER CODE BEGIN 1 */

/* USER CODE END 1 */

/**
  * Init USB device Library, add supported class and start the library
  * @retval None
  */
void MX_USB_DEVICE_Init(void)
{
  /* USER CODE BEGIN USB_DEVICE_Init_PreTreatment */

  /* USER CODE END USB_DEVICE_Init_PreTreatment */

  /* Init Device Library, add supported class and start the library. */
  //* 填写 pDesc、id、dev_state、pData
  if (USBD_Init(&hUsbDeviceFS, &FS_Desc, DEVICE_FS) != USBD_OK)
  {
    Error_Handler();
  }
  //* 注册USB Class(hUsbDeviceFS.pClass)，告诉USB设备库当前使用哪个Class; USBD_PRINTER是 Printer Class函数表
  if (USBD_RegisterClass(&hUsbDeviceFS, &USBD_PRINTER) != USBD_OK)
  {
    Error_Handler();
  }
  //* 注册USB Class的应用接口(hUsbDeviceFS.pUserData)，告诉Printer Class使用哪些应用回调; USBD_PRINTER_fops_FS是Printer Class和用户应用之间的回调函数表
  if (USBD_PRINTER_RegisterInterface(&hUsbDeviceFS, &USBD_PRINTER_fops_FS) != USBD_OK)
  {
    Error_Handler();
  }
  //* 启动USB设备(hUsbDeviceFS.dev_state = USBD_STATE_CONFIGURED)，告诉USB设备库可以开始工作了
  if (USBD_Start(&hUsbDeviceFS) != USBD_OK)
  {
    Error_Handler();
  }

  /* USER CODE BEGIN USB_DEVICE_Init_PostTreatment */

  /* USER CODE END USB_DEVICE_Init_PostTreatment */
}

/**
  * @}
  */

/**
  * @}
  */

