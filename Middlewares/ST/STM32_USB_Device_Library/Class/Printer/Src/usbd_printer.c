/**
  ******************************************************************************
  * @file    usbd_printer.c
  * @brief   USB Printer Class协议层实现。
  ******************************************************************************
  */

#include "usbd_printer.h"

static uint8_t USBD_PRINTER_Init(USBD_HandleTypeDef *pdev, uint8_t cfgidx);
static uint8_t USBD_PRINTER_DeInit(USBD_HandleTypeDef *pdev, uint8_t cfgidx);
static uint8_t USBD_PRINTER_Setup(USBD_HandleTypeDef *pdev, USBD_SetupReqTypedef *req);
static uint8_t USBD_PRINTER_DataIn(USBD_HandleTypeDef *pdev, uint8_t epnum);
static uint8_t USBD_PRINTER_DataOut(USBD_HandleTypeDef *pdev, uint8_t epnum);
static uint8_t *USBD_PRINTER_GetHSCfgDesc(uint16_t *length);
static uint8_t *USBD_PRINTER_GetFSCfgDesc(uint16_t *length);
static uint8_t *USBD_PRINTER_GetOtherSpeedCfgDesc(uint16_t *length);
static uint8_t *USBD_PRINTER_GetDeviceQualifierDescriptor(uint16_t *length);
static uint8_t USBD_PRINTER_ResetPipes(USBD_HandleTypeDef *pdev);

static uint8_t USBD_PRINTER_PortStatusBuffer; // EP0异步返回Printer Port Status时使用的持久缓冲区

USBD_ClassTypeDef USBD_PRINTER =
{
  USBD_PRINTER_Init,
  USBD_PRINTER_DeInit,
  USBD_PRINTER_Setup,
  NULL,
  NULL,
  USBD_PRINTER_DataIn,
  USBD_PRINTER_DataOut,
  NULL,
  NULL,
  NULL,
  USBD_PRINTER_GetHSCfgDesc,
  USBD_PRINTER_GetFSCfgDesc,
  USBD_PRINTER_GetOtherSpeedCfgDesc,
  USBD_PRINTER_GetDeviceQualifierDescriptor
};

__ALIGN_BEGIN static uint8_t USBD_PRINTER_CfgFSDesc[USB_PRINTER_CONFIG_DESC_SIZ] __ALIGN_END =
{
  // Configuration Descriptor
  0x09U,
  USB_DESC_TYPE_CONFIGURATION,
  LOBYTE(USB_PRINTER_CONFIG_DESC_SIZ),
  HIBYTE(USB_PRINTER_CONFIG_DESC_SIZ),
  0x01U,                               // 一个Printer Interface
  0x01U,                               // Configuration值为1
  0x00U,                               // 不使用Configuration字符串
  0xC0U,                               // Self-powered
  0x32U,                               // 最大电流100mA，单位2mA

  // Printer Interface Descriptor
  0x09U,
  USB_DESC_TYPE_INTERFACE,
  0x00U,                               // Interface 0
  0x00U,                               // Alternate Setting 0
  0x02U,                               // Bulk OUT和Bulk IN两个端点
  0x07U,                               // Printer Class
  0x01U,                               // Printer Subclass
  0x02U,                               // Bi-directional Protocol
  0x00U,                               // 不使用Interface字符串

  // Bulk OUT Endpoint Descriptor
  0x07U,
  USB_DESC_TYPE_ENDPOINT,
  PRINTER_OUT_EP,
  USBD_EP_TYPE_BULK,
  LOBYTE(PRINTER_DATA_FS_MAX_PACKET_SIZE),
  HIBYTE(PRINTER_DATA_FS_MAX_PACKET_SIZE),
  0x00U,

  // Bulk IN Endpoint Descriptor
  0x07U,
  USB_DESC_TYPE_ENDPOINT,
  PRINTER_IN_EP,
  USBD_EP_TYPE_BULK,
  LOBYTE(PRINTER_DATA_FS_MAX_PACKET_SIZE),
  HIBYTE(PRINTER_DATA_FS_MAX_PACKET_SIZE),
  0x00U
};

__ALIGN_BEGIN static uint8_t USBD_PRINTER_CfgHSDesc[USB_PRINTER_CONFIG_DESC_SIZ] __ALIGN_END =
{
  0x09U,
  USB_DESC_TYPE_CONFIGURATION,
  LOBYTE(USB_PRINTER_CONFIG_DESC_SIZ),
  HIBYTE(USB_PRINTER_CONFIG_DESC_SIZ),
  0x01U,
  0x01U,
  0x00U,
  0xC0U,
  0x32U,

  0x09U,
  USB_DESC_TYPE_INTERFACE,
  0x00U,
  0x00U,
  0x02U,
  0x07U,
  0x01U,
  0x02U,
  0x00U,

  0x07U,
  USB_DESC_TYPE_ENDPOINT,
  PRINTER_OUT_EP,
  USBD_EP_TYPE_BULK,
  LOBYTE(PRINTER_DATA_HS_MAX_PACKET_SIZE),
  HIBYTE(PRINTER_DATA_HS_MAX_PACKET_SIZE),
  0x00U,

  0x07U,
  USB_DESC_TYPE_ENDPOINT,
  PRINTER_IN_EP,
  USBD_EP_TYPE_BULK,
  LOBYTE(PRINTER_DATA_HS_MAX_PACKET_SIZE),
  HIBYTE(PRINTER_DATA_HS_MAX_PACKET_SIZE),
  0x00U
};

__ALIGN_BEGIN static uint8_t USBD_PRINTER_OtherSpeedCfgDesc[USB_PRINTER_CONFIG_DESC_SIZ] __ALIGN_END =
{
  0x09U,
  USB_DESC_TYPE_OTHER_SPEED_CONFIGURATION,
  LOBYTE(USB_PRINTER_CONFIG_DESC_SIZ),
  HIBYTE(USB_PRINTER_CONFIG_DESC_SIZ),
  0x01U,
  0x01U,
  0x00U,
  0xC0U,
  0x32U,

  0x09U,
  USB_DESC_TYPE_INTERFACE,
  0x00U,
  0x00U,
  0x02U,
  0x07U,
  0x01U,
  0x02U,
  0x00U,

  0x07U,
  USB_DESC_TYPE_ENDPOINT,
  PRINTER_OUT_EP,
  USBD_EP_TYPE_BULK,
  LOBYTE(PRINTER_DATA_FS_MAX_PACKET_SIZE),
  HIBYTE(PRINTER_DATA_FS_MAX_PACKET_SIZE),
  0x00U,

  0x07U,
  USB_DESC_TYPE_ENDPOINT,
  PRINTER_IN_EP,
  USBD_EP_TYPE_BULK,
  LOBYTE(PRINTER_DATA_FS_MAX_PACKET_SIZE),
  HIBYTE(PRINTER_DATA_FS_MAX_PACKET_SIZE),
  0x00U
};

__ALIGN_BEGIN static uint8_t USBD_PRINTER_DeviceQualifierDesc[USB_LEN_DEV_QUALIFIER_DESC] __ALIGN_END =
{
  USB_LEN_DEV_QUALIFIER_DESC,
  USB_DESC_TYPE_DEVICE_QUALIFIER,
  0x00U,
  0x02U,
  0x00U,
  0x00U,
  0x00U,
  USB_MAX_EP0_SIZE,
  0x01U,
  0x00U
};

/*
- USBD_PRINTER_Init：在Host选择Configuration后初始化Printer Class
- 1. 根据USB速度打开Bulk IN和Bulk OUT端点
- 2. 分配并清零Printer运行对象
- 3. 调用应用接口初始化接收和发送缓冲区
- 4. 使能第一次Bulk OUT接收
- 入参：
- pdev：USB Device协议栈对象
- cfgidx：Host选择的Configuration值，当前只有Configuration 1
- 返回值：
- USBD_OK：Printer Class初始化成功
- USBD_FAIL：端点、内存、接口或接收初始化失败
*/
static uint8_t USBD_PRINTER_Init(USBD_HandleTypeDef *pdev, uint8_t cfgidx)
{
  USBD_PRINTER_HandleTypeDef *hprinter; // Printer Class运行对象
  uint16_t packet_size;                 // 当前USB速度对应的Bulk最大包长

  UNUSED(cfgidx);

  packet_size = (pdev->dev_speed == USBD_SPEED_HIGH) ? PRINTER_DATA_HS_MAX_PACKET_SIZE : PRINTER_DATA_FS_MAX_PACKET_SIZE;

  if (USBD_LL_OpenEP(pdev, PRINTER_IN_EP, USBD_EP_TYPE_BULK, packet_size) != USBD_OK)
  {
    return USBD_FAIL;
  }
  pdev->ep_in[PRINTER_IN_EP & 0x0FU].is_used = 1U;

  if (USBD_LL_OpenEP(pdev, PRINTER_OUT_EP, USBD_EP_TYPE_BULK, packet_size) != USBD_OK)
  {
    (void)USBD_LL_CloseEP(pdev, PRINTER_IN_EP);
    pdev->ep_in[PRINTER_IN_EP & 0x0FU].is_used = 0U;
    return USBD_FAIL;
  }
  pdev->ep_out[PRINTER_OUT_EP & 0x0FU].is_used = 1U;

  pdev->pClassData = USBD_malloc(sizeof(USBD_PRINTER_HandleTypeDef));
  if (pdev->pClassData == NULL)
  {
    (void)USBD_LL_CloseEP(pdev, PRINTER_OUT_EP);
    (void)USBD_LL_CloseEP(pdev, PRINTER_IN_EP);
    pdev->ep_out[PRINTER_OUT_EP & 0x0FU].is_used = 0U;
    pdev->ep_in[PRINTER_IN_EP & 0x0FU].is_used = 0U;
    return USBD_FAIL;
  }

  hprinter = (USBD_PRINTER_HandleTypeDef *)pdev->pClassData;
  hprinter->RxBuffer = NULL;
  hprinter->TxBuffer = NULL;
  hprinter->RxLength = 0U;
  hprinter->TxLength = 0U;
  hprinter->TxState = 0U;
  hprinter->RxState = 0U;
  hprinter->AltSetting = 0U;

  if ((pdev->pUserData == NULL) || (((USBD_PRINTER_ItfTypeDef *)pdev->pUserData)->Init() != (int8_t)USBD_OK))
  {
    USBD_free(pdev->pClassData);
    pdev->pClassData = NULL;
    (void)USBD_LL_CloseEP(pdev, PRINTER_OUT_EP);
    (void)USBD_LL_CloseEP(pdev, PRINTER_IN_EP);
    pdev->ep_out[PRINTER_OUT_EP & 0x0FU].is_used = 0U;
    pdev->ep_in[PRINTER_IN_EP & 0x0FU].is_used = 0U;
    return USBD_FAIL;
  }

  if ((hprinter->RxBuffer == NULL) || (USBD_PRINTER_ReceivePacket(pdev) != USBD_OK))
  {
    ((USBD_PRINTER_ItfTypeDef *)pdev->pUserData)->DeInit();
    USBD_free(pdev->pClassData);
    pdev->pClassData = NULL;
    (void)USBD_LL_CloseEP(pdev, PRINTER_OUT_EP);
    (void)USBD_LL_CloseEP(pdev, PRINTER_IN_EP);
    pdev->ep_out[PRINTER_OUT_EP & 0x0FU].is_used = 0U;
    pdev->ep_in[PRINTER_IN_EP & 0x0FU].is_used = 0U;
    return USBD_FAIL;
  }

  return USBD_OK;
}

/*
- USBD_PRINTER_DeInit：关闭Printer Class并释放运行资源
- 1. 关闭Bulk IN和Bulk OUT端点
- 2. 调用应用接口反初始化函数
- 3. 释放Printer运行对象并清空指针
- 入参：
- pdev：USB Device协议栈对象
- cfgidx：正在释放的Configuration值
- 返回值：
- USBD_OK：反初始化完成
*/
static uint8_t USBD_PRINTER_DeInit(USBD_HandleTypeDef *pdev, uint8_t cfgidx)
{
  UNUSED(cfgidx);

  (void)USBD_LL_CloseEP(pdev, PRINTER_IN_EP);
  (void)USBD_LL_CloseEP(pdev, PRINTER_OUT_EP);
  pdev->ep_in[PRINTER_IN_EP & 0x0FU].is_used = 0U;
  pdev->ep_out[PRINTER_OUT_EP & 0x0FU].is_used = 0U;

  if (pdev->pClassData != NULL)
  {
    if (pdev->pUserData != NULL)
    {
      ((USBD_PRINTER_ItfTypeDef *)pdev->pUserData)->DeInit();
    }
    USBD_free(pdev->pClassData);
    pdev->pClassData = NULL;
  }

  return USBD_OK;
}

/*
- USBD_PRINTER_Setup：处理Printer Interface收到的标准请求和类请求
- 1. 区分Class Request与Standard Request
- 2. 为GET_DEVICE_ID返回IEEE 1284 Device ID
- 3. 为GET_PORT_STATUS返回1字节打印机状态
- 4. 为SOFT_RESET复位应用状态和Bulk管道
- 5. 处理GET_INTERFACE与SET_INTERFACE
- 入参：
- pdev：USB Device协议栈对象
- req：已经解析的8字节Setup Packet
- 返回值：
- USBD_OK：请求已处理
- USBD_FAIL：请求类型、参数或回调无效，EP0进入STALL
*/
static uint8_t USBD_PRINTER_Setup(USBD_HandleTypeDef *pdev, USBD_SetupReqTypedef *req)
{
  USBD_PRINTER_ItfTypeDef *fops;       // Printer应用回调表
  USBD_PRINTER_HandleTypeDef *hprinter; // Printer运行对象
  uint8_t *device_id;                   // IEEE 1284 Device ID缓冲区
  uint16_t device_id_length;            // Device ID总长度，包含前两个长度字节

  fops = (USBD_PRINTER_ItfTypeDef *)pdev->pUserData;
  hprinter = (USBD_PRINTER_HandleTypeDef *)pdev->pClassData;

  if (fops == NULL)
  {
    USBD_CtlError(pdev, req);
    return USBD_FAIL;
  }

  switch (req->bmRequest & USB_REQ_TYPE_MASK)
  {
    case USB_REQ_TYPE_CLASS:
      switch (req->bRequest)
      {
        case PRINTER_GET_DEVICE_ID:
          if ((req->bmRequest != 0xA1U) || (req->wValue != 0U) || (req->wIndex != 0U) || (req->wLength == 0U))
          {
            USBD_CtlError(pdev, req);
            return USBD_FAIL;
          }
          device_id = fops->GetDeviceID(&device_id_length);
          if ((device_id == NULL) || (device_id_length < 2U))
          {
            USBD_CtlError(pdev, req);
            return USBD_FAIL;
          }
          (void)USBD_CtlSendData(pdev, device_id, MIN(device_id_length, req->wLength));
          break;

        case PRINTER_GET_PORT_STATUS:
          if ((req->bmRequest != 0xA1U) || (req->wValue != 0U) || (req->wIndex != 0U) || (req->wLength != 1U))
          {
            USBD_CtlError(pdev, req);
            return USBD_FAIL;
          }
          USBD_PRINTER_PortStatusBuffer = fops->GetPortStatus();
          (void)USBD_CtlSendData(pdev, &USBD_PRINTER_PortStatusBuffer, 1U);
          break;

        case PRINTER_SOFT_RESET:
          if ((req->bmRequest != 0x21U) || (req->wValue != 0U) || (req->wIndex != 0U) || (req->wLength != 0U))
          {
            USBD_CtlError(pdev, req);
            return USBD_FAIL;
          }
          if ((fops->SoftReset() != (int8_t)USBD_OK) || (USBD_PRINTER_ResetPipes(pdev) != USBD_OK))
          {
            USBD_CtlError(pdev, req);
            return USBD_FAIL;
          }
          break;

        default:
          USBD_CtlError(pdev, req);
          return USBD_FAIL;
      }
      break;

    case USB_REQ_TYPE_STANDARD:
      switch (req->bRequest)
      {
        case USB_REQ_GET_INTERFACE:
          if ((hprinter == NULL) || (req->wValue != 0U) || (req->wLength != 1U))
          {
            USBD_CtlError(pdev, req);
            return USBD_FAIL;
          }
          (void)USBD_CtlSendData(pdev, &hprinter->AltSetting, 1U);
          break;

        case USB_REQ_SET_INTERFACE:
          if ((hprinter == NULL) || (req->wValue != 0U) || (req->wLength != 0U))
          {
            USBD_CtlError(pdev, req);
            return USBD_FAIL;
          }
          hprinter->AltSetting = 0U;
          break;

        default:
          USBD_CtlError(pdev, req);
          return USBD_FAIL;
      }
      break;

    default:
      USBD_CtlError(pdev, req);
      return USBD_FAIL;
  }

  return USBD_OK;
}

/*
- USBD_PRINTER_DataIn：处理Printer Bulk IN发送完成事件
- 1. 检查发送长度是否恰好为最大包长的整数倍
- 2. 必要时发送ZLP终止本次Bulk传输
- 3. 整个传输完成后将TxState恢复为空闲
- 入参：
- pdev：USB Device协议栈对象
- epnum：完成发送的IN端点编号
- 返回值：
- USBD_OK：完成事件已处理
- USBD_FAIL：Printer运行对象无效
*/
static uint8_t USBD_PRINTER_DataIn(USBD_HandleTypeDef *pdev, uint8_t epnum)
{
  USBD_PRINTER_HandleTypeDef *hprinter; // Printer运行对象
  PCD_HandleTypeDef *hpcd;              // USB_OTG_FS硬件PCD对象

  hprinter = (USBD_PRINTER_HandleTypeDef *)pdev->pClassData;
  hpcd = (PCD_HandleTypeDef *)pdev->pData;

  if (hprinter == NULL)
  {
    return USBD_FAIL;
  }

  if ((pdev->ep_in[epnum].total_length > 0U) && ((pdev->ep_in[epnum].total_length % hpcd->IN_ep[epnum].maxpacket) == 0U))
  {
    pdev->ep_in[epnum].total_length = 0U;
    (void)USBD_LL_Transmit(pdev, epnum, NULL, 0U);
  }
  else
  {
    hprinter->TxState = 0U;
  }

  return USBD_OK;
}

/*
- USBD_PRINTER_DataOut：将Bulk OUT收到的数据交给Printer应用接口
- 1. 从底层读取本次实际接收长度
- 2. 调用应用层Receive回调处理数据
- 3. Receive回调负责在处理完成后重新使能下一次接收
- 入参：
- pdev：USB Device协议栈对象
- epnum：收到数据的OUT端点编号
- 返回值：
- USBD_OK：数据已交给应用接口
- USBD_FAIL：运行对象或应用接口无效
*/
static uint8_t USBD_PRINTER_DataOut(USBD_HandleTypeDef *pdev, uint8_t epnum)
{
  USBD_PRINTER_HandleTypeDef *hprinter; // Printer运行对象
  USBD_PRINTER_ItfTypeDef *fops;        // Printer应用回调表

  hprinter = (USBD_PRINTER_HandleTypeDef *)pdev->pClassData;
  fops = (USBD_PRINTER_ItfTypeDef *)pdev->pUserData;

  if ((hprinter == NULL) || (fops == NULL))
  {
    return USBD_FAIL;
  }

  hprinter->RxLength = USBD_LL_GetRxDataSize(pdev, epnum);
  return (uint8_t)fops->Receive(hprinter->RxBuffer, &hprinter->RxLength);
}

/*
- USBD_PRINTER_ResetPipes：将Printer Bulk管道恢复到可收发的默认状态
- 1. 清空Bulk IN和Bulk OUT FIFO
- 2. 清除两个端点可能存在的STALL
- 3. 清零Printer收发状态
- 4. 在已配置且有接收缓冲区时重新使能Bulk OUT
- 入参：
- pdev：USB Device协议栈对象
- 返回值：
- USBD_OK：管道已恢复
- USBD_FAIL：重新使能Bulk OUT失败
*/
static uint8_t USBD_PRINTER_ResetPipes(USBD_HandleTypeDef *pdev)
{
  USBD_PRINTER_HandleTypeDef *hprinter; // Printer运行对象

  hprinter = (USBD_PRINTER_HandleTypeDef *)pdev->pClassData;

  if (hprinter == NULL)
  {
    return USBD_OK;
  }

  (void)USBD_LL_FlushEP(pdev, PRINTER_IN_EP);
  (void)USBD_LL_FlushEP(pdev, PRINTER_OUT_EP);

  if (USBD_LL_IsStallEP(pdev, PRINTER_IN_EP) != 0U)
  {
    (void)USBD_LL_ClearStallEP(pdev, PRINTER_IN_EP);
  }
  if (USBD_LL_IsStallEP(pdev, PRINTER_OUT_EP) != 0U)
  {
    (void)USBD_LL_ClearStallEP(pdev, PRINTER_OUT_EP);
  }

  hprinter->TxState = 0U;
  hprinter->RxState = 0U;
  hprinter->TxLength = 0U;
  hprinter->RxLength = 0U;

  if ((pdev->dev_state == USBD_STATE_CONFIGURED) && (hprinter->RxBuffer != NULL))
  {
    return USBD_PRINTER_ReceivePacket(pdev);
  }

  return USBD_OK;
}

/*
- USBD_PRINTER_GetHSCfgDesc：返回High Speed Printer配置描述符
- 1. 写出描述符总长度
- 2. 返回High Speed描述符数组地址
- 入参：
- length：用于返回描述符总长度
- 返回值：
- High Speed Printer配置描述符地址
*/
static uint8_t *USBD_PRINTER_GetHSCfgDesc(uint16_t *length)
{
  *length = sizeof(USBD_PRINTER_CfgHSDesc);
  return USBD_PRINTER_CfgHSDesc;
}

/*
- USBD_PRINTER_GetFSCfgDesc：返回Full Speed Printer配置描述符
- 1. 写出描述符总长度
- 2. 返回Full Speed描述符数组地址
- 入参：
- length：用于返回描述符总长度
- 返回值：
- Full Speed Printer配置描述符地址
*/
static uint8_t *USBD_PRINTER_GetFSCfgDesc(uint16_t *length)
{
  *length = sizeof(USBD_PRINTER_CfgFSDesc);
  return USBD_PRINTER_CfgFSDesc;
}

/*
- USBD_PRINTER_GetOtherSpeedCfgDesc：返回Other Speed Printer配置描述符
- 1. 写出描述符总长度
- 2. 返回Other Speed描述符数组地址
- 入参：
- length：用于返回描述符总长度
- 返回值：
- Other Speed Printer配置描述符地址
*/
static uint8_t *USBD_PRINTER_GetOtherSpeedCfgDesc(uint16_t *length)
{
  *length = sizeof(USBD_PRINTER_OtherSpeedCfgDesc);
  return USBD_PRINTER_OtherSpeedCfgDesc;
}

/*
- USBD_PRINTER_GetDeviceQualifierDescriptor：返回Device Qualifier描述符
- 1. 写出描述符长度
- 2. 返回Device Qualifier描述符数组地址
- 入参：
- length：用于返回描述符长度
- 返回值：
- Device Qualifier描述符地址
*/
static uint8_t *USBD_PRINTER_GetDeviceQualifierDescriptor(uint16_t *length)
{
  *length = sizeof(USBD_PRINTER_DeviceQualifierDesc);
  return USBD_PRINTER_DeviceQualifierDesc;
}

/*
- USBD_PRINTER_RegisterInterface：把Printer应用回调表注册到USB Device对象
- 1. 检查USB对象和回调表是否有效
- 2. 将回调表保存到pdev->pUserData
- 入参：
- pdev：USB Device协议栈对象
- fops：Printer应用回调表
- 返回值：
- USBD_OK：注册成功
- USBD_FAIL：参数无效
*/
uint8_t USBD_PRINTER_RegisterInterface(USBD_HandleTypeDef *pdev, USBD_PRINTER_ItfTypeDef *fops)
{
  if ((pdev == NULL) || (fops == NULL))
  {
    return USBD_FAIL;
  }

  pdev->pUserData = fops;
  return USBD_OK;
}

/*
- USBD_PRINTER_SetTxBuffer：设置下一次Bulk IN发送使用的缓冲区和长度
- 1. 获取Printer运行对象
- 2. 保存发送缓冲区地址与数据长度
- 入参：
- pdev：USB Device协议栈对象
- buffer：待发送数据缓冲区
- length：待发送字节数
- 返回值：
- USBD_OK：设置成功
- USBD_FAIL：运行对象或缓冲区无效
*/
uint8_t USBD_PRINTER_SetTxBuffer(USBD_HandleTypeDef *pdev, uint8_t *buffer, uint16_t length)
{
  USBD_PRINTER_HandleTypeDef *hprinter; // Printer运行对象

  if ((pdev == NULL) || (buffer == NULL))
  {
    return USBD_FAIL;
  }

  hprinter = (USBD_PRINTER_HandleTypeDef *)pdev->pClassData;
  if (hprinter == NULL)
  {
    return USBD_FAIL;
  }

  hprinter->TxBuffer = buffer;
  hprinter->TxLength = length;
  return USBD_OK;
}

/*
- USBD_PRINTER_SetRxBuffer：设置Bulk OUT接收使用的缓冲区
- 1. 获取Printer运行对象
- 2. 保存接收缓冲区地址
- 入参：
- pdev：USB Device协议栈对象
- buffer：接收数据缓冲区
- 返回值：
- USBD_OK：设置成功
- USBD_FAIL：运行对象或缓冲区无效
*/
uint8_t USBD_PRINTER_SetRxBuffer(USBD_HandleTypeDef *pdev, uint8_t *buffer)
{
  USBD_PRINTER_HandleTypeDef *hprinter; // Printer运行对象

  if ((pdev == NULL) || (buffer == NULL))
  {
    return USBD_FAIL;
  }

  hprinter = (USBD_PRINTER_HandleTypeDef *)pdev->pClassData;
  if (hprinter == NULL)
  {
    return USBD_FAIL;
  }

  hprinter->RxBuffer = buffer;
  return USBD_OK;
}

/*
- USBD_PRINTER_ReceivePacket：使能Printer Bulk OUT接收下一包数据
- 1. 检查Printer运行对象和接收缓冲区
- 2. 根据当前USB速度选择最大包长
- 3. 调用底层驱动准备Bulk OUT接收
- 入参：
- pdev：USB Device协议栈对象
- 返回值：
- USBD_OK：已经准备接收
- USBD_FAIL：对象、缓冲区或底层驱动无效
*/
uint8_t USBD_PRINTER_ReceivePacket(USBD_HandleTypeDef *pdev)
{
  USBD_PRINTER_HandleTypeDef *hprinter; // Printer运行对象
  uint16_t packet_size;                 // 当前速度对应的Bulk最大包长

  if (pdev == NULL)
  {
    return USBD_FAIL;
  }

  hprinter = (USBD_PRINTER_HandleTypeDef *)pdev->pClassData;
  if ((hprinter == NULL) || (hprinter->RxBuffer == NULL))
  {
    return USBD_FAIL;
  }

  packet_size = (pdev->dev_speed == USBD_SPEED_HIGH) ? PRINTER_DATA_HS_MAX_PACKET_SIZE : PRINTER_DATA_FS_MAX_PACKET_SIZE;
  return (uint8_t)USBD_LL_PrepareReceive(pdev, PRINTER_OUT_EP, hprinter->RxBuffer, packet_size);
}

/*
- USBD_PRINTER_TransmitPacket：启动一次Printer Bulk IN异步发送
- 1. 检查Printer运行对象、发送缓冲区和发送状态
- 2. 将TxState设置为忙
- 3. 调用底层驱动启动Bulk IN发送
- 入参：
- pdev：USB Device协议栈对象
- 返回值：
- USBD_OK：成功启动发送
- USBD_BUSY：上一轮发送尚未完成
- USBD_FAIL：对象、缓冲区或底层驱动无效
*/
uint8_t USBD_PRINTER_TransmitPacket(USBD_HandleTypeDef *pdev)
{
  USBD_PRINTER_HandleTypeDef *hprinter; // Printer运行对象
  USBD_StatusTypeDef status;             // 底层发送启动结果

  if (pdev == NULL)
  {
    return USBD_FAIL;
  }

  hprinter = (USBD_PRINTER_HandleTypeDef *)pdev->pClassData;
  if ((hprinter == NULL) || (hprinter->TxBuffer == NULL))
  {
    return USBD_FAIL;
  }
  if (hprinter->TxState != 0U)
  {
    return USBD_BUSY;
  }

  hprinter->TxState = 1U;
  pdev->ep_in[PRINTER_IN_EP & 0x0FU].total_length = hprinter->TxLength;
  status = USBD_LL_Transmit(pdev, PRINTER_IN_EP, hprinter->TxBuffer, hprinter->TxLength);
  if (status != USBD_OK)
  {
    hprinter->TxState = 0U;
  }

  return (uint8_t)status;
}
