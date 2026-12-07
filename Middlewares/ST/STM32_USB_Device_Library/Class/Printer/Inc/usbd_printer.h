/**
  ******************************************************************************
  * @file    usbd_printer.h
  * @brief   USB Printer Class公共定义。
  ******************************************************************************
  */

#ifndef __USBD_PRINTER_H
#define __USBD_PRINTER_H

#ifdef __cplusplus
extern "C" {
#endif

#include "usbd_ioreq.h"

#define PRINTER_IN_EP                              0x81U // EP1 IN：设备向电脑返回打印协议数据
#define PRINTER_OUT_EP                             0x01U // EP1 OUT：电脑向设备发送打印数据

#define PRINTER_DATA_FS_MAX_PACKET_SIZE            64U   // Full Speed Bulk端点最大包长
#define PRINTER_DATA_HS_MAX_PACKET_SIZE            512U  // 保留给High Speed描述符使用
#define USB_PRINTER_CONFIG_DESC_SIZ                32U   // Configuration、Interface和两个Endpoint描述符总长度

#define PRINTER_GET_DEVICE_ID                      0x00U // 获取IEEE 1284 Device ID
#define PRINTER_GET_PORT_STATUS                    0x01U // 获取1字节打印机端口状态
#define PRINTER_SOFT_RESET                         0x02U // 复位打印接口和Bulk管道

#define PRINTER_STATUS_PAPER_EMPTY                 0x20U // bit5=1：缺纸
#define PRINTER_STATUS_SELECTED                    0x10U // bit4=1：打印机在线
#define PRINTER_STATUS_NOT_ERROR                   0x08U // bit3=1：打印机无错误
#define PRINTER_STATUS_READY                       (PRINTER_STATUS_SELECTED | PRINTER_STATUS_NOT_ERROR)

typedef struct _USBD_PRINTER_Itf
{
  int8_t (*Init)(void);                                      // 初始化Printer应用接口
  int8_t (*DeInit)(void);                                    // 反初始化Printer应用接口
  uint8_t *(*GetDeviceID)(uint16_t *length);                  // 返回带大端序长度前缀的IEEE 1284 Device ID
  uint8_t (*GetPortStatus)(void);                             // 返回Printer Port Status状态字节
  int8_t (*SoftReset)(void);                                 // 清理应用层打印状态
  int8_t (*Receive)(uint8_t *buffer, uint32_t *length);       // 处理Bulk OUT收到的数据
} USBD_PRINTER_ItfTypeDef;

typedef struct
{
  uint8_t *RxBuffer;                 // Bulk OUT接收缓冲区
  uint8_t *TxBuffer;                 // Bulk IN发送缓冲区
  uint32_t RxLength;                 // 最近一次Bulk OUT实际接收长度
  uint32_t TxLength;                 // 当前Bulk IN待发送长度
  __IO uint32_t TxState;             // 发送状态：0=空闲，非0=正在发送
  __IO uint32_t RxState;             // 接收状态：0=空闲，非0=保留
  uint8_t AltSetting;                // Interface Alternate Setting，当前仅支持0
} USBD_PRINTER_HandleTypeDef;

extern USBD_ClassTypeDef USBD_PRINTER;
#define USBD_PRINTER_CLASS                        &USBD_PRINTER

uint8_t USBD_PRINTER_RegisterInterface(USBD_HandleTypeDef *pdev, USBD_PRINTER_ItfTypeDef *fops);
uint8_t USBD_PRINTER_SetTxBuffer(USBD_HandleTypeDef *pdev, uint8_t *buffer, uint16_t length);
uint8_t USBD_PRINTER_SetRxBuffer(USBD_HandleTypeDef *pdev, uint8_t *buffer);
uint8_t USBD_PRINTER_ReceivePacket(USBD_HandleTypeDef *pdev);
uint8_t USBD_PRINTER_TransmitPacket(USBD_HandleTypeDef *pdev);

#ifdef __cplusplus
}
#endif

#endif /* __USBD_PRINTER_H */
