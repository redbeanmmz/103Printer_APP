#ifndef __PRINTER_UART_BRIDGE_H
#define __PRINTER_UART_BRIDGE_H

#include <stdint.h>

void PrinterUartBridge_Init(void);      // 初始化状态机
void PrinterUartBridge_Process(void);           // 主循环处理UART发送
uint8_t PrinterUartBridge_HasPendingPackets(void); // 查询是否仍有尚未过滤的USB原始包
uint8_t PrinterUartBridge_OnUsbPacket(uint8_t *buffer, uint16_t length);            // USB接收数据回调，用于提交一包USB数据
void PrinterUartBridge_Reset(void);         // 重置状态机，清空缓冲区和状态

#endif /* __PRINTER_UART_BRIDGE_H */
