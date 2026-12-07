/**
  ******************************************************************************
  * @file           : usbd_printer_if.h
  * @brief          : USB Printer Class应用接口声明。
  ******************************************************************************
  */

#ifndef __USBD_PRINTER_IF_H
#define __USBD_PRINTER_IF_H

#ifdef __cplusplus
extern "C" {
#endif

#include "usbd_printer.h"

#define APP_PRINTER_RX_DATA_SIZE  PRINTER_DATA_FS_MAX_PACKET_SIZE // 当前一次接收一个Full Speed Bulk包
#define APP_PRINTER_TX_DATA_SIZE  PRINTER_DATA_FS_MAX_PACKET_SIZE // 当前一次发送一个Full Speed Bulk包

extern USBD_PRINTER_ItfTypeDef USBD_PRINTER_fops_FS;

uint8_t PRINTER_Transmit_FS(uint8_t *buffer, uint16_t length);
void PRINTER_SetPortStatus(uint8_t status);

#ifdef __cplusplus
}
#endif

#endif /* __USBD_PRINTER_IF_H */
