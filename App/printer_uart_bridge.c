#include "printer_uart_bridge.h"

#include "escpos_char_filter.h"
#include "usb_text_printer.h"
#include "usb_device.h"
#include "usbd_printer_if.h"
#include "usart.h"

#include <stddef.h>
#include <string.h>

#define PRINTER_UART_BRIDGE_UART_TIMEOUT       1000U // UART阻塞发送最长等待时间，单位为毫秒
#define PRINTER_UART_BRIDGE_QUEUE_CAPACITY     8U    // USB原始包环形队列容量
#define PRINTER_UART_BRIDGE_UART_BUFFER_SIZE   (APP_PRINTER_RX_DATA_SIZE * 10U) // 包含格式展开的单包UART输出容量
#define PRINTER_UART_BRIDGE_EVENT_CAPACITY     ((APP_PRINTER_RX_DATA_SIZE / 3U) + 1U) // 单包最密集ESC =命令所需事件容量

typedef enum
{
    PRINTER_UART_BRIDGE_READY = 0,  // 可接收USB包，主循环可从队列取包
    PRINTER_UART_BRIDGE_PROCESSING, // 主循环正在过滤或发送队首包
    PRINTER_UART_BRIDGE_ERROR       // UART或OUT重新使能失败，需要USB Reset恢复
} PrinterUartBridgeStateTypeDef;

static volatile PrinterUartBridgeStateTypeDef PrinterUartBridgeState; // Bridge状态机
static uint8_t PrinterUartBridgeUsbQueue[PRINTER_UART_BRIDGE_QUEUE_CAPACITY][APP_PRINTER_RX_DATA_SIZE]; // USB原始包环形队列
static uint16_t PrinterUartBridgeUsbQueueLength[PRINTER_UART_BRIDGE_QUEUE_CAPACITY]; // 每个队列槽位的有效长度
static volatile uint8_t PrinterUartBridgeQueueHead;  // USB回调写入槽位下标
static volatile uint8_t PrinterUartBridgeQueueTail;  // 主循环读取槽位下标
static volatile uint8_t PrinterUartBridgeQueueCount; // 当前有效包数，范围0～QUEUE_CAPACITY
static volatile uint8_t PrinterUartBridgeQueueHighWatermark; // 启动以来队列达到过的最大包数

static uint8_t PrinterUartBridgeUartBuffer[PRINTER_UART_BRIDGE_UART_BUFFER_SIZE]; // 格式规范化后的UART输出缓冲区
static EscPosCharFilterEventType PrinterUartBridgeEvents[PRINTER_UART_BRIDGE_EVENT_CAPACITY]; // 保持字符相对顺序的Job边界事件
static EscPosCharFilterTypeDef PrinterUartBridgeFilter; // 跨USB包保存命令、编码和排版状态的ESC/POS过滤器

static volatile uint32_t PrinterUartBridgeResetGeneration; // Reset代次，每次Reset加1
static volatile uint8_t PrinterUartBridgeFilterResetPending; // 过滤器待复位标志：0=无，1=主循环处理前复位

static volatile EscPosCharFilterStatusTypeDef PrinterUartBridgeLastFilterStatus; // 最近一次过滤结果
static volatile uint8_t PrinterUartBridgeLastUnsupportedPrefix; // 最近一次未知命令前缀
static volatile uint8_t PrinterUartBridgeLastUnsupportedOpcode; // 最近一次未知命令码
static volatile uint16_t PrinterUartBridgeLastUartOutputLength; // 最近一包通过UART输出的字节数
static volatile uint16_t PrinterUartBridgeLastEventCount; // 最近一包识别到的任务边界事件数
static volatile UsbTextPrinter_Status PrinterUartBridgeLastPrintStatus; // 最近一次字符打印应用返回状态

static volatile uint32_t PrinterUartBridgeUsbPacketCount;   // 启动以来成功入队的USB包数
static volatile uint32_t PrinterUartBridgeUsbInputByteCount; // 启动以来成功入队的USB原始字节数
static volatile uint32_t PrinterUartBridgeUartOutputByteCount; // 启动以来成功输出的UART字节数
static volatile uint32_t PrinterUartBridgeFilterErrorCount; // 启动以来过滤失败次数
static volatile uint32_t PrinterUartBridgeUartErrorCount;   // 启动以来UART发送失败次数
static volatile uint32_t PrinterUartBridgeUsbErrorCount;    // 启动以来队列或OUT重新使能失败次数
static volatile uint32_t PrinterUartBridgePrintErrorCount;  // 启动以来字符打印应用处理失败次数

/*
- PrinterUartBridge_ProcessFilteredOutput：按原始顺序提交过滤字符和任务边界事件
- 1. 检查事件输出偏移是否单调且没有越过字符缓冲区
- 2. 先提交每个事件之前的字符片段
- 3. 在对应偏移调用任务开始或任务结束接口
- 4. 最后提交末尾没有事件跟随的字符片段
- 入参：
- output：过滤后的ASCII、GBK及CRLF字节
- output_length：过滤字符总字节数
- events：带字符输出偏移的任务边界事件数组
- event_count：事件数组有效元素数量
- 返回值：
- USB_TEXT_PRINTER_STATUS_OK：全部字符和事件处理完成
- USB_TEXT_PRINTER_STATUS_INVALID_ARGUMENT：事件偏移或类型非法
- 其他：字符打印应用返回的查字库、机芯或任务状态错误
*/
static UsbTextPrinter_Status PrinterUartBridge_ProcessFilteredOutput(const uint8_t *output, uint16_t output_length, const EscPosCharFilterEventType *events, uint16_t event_count)
{
    uint16_t event_index;       // 当前处理的任务边界事件下标
    uint16_t consumed_offset;   // 已经提交给字符打印应用的输出偏移
    uint16_t segment_length;    // 当前事件之前需要提交的字符片段长度
    UsbTextPrinter_Status status;// 字符打印应用返回状态

    if (((output_length > 0U) && (output == NULL)) || ((event_count > 0U) && (events == NULL)))
    {
        return USB_TEXT_PRINTER_STATUS_INVALID_ARGUMENT;
    }

    consumed_offset = 0U;
    for (event_index = 0U; event_index < event_count; event_index++)
    {
        if ((events[event_index].output_offset < consumed_offset) || (events[event_index].output_offset > output_length))
        {
            return USB_TEXT_PRINTER_STATUS_INVALID_ARGUMENT;
        }

        segment_length = events[event_index].output_offset - consumed_offset;
        if (segment_length > 0U)
        {
            status = UsbTextPrinter_ConsumeData(&output[consumed_offset], segment_length);
            if (status != USB_TEXT_PRINTER_STATUS_OK)
            {
                return status;
            }
        }

        if (events[event_index].type == ESCPOS_CHAR_FILTER_EVENT_JOB_START)
        {
            status = UsbTextPrinter_BeginJob();
        }
        else if (events[event_index].type == ESCPOS_CHAR_FILTER_EVENT_JOB_END)
        {
            status = UsbTextPrinter_EndJob();
        }
        else
        {
            return USB_TEXT_PRINTER_STATUS_INVALID_ARGUMENT;
        }

        if (status != USB_TEXT_PRINTER_STATUS_OK)
        {
            return status;
        }
        consumed_offset = events[event_index].output_offset;
    }

    if (consumed_offset < output_length)
    {
        status = UsbTextPrinter_ConsumeData(&output[consumed_offset], output_length - consumed_offset);
        if (status != USB_TEXT_PRINTER_STATUS_OK)
        {
            return status;
        }
    }
    return USB_TEXT_PRINTER_STATUS_OK;
}

/*
- PrinterUartBridge_Init：在USB启动前初始化环形队列、过滤器和诊断计数器
- 1. 清空队列下标、包数和队列长度
- 2. 初始化ESC/POS过滤器和Reset代次
- 3. 清空累计计数器及最近一次错误记录
- 4. 将Bridge切换到READY
- 入参：
- 无
- 返回值：
- 无
*/
void PrinterUartBridge_Init(void)
{
    (void)memset(PrinterUartBridgeUsbQueueLength, 0, sizeof(PrinterUartBridgeUsbQueueLength));
    PrinterUartBridgeQueueHead = 0U;
    PrinterUartBridgeQueueTail = 0U;
    PrinterUartBridgeQueueCount = 0U;
    PrinterUartBridgeQueueHighWatermark = 0U;

    PrinterUartBridgeResetGeneration = 0U;
    PrinterUartBridgeFilterResetPending = 0U;
    PrinterUartBridgeLastFilterStatus = ESCPOS_CHAR_FILTER_STATUS_OK;
    PrinterUartBridgeLastUnsupportedPrefix = 0U;
    PrinterUartBridgeLastUnsupportedOpcode = 0U;
    PrinterUartBridgeLastUartOutputLength = 0U;
    PrinterUartBridgeLastEventCount = 0U;
    PrinterUartBridgeLastPrintStatus = USB_TEXT_PRINTER_STATUS_OK;

    PrinterUartBridgeUsbPacketCount = 0U;
    PrinterUartBridgeUsbInputByteCount = 0U;
    PrinterUartBridgeUartOutputByteCount = 0U;
    PrinterUartBridgeFilterErrorCount = 0U;
    PrinterUartBridgeUartErrorCount = 0U;
    PrinterUartBridgeUsbErrorCount = 0U;
    PrinterUartBridgePrintErrorCount = 0U;

    EscPosCharFilter_Init(&PrinterUartBridgeFilter);
    PrinterUartBridgeState = PRINTER_UART_BRIDGE_READY;
}

/*
- PrinterUartBridge_HasPendingPackets：原子查询环形队列中是否还有未处理USB原始包
- 1. 保存当前中断屏蔽状态并进入极短临界区
- 2. 读取由USB回调写入、主循环消费的队列包数
- 3. 恢复进入函数前的中断屏蔽状态
- 入参：
- 无
- 返回值：
- 1：至少还有一包USB数据未过滤，本地按键任务必须等待
- 0：当前USB原始包队列为空
*/
uint8_t PrinterUartBridge_HasPendingPackets(void)
{
    uint32_t interrupt_state; // 进入临界区前的PRIMASK值
    uint8_t has_pending;      // 队列查询结果：0为空，1为仍有待处理包

    interrupt_state = __get_PRIMASK();
    __disable_irq();
    has_pending = (PrinterUartBridgeQueueCount > 0U) ? 1U : 0U;
    __set_PRIMASK(interrupt_state);
    return has_pending;
}

/*
- PrinterUartBridge_OnUsbPacket：在USB DataOut中断调用链中把一包数据放入环形队列
- 1. 检查输入指针、长度、Bridge状态和队列剩余容量
- 2. 将USB接收缓冲区快速复制到队列Head槽位
- 3. 更新队列下标、累计字节数和高水位
- 4. 队列未满时立即重新使能Bulk OUT；队列满时暂不使能，让Host通过NAK背压等待
- 入参：
- buffer：USB Printer Class接收缓冲区，回调返回后仍由USB层复用
- length：本包实际字节数，不得超过Full Speed Bulk最大包长
- 返回值：
- USBD_OK：本包已入队，下一次OUT已使能或队列已满并主动背压
- USBD_BUSY：队列已满或Bridge正在错误状态，本包不能接收
- USBD_FAIL：参数无效或重新使能Bulk OUT失败
*/
uint8_t PrinterUartBridge_OnUsbPacket(uint8_t *buffer, uint16_t length)
{
    uint8_t usb_status; // 重新使能Bulk OUT的结果
    uint8_t queue_head; // 本次写入使用的Head槽位

    if ((buffer == NULL) || (length == 0U) || (length > APP_PRINTER_RX_DATA_SIZE))
    {
        PrinterUartBridgeUsbErrorCount++;
        return USBD_FAIL;
    }

    if ((PrinterUartBridgeState == PRINTER_UART_BRIDGE_ERROR) ||
        (PrinterUartBridgeQueueCount >= PRINTER_UART_BRIDGE_QUEUE_CAPACITY))
    {
        PrinterUartBridgeUsbErrorCount++;
        return USBD_BUSY;
    }

    queue_head = PrinterUartBridgeQueueHead;
    (void)memcpy(PrinterUartBridgeUsbQueue[queue_head], buffer, length);
    PrinterUartBridgeUsbQueueLength[queue_head] = length;

    PrinterUartBridgeQueueHead = (uint8_t)((queue_head + 1U) % PRINTER_UART_BRIDGE_QUEUE_CAPACITY);
    PrinterUartBridgeQueueCount++;
    PrinterUartBridgeUsbPacketCount++;
    PrinterUartBridgeUsbInputByteCount += length;

    if (PrinterUartBridgeQueueCount > PrinterUartBridgeQueueHighWatermark)
    {
        PrinterUartBridgeQueueHighWatermark = PrinterUartBridgeQueueCount;
    }

    if (PrinterUartBridgeQueueCount < PRINTER_UART_BRIDGE_QUEUE_CAPACITY)
    {
        usb_status = USBD_PRINTER_ReceivePacket(&hUsbDeviceFS);
        if (usb_status != USBD_OK)
        {
            PrinterUartBridgeUsbErrorCount++;
            PrinterUartBridgeState = PRINTER_UART_BRIDGE_ERROR;
            return USBD_FAIL;
        }
    }

    return USBD_OK;
}

/*
- PrinterUartBridge_Process：从环形队列过滤一包ESC/POS数据并交给USB字符打印应用
- 1. 快速检查队列，进入短临界区接管队首包并记录Reset代次
- 2. 调用流式过滤器，保留跨包命令、GB18030字符、排版状态和任务边界
- 3. USART1诊断开启时发送过滤字符，串口错误只记录计数
- 4. 按输出偏移顺序把字符和任务事件提交给查字库、机芯打印应用
- 5. 过滤或打印失败时终止当前Job，但继续排空USB以便下一任务恢复
- 6. 处理完成后弹出队首；若队列此前已满，则重新使能Bulk OUT解除NAK背压
- 入参：
- 无
- 返回值：
- 无；运行结果保存在Bridge状态及累计诊断变量中
*/
void PrinterUartBridge_Process(void)
{
    uint32_t interrupt_state; // 进入临界区前的PRIMASK值
    uint32_t packet_generation; // 开始处理本包时的Reset代次
    uint16_t packet_length; // 当前待过滤USB包长度
    uint16_t output_length; // 当前过滤得到的UART字节数
    uint16_t event_count; // 当前过滤得到的Job边界事件数
    uint8_t queue_tail; // 当前处理的Tail槽位
    uint8_t queue_was_full; // 处理完成前队列是否为满，用于决定是否解除OUT背压
    uint8_t usb_status; // 重新使能Bulk OUT的结果
    uint8_t abort_print_job; // 过滤失败后在退出临界区再终止字符任务
    HAL_StatusTypeDef uart_status; // HAL UART发送结果
    EscPosCharFilterStatusTypeDef filter_status; // 本轮过滤结果
    UsbTextPrinter_Status print_status; // 过滤字符打印应用返回状态

    abort_print_job = 0U;

    if ((PrinterUartBridgeState != PRINTER_UART_BRIDGE_READY) || (PrinterUartBridgeQueueCount == 0U))
    {
        return;
    }

    interrupt_state = __get_PRIMASK();
    __disable_irq();

    if (PrinterUartBridgeFilterResetPending != 0U)
    {
        EscPosCharFilter_Reset(&PrinterUartBridgeFilter);
        PrinterUartBridgeFilterResetPending = 0U;
    }

    if ((PrinterUartBridgeState != PRINTER_UART_BRIDGE_READY) || (PrinterUartBridgeQueueCount == 0U))
    {
        __set_PRIMASK(interrupt_state);
        return;
    }

    queue_tail = PrinterUartBridgeQueueTail;
    packet_length = PrinterUartBridgeUsbQueueLength[queue_tail];
    packet_generation = PrinterUartBridgeResetGeneration;
    PrinterUartBridgeState = PRINTER_UART_BRIDGE_PROCESSING;

    __set_PRIMASK(interrupt_state);

    filter_status = EscPosCharFilter_Process(
        &PrinterUartBridgeFilter,
        PrinterUartBridgeUsbQueue[queue_tail],
        packet_length,
        PrinterUartBridgeUartBuffer,
        (uint16_t)sizeof(PrinterUartBridgeUartBuffer),
        &output_length,
        PrinterUartBridgeEvents,
        PRINTER_UART_BRIDGE_EVENT_CAPACITY,
        &event_count);

    interrupt_state = __get_PRIMASK();
    __disable_irq();

    if (PrinterUartBridgeResetGeneration != packet_generation)
    {
        __set_PRIMASK(interrupt_state);
        return;
    }

    PrinterUartBridgeLastFilterStatus = filter_status;
    PrinterUartBridgeLastUartOutputLength = output_length;
    PrinterUartBridgeLastEventCount = event_count;

    if (filter_status != ESCPOS_CHAR_FILTER_STATUS_OK)
    {
        PrinterUartBridgeLastUnsupportedPrefix = PrinterUartBridgeFilter.unsupported_prefix;
        PrinterUartBridgeLastUnsupportedOpcode = PrinterUartBridgeFilter.unsupported_opcode;
        PrinterUartBridgeFilterErrorCount++;
        EscPosCharFilter_Reset(&PrinterUartBridgeFilter);
        abort_print_job = 1U;
    }

    __set_PRIMASK(interrupt_state);

    if (abort_print_job != 0U)
    {
        UsbTextPrinter_AbortJob();
    }

    if ((USART1_DIAGNOSTICS_ENABLED != 0U) && (output_length > 0U))
    {
        uart_status = HAL_UART_Transmit(&huart1, PrinterUartBridgeUartBuffer, output_length, PRINTER_UART_BRIDGE_UART_TIMEOUT);
        if (uart_status != HAL_OK)
        {
            interrupt_state = __get_PRIMASK();
            __disable_irq();

            if (PrinterUartBridgeResetGeneration == packet_generation)
            {
                PrinterUartBridgeUartErrorCount++;
            }

            __set_PRIMASK(interrupt_state);
        }
    }

    if (filter_status == ESCPOS_CHAR_FILTER_STATUS_OK)
    {
        interrupt_state = __get_PRIMASK();
        __disable_irq();
        if (PrinterUartBridgeResetGeneration != packet_generation)
        {
            __set_PRIMASK(interrupt_state);
            return;
        }
        __set_PRIMASK(interrupt_state);

        print_status = PrinterUartBridge_ProcessFilteredOutput(PrinterUartBridgeUartBuffer, output_length, PrinterUartBridgeEvents, event_count);
        PrinterUartBridgeLastPrintStatus = print_status;
        if (print_status != USB_TEXT_PRINTER_STATUS_OK)
        {
            interrupt_state = __get_PRIMASK();
            __disable_irq();
            if (PrinterUartBridgeResetGeneration == packet_generation)
            {
                PrinterUartBridgePrintErrorCount++;
            }
            __set_PRIMASK(interrupt_state);
            UsbTextPrinter_AbortJob();
        }
    }

    interrupt_state = __get_PRIMASK();
    __disable_irq();

    if (PrinterUartBridgeResetGeneration != packet_generation)
    {
        __set_PRIMASK(interrupt_state);
        return;
    }

    queue_was_full = (PrinterUartBridgeQueueCount == PRINTER_UART_BRIDGE_QUEUE_CAPACITY) ? 1U : 0U;
    PrinterUartBridgeUsbQueueLength[queue_tail] = 0U;
    PrinterUartBridgeQueueTail = (uint8_t)((queue_tail + 1U) % PRINTER_UART_BRIDGE_QUEUE_CAPACITY);
    PrinterUartBridgeQueueCount--;
    PrinterUartBridgeUartOutputByteCount += output_length;
    PrinterUartBridgeState = PRINTER_UART_BRIDGE_READY;

    if (queue_was_full != 0U)
    {
        usb_status = USBD_PRINTER_ReceivePacket(&hUsbDeviceFS);
        if (usb_status != USBD_OK)
        {
            PrinterUartBridgeUsbErrorCount++;
            PrinterUartBridgeState = PRINTER_UART_BRIDGE_ERROR;
        }
    }

    __set_PRIMASK(interrupt_state);
}

/*
- PrinterUartBridge_Reset：响应USB Reset、重新配置或Printer SOFT_RESET
- 1. 增加Reset代次，使正在处理的旧队首自动失效
- 2. 清空环形队列下标、包数和所有槽位长度
- 3. 请求主循环在处理下一包前复位ESC/POS跨包状态
- 4. 恢复READY；实际端点重开由Printer Class ResetPipes负责
- 入参：
- 无
- 返回值：
- 无
*/
void PrinterUartBridge_Reset(void)
{
    uint32_t interrupt_state; // 进入临界区前的PRIMASK值

    interrupt_state = __get_PRIMASK();
    __disable_irq();

    PrinterUartBridgeResetGeneration++;
    PrinterUartBridgeQueueHead = 0U;
    PrinterUartBridgeQueueTail = 0U;
    PrinterUartBridgeQueueCount = 0U;
    (void)memset(PrinterUartBridgeUsbQueueLength, 0, sizeof(PrinterUartBridgeUsbQueueLength));
    PrinterUartBridgeFilterResetPending = 1U;
    PrinterUartBridgeLastUartOutputLength = 0U;
    PrinterUartBridgeLastEventCount = 0U;
    PrinterUartBridgeState = PRINTER_UART_BRIDGE_READY;
    UsbTextPrinter_RequestReset();

    __set_PRIMASK(interrupt_state);
}
