/**
  ******************************************************************************
  * @file           : usbd_printer_if.c
  * @brief          : USB Printer Class应用接口实现。
  ******************************************************************************
  */

#include "usbd_printer_if.h"
#include "main.h"
#include "printer_uart_bridge.h"
#include <string.h>

#define PRINTER_DEVICE_ID_TEXT "MFG:Generic;MDL:USB Thermal Printer;CMD:ESC/POS;CLS:PRINTER;"
#define PRINTER_DEVICE_ID_TEXT_LENGTH ((uint16_t)(sizeof(PRINTER_DEVICE_ID_TEXT) - 1U))
#define PRINTER_DEVICE_ID_TOTAL_LENGTH ((uint16_t)(PRINTER_DEVICE_ID_TEXT_LENGTH + 2U))

extern USBD_HandleTypeDef hUsbDeviceFS;

static int8_t PRINTER_Init_FS(void);
static int8_t PRINTER_DeInit_FS(void);
static uint8_t *PRINTER_GetDeviceID_FS(uint16_t *length);
static uint8_t PRINTER_GetPortStatus_FS(void);
static int8_t PRINTER_SoftReset_FS(void);
static int8_t PRINTER_Receive_FS(uint8_t *buffer, uint32_t *length);

static uint8_t UserPrinterRxBufferFS[APP_PRINTER_RX_DATA_SIZE]; // USB Bulk OUT接收缓冲区
static uint8_t UserPrinterTxBufferFS[APP_PRINTER_TX_DATA_SIZE]; // USB Bulk IN发送缓冲区
static uint8_t PrinterDeviceID[PRINTER_DEVICE_ID_TOTAL_LENGTH]; // 带2字节大端序长度的IEEE 1284 Device ID
static uint8_t PrinterDeviceIDInitialized;                      // Device ID初始化标志：0=未生成，1=已生成
static volatile uint8_t PrinterPortStatus = PRINTER_STATUS_READY; // 状态位：bit5缺纸、bit4在线、bit3无错误

USBD_PRINTER_ItfTypeDef USBD_PRINTER_fops_FS =
{
  PRINTER_Init_FS,
  PRINTER_DeInit_FS,
  PRINTER_GetDeviceID_FS,
  PRINTER_GetPortStatus_FS,
  PRINTER_SoftReset_FS,
  PRINTER_Receive_FS
};

/*
- PRINTER_Init_FS：初始化Printer应用接口使用的USB缓冲区
- 1. 将固定发送缓冲区注册给Printer Class
- 2. 将固定接收缓冲区注册给Printer Class
- 入参：
- 无
- 返回值：
- USBD_OK：两个缓冲区注册成功
- USBD_FAIL：任一缓冲区注册失败
*/
static int8_t PRINTER_Init_FS(void)
{
  if (USBD_PRINTER_SetTxBuffer(&hUsbDeviceFS, UserPrinterTxBufferFS, 0U) != USBD_OK)
  {
    return (int8_t)USBD_FAIL;
  }
  if (USBD_PRINTER_SetRxBuffer(&hUsbDeviceFS, UserPrinterRxBufferFS) != USBD_OK)
  {
    return (int8_t)USBD_FAIL;
  }

  return (int8_t)USBD_OK;
}

/*
- PRINTER_DeInit_FS：反初始化Printer应用接口并清理应用接收状态
- 1. 复位Bridge和跨包ESC/POS过滤状态
- 2. 清空当前应用收发缓冲区
- 3. 保留端口状态，等待下一次USB配置
- 入参：
- 无
- 返回值：
- USBD_OK：反初始化完成
*/
static int8_t PRINTER_DeInit_FS(void)
{
    PrinterUartBridge_Reset();
    (void)memset(UserPrinterRxBufferFS, 0, sizeof(UserPrinterRxBufferFS));
    (void)memset(UserPrinterTxBufferFS, 0, sizeof(UserPrinterTxBufferFS));

    return (int8_t)USBD_OK;
}

/*
- PRINTER_GetDeviceID_FS：返回符合USB Printer Class要求的IEEE 1284 Device ID
- 1. 首次调用时写入2字节大端序总长度
- 2. 将MFG、MDL、CMD和CLS能力字符串复制到长度字段之后
- 3. 返回缓冲区地址和包含长度字段在内的总字节数
- 入参：
- length：用于返回Device ID总长度
- 返回值：
- PrinterDeviceID：持久有效的IEEE 1284 Device ID缓冲区地址
*/
static uint8_t *PRINTER_GetDeviceID_FS(uint16_t *length)
{
  if (PrinterDeviceIDInitialized == 0U)
  {
    PrinterDeviceID[0] = HIBYTE(PRINTER_DEVICE_ID_TOTAL_LENGTH);
    PrinterDeviceID[1] = LOBYTE(PRINTER_DEVICE_ID_TOTAL_LENGTH);
    (void)memcpy(&PrinterDeviceID[2], PRINTER_DEVICE_ID_TEXT, PRINTER_DEVICE_ID_TEXT_LENGTH);
    PrinterDeviceIDInitialized = 1U;
  }

  *length = PRINTER_DEVICE_ID_TOTAL_LENGTH;
  return PrinterDeviceID;
}

/*
- PRINTER_GetPortStatus_FS：返回当前打印机端口状态
- 1. 读取由应用维护的PrinterPortStatus
- 2. 直接读取PB0/PHE，低电平时置bit5并清除bit3
- 3. 只保留Printer Class定义的bit5、bit4和bit3
- 入参：
- 无
- 返回值：
- bit5：1表示缺纸
- bit4：1表示在线
- bit3：1表示无错误
*/
static uint8_t PRINTER_GetPortStatus_FS(void)
{
  uint8_t status; // 结合应用状态与实时PHE电平的Printer Class状态位

  status = PrinterPortStatus;
  if (HAL_GPIO_ReadPin(PHE_GPIO_Port, PHE_Pin) == GPIO_PIN_RESET)
  {
    status |= PRINTER_STATUS_PAPER_EMPTY;
    status &= (uint8_t)(~PRINTER_STATUS_NOT_ERROR);
  }
  else
  {
    status &= (uint8_t)(~PRINTER_STATUS_PAPER_EMPTY);
  }
  return (uint8_t)(status & 0x38U);
}

/*
- PRINTER_SoftReset_FS：响应Printer Class的SOFT_RESET应用回调
- 1. 复位Bridge和跨包ESC/POS过滤状态
- 2. 清空应用层收发缓冲区
- 3. 不复位MCU、不修改USB地址和Configuration
- 入参：
- 无
- 返回值：
- USBD_OK：应用层状态已清理
*/
static int8_t PRINTER_SoftReset_FS(void)
{
    PrinterUartBridge_Reset();
    (void)memset(UserPrinterRxBufferFS, 0, sizeof(UserPrinterRxBufferFS));
    (void)memset(UserPrinterTxBufferFS, 0, sizeof(UserPrinterTxBufferFS));

    return (int8_t)USBD_OK;
}

/*
- PRINTER_Receive_FS：接收电脑通过Printer Bulk OUT发送的数据
- 1. 检查是否为空包，空包则重新使能下一次接收
- 2. 非空包则调用应用层回调处理数据
- 3. 应用层回调负责在处理完成后重新使能下一次接收
- 入参：
- buffer：包含本次打印数据的USB接收缓冲区
- length：指向本次实际接收字节数
- 返回值：
- USBD_OK：已经重新使能下一次接收
- USBD_FAIL：重新使能接收失败
*/
static int8_t PRINTER_Receive_FS(uint8_t *buffer, uint32_t *length)
{
  if(*length == 0U)
  {
    USBD_PRINTER_SetRxBuffer(&hUsbDeviceFS, buffer);
    return (int8_t)USBD_PRINTER_ReceivePacket(&hUsbDeviceFS);
  }

  return (int8_t)PrinterUartBridge_OnUsbPacket(buffer, (uint16_t)(*length));
}

/*
- PRINTER_Transmit_FS：通过Printer Bulk IN向电脑启动一次异步发送
- 1. 检查参数、USB配置状态和Printer运行对象
- 2. 检查上一轮发送是否完成
- 3. 注册发送缓冲区并启动Bulk IN发送
- 入参：
- buffer：待发送数据缓冲区，发送完成前必须保持内容不变
- length：待发送字节数
- 返回值：
- USBD_OK：成功启动发送
- USBD_BUSY：上一轮发送尚未完成
- USBD_FAIL：参数无效、USB未配置或底层发送失败
*/
uint8_t PRINTER_Transmit_FS(uint8_t *buffer, uint16_t length)
{
  USBD_PRINTER_HandleTypeDef *hprinter; // Printer运行对象，用于判断异步发送状态

  if ((buffer == NULL) || (length == 0U) || (hUsbDeviceFS.dev_state != USBD_STATE_CONFIGURED))
  {
    return USBD_FAIL;
  }

  hprinter = (USBD_PRINTER_HandleTypeDef *)hUsbDeviceFS.pClassData;
  if (hprinter == NULL)
  {
    return USBD_FAIL;
  }
  if (hprinter->TxState != 0U)
  {
    return USBD_BUSY;
  }

  if (USBD_PRINTER_SetTxBuffer(&hUsbDeviceFS, buffer, length) != USBD_OK)
  {
    return USBD_FAIL;
  }

  return USBD_PRINTER_TransmitPacket(&hUsbDeviceFS);
}

/*
- PRINTER_SetPortStatus：更新GET_PORT_STATUS返回的打印机状态
- 1. 屏蔽Printer Class未定义的保留位
- 2. 原子更新单字节状态变量
- 入参：
- status：bit5缺纸、bit4在线、bit3无错误，其他位会被清零
- 返回值：
- 无
*/
void PRINTER_SetPortStatus(uint8_t status)
{
  PrinterPortStatus = (uint8_t)(status & 0x38U);
}
