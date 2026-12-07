#include "uart_raster_printer.h"

#include "printer_uart_bridge.h"
#include "thermal_printer.h"
#include "usart.h"
#include "usb_text_printer.h"
#include "w25q128.h"
#include <string.h>

#define UART_RASTER_MAX_ROWS         8U    // 串口首测允许的单块行数
#define UART_RASTER_STORE_HEADER    10U    // 功能112命令体中m到yH的字节数
#define UART_RASTER_RX_CAPACITY    512U    // 环形队列槽位数，有效容量511字节，可接收完整首测序列
#define UART_RASTER_RX_TIMEOUT_MS 1000U    // 半条命令超时或收包故障后的静默时间
#define UART_RASTER_GAP_FLAG      0x100U   // 队列元素的第8位表示此字节之前存在超时静默
#define UART_TEXT_IDLE_MS           10U   // 连续字符静默10毫秒后提交末行，单字符也会自动打印
#define UART_RASTER_RX_ERRORS     (UART_FLAG_PE | UART_FLAG_FE | UART_FLAG_NE | UART_FLAG_ORE)

// 当前串口命令解析阶段
typedef enum
{
  UART_RASTER_WAIT_COMMAND, // 等待命令首字节
  UART_RASTER_WAIT_AT,      // 收到ESC，等待@
  UART_RASTER_WAIT_PAREN,   // 收到GS，等待(
  UART_RASTER_WAIT_L,       // 收到GS (，等待L
  UART_RASTER_WAIT_LENGTH_LOW,  // 收到GS ( L，等待pL
  UART_RASTER_WAIT_LENGTH_HIGH, // 已收到pL，等待pH
  UART_RASTER_READ_BODY,    // 按pL/pH消费命令体，包括不支持的命令体
  UART_TEXT_ALIGN,          // ESC a后的对齐参数
  UART_TEXT_BOLD,           // ESC E后的加粗参数
  UART_TEXT_SIZE,           // GS !后的宽高倍率
  UART_TEXT_FEED,           // ESC J后的走纸参数
  UART_TEXT_REVERSE_FEED    // ESC j后的退纸参数
} UartRasterParserState;

// 调试器可观察最近一次解析或打印结果
typedef enum
{
  UART_RASTER_IDLE,          // 等待命令
  UART_RASTER_BLOCK_READY,   // 功能112已缓存完整点阵
  UART_RASTER_PRINTED,       // 功能50已成功打印并消费图块
  UART_RASTER_INVALID_FRAME, // 命令或参数超出首测支持范围
  UART_RASTER_NO_BLOCK,      // 收到功能50时没有可打印图块
  UART_RASTER_USB_BUSY,      // USB有活动任务或待处理包，本次图块已丢弃
  UART_RASTER_RX_FAULT,      // 串口出错或软件队列满，等待线路静默后重新初始化
  UART_RASTER_RX_TIMEOUT,    // 半条命令接收超时，等待新的ESC @
  UART_RASTER_PRINT_FAILED   // 机芯打印失败，具体原因见g_raster_thermal_status
} UartRasterResult;

static volatile uint16_t g_raster_rx_queue[UART_RASTER_RX_CAPACITY]; // 低8位为数据，高位为接收间隔标志
static volatile uint16_t g_raster_rx_head; // 中断写入位置
static volatile uint16_t g_raster_rx_tail; // 主循环读取位置
static volatile uint32_t g_raster_last_rx_tick; // 串口最后一次接收或报错的毫秒时刻
static volatile uint8_t g_raster_rx_fault; // 1表示已丢失字节，暂停入队至线路静默

static UartRasterParserState g_raster_state; // 仅由主循环修改
static uint8_t g_raster_initialized; // 1表示已在命令边界收到ESC @
static uint16_t g_raster_body_length; // pL/pH声明的命令体长度
static uint16_t g_raster_body_offset; // 当前命令体已经消费的字节数
static uint8_t g_raster_body[UART_RASTER_STORE_HEADER + UART_RASTER_MAX_ROWS * FONT24_LINE_BYTES]; // 单块参数和点阵，短命令只复用开头
static uint16_t g_raster_ready_rows; // 0表示没有可打印图块，1至8表示已完整缓存的点行数
static volatile UartRasterResult g_raster_last_result; // 最近一次串口处理结果
static volatile ThermalPrinter_Status g_raster_thermal_status; // 最近一次机芯调用结果
static uint8_t g_uart_text[FONT24_LINE_DOTS / FONT24_ASCII_WIDTH]; // ASCII/GBK混合行，最多32字节
static uint16_t g_uart_text_length; // 当前行的有效字节数
static uint16_t g_uart_text_width; // 当前行的点宽，ASCII占12点，GBK占24点
static uint8_t g_uart_gbk_high; // 0表示无未完成字符，否则为等待低字节的GBK高字节
static uint8_t g_uart_text_bitmap[FONT24_HEIGHT][FONT24_LINE_BYTES]; // 主循环拥有的文字点阵
static volatile Font24_Status g_uart_font_status; // 最近一次查字库和排版的结果
static uint8_t g_uart_error_pending; // 1表示本轮解析出错，丢弃暂存文字后恢复接收
static uint8_t g_uart_align; // 0左对齐、1居中、2右对齐
static uint8_t g_uart_bold; // 1在字模右侧扩展一个点实现加粗
static uint8_t g_uart_scale_x = 1U; // 横向倍率，仅支持1或2
static uint8_t g_uart_scale_y = 1U; // 纵向倍率，仅支持1或2
static uint8_t g_uart_spacing = 6U; // 文本行后的走纸点数
static uint8_t g_uart_wrapped; // 满行已打印时吞掉紧随的LF，避免多空一行
static uint8_t g_uart_job_active; // 1表示App已独占机芯，禁止USB和按键穿插
static uint8_t g_uart_app_executing; // 1表示正在执行校验通过的App命令体
static uint8_t g_uart_app_status; // 0成功，3忙、4字库错、5机芯错、6命令错
static uint8_t g_uart_app_detail; // 字库或机芯错误枚举
static uint8_t g_uart_output_rows[8][FONT24_LINE_BYTES]; // 缩放输出分块，每次最多8点行

/*
- UartRasterPrinter_Feed：把纯走纸拆成最多8点行的安全功率任务。
- 1. 分块调用机芯；2. 首次失败即记录状态并停止。
- 入参：rows为走纸点行数，0表示无需走纸。
- 返回值：无；App错误写入g_uart_app_status/detail。
*/
static void UartRasterPrinter_Feed(uint16_t rows)
{
  if (g_uart_app_executing == 0U && g_uart_job_active == 0U) { g_uart_app_status = 0U; }
  if (UsbTextPrinter_IsBusy() || (!g_uart_job_active && PrinterUartBridge_HasPendingPackets()))
  {
    g_uart_app_status = 3U;
    g_raster_last_result = UART_RASTER_USB_BUSY;
    return;
  }
  while ((rows > 0U) && (g_uart_app_status == 0U))
  {
    uint16_t chunk = (rows > 8U) ? 8U : rows; // 本次走纸点行数
    g_raster_thermal_status = ThermalPrinter_FeedRows(chunk);
    if (g_raster_thermal_status != THERMAL_PRINTER_STATUS_OK)
    {
      g_uart_app_status = 5U;
      g_uart_app_detail = (uint8_t)g_raster_thermal_status;
      g_raster_last_result = UART_RASTER_PRINT_FAILED;
      return;
    }
    rows -= chunk;
  }
}

/*
- UartRasterPrinter_ReverseFeed：把串口退纸请求分成最多8点行的电机任务。
- 1. 按USB和App归属仲裁；2. 分块调用反向机芯接口；3. 首次失败停止并记录详情。
- 入参：rows为退纸点行数，0表示不动作。
- 返回值：无；状态3为忙、5为机芯错误，详情为ThermalPrinter_Status。
*/
static void UartRasterPrinter_ReverseFeed(uint16_t rows)
{
  if (g_uart_app_executing == 0U && g_uart_job_active == 0U) { g_uart_app_status = 0U; }
  if (UsbTextPrinter_IsBusy() || (!g_uart_job_active && PrinterUartBridge_HasPendingPackets()))
  {
    g_uart_app_status = 3U; g_raster_last_result = UART_RASTER_USB_BUSY; return;
  }
  while ((rows > 0U) && (g_uart_app_status == 0U))
  {
    uint16_t chunk = rows > 8U ? 8U : rows; // 单次反向功率任务点行数
    g_raster_thermal_status = ThermalPrinter_ReverseFeedRows(chunk);
    if (g_raster_thermal_status != THERMAL_PRINTER_STATUS_OK)
    {
      g_uart_app_status = 5U; g_uart_app_detail = (uint8_t)g_raster_thermal_status;
      g_raster_last_result = UART_RASTER_PRINT_FAILED; return;
    }
    rows -= chunk;
  }
}

/*
- UartRasterPrinter_PrintText：把当前ASCII/GBK混合行查字库并打印
- 1. 接管并清空待打印长度，拒绝USB忙时的打印请求
- 2. 检查Flash标识，再调用Font24_RenderText查询字模并排版
- 3. 按对齐、加粗、宽高倍率生成最多8行的机芯分块，再执行行距走纸
- 4. 首次机芯错误即停止余下分块并记录错误
- 入参：无
- 返回值：无；结果记录在字库、机芯和串口诊断变量中
*/
static void UartRasterPrinter_PrintText(void)
{
  uint16_t length = g_uart_text_length; // 本次提交的字符数
  uint16_t used_width; // 排版使用的点数
  uint32_t jedec_id; // 外部字库Flash标识
  uint16_t x, y, row, source_x, offset, output_height; // 缩放与对齐的像素坐标

  if (g_uart_app_executing == 0U) { g_uart_app_status = 0U; g_uart_app_detail = 0U; }

  g_uart_text_length = 0U;
  g_uart_text_width = 0U;
  g_raster_ready_rows = 0U;
  if (g_raster_rx_fault != 0U)
  {
    g_raster_last_result = UART_RASTER_RX_FAULT;
    g_uart_app_status = 1U;
    return;
  }
  if ((UsbTextPrinter_IsBusy() != 0U) || ((g_uart_job_active == 0U) && (PrinterUartBridge_HasPendingPackets() != 0U)))
  {
    g_raster_last_result = UART_RASTER_USB_BUSY;
    g_uart_app_status = 3U;
    return;
  }
  if ((W25Q128_ReadJedecId(&jedec_id) != W25Q128_STATUS_OK) ||
      ((jedec_id != 0xEF4018UL) && (jedec_id != 0xEF7018UL) && (jedec_id != 0xE54018UL)))
  {
    g_uart_font_status = FONT24_STATUS_FLASH_ERROR;
  }
  else
  {
    g_uart_font_status = Font24_RenderText(g_uart_text, length, g_uart_text_bitmap, &used_width);
  }
  if (g_uart_font_status != FONT24_STATUS_OK)
  {
    g_raster_last_result = UART_RASTER_PRINT_FAILED;
    g_uart_app_status = 4U;
    g_uart_app_detail = (uint8_t)g_uart_font_status;
    return;
  }
  used_width *= g_uart_scale_x;
  offset = (g_uart_align == 1U) ? (FONT24_LINE_DOTS - used_width) / 2U :
           ((g_uart_align == 2U) ? FONT24_LINE_DOTS - used_width : 0U);
  output_height = FONT24_HEIGHT * g_uart_scale_y;
  for (y = 0U; y < output_height; y += 8U)
  {
    memset(g_uart_output_rows, 0, sizeof(g_uart_output_rows));
    for (row = 0U; row < 8U; row++)
    {
      for (x = 0U; x < used_width; x++)
      {
        source_x = x / g_uart_scale_x;
        if ((g_uart_text_bitmap[(y + row) / g_uart_scale_y][source_x >> 3U] & (0x80U >> (source_x & 7U))) != 0U)
        {
          uint16_t target = offset + x; // 对齐后的目标点位置
          g_uart_output_rows[row][target >> 3U] |= (uint8_t)(0x80U >> (target & 7U));
          if ((g_uart_bold != 0U) && (target + 1U < FONT24_LINE_DOTS))
          {
            target++;
            g_uart_output_rows[row][target >> 3U] |= (uint8_t)(0x80U >> (target & 7U));
          }
        }
      }
    }
    g_raster_thermal_status = ThermalPrinter_PrintBitmapRows(&g_uart_output_rows[0][0], 8U,
                                                            THERMAL_PRINTER_INITIAL_HEAT_US, 0U);
    if (g_raster_thermal_status != THERMAL_PRINTER_STATUS_OK)
    {
      g_uart_app_status = 5U;
      g_uart_app_detail = (uint8_t)g_raster_thermal_status;
      break;
    }
  }
  if (g_uart_app_status == 0U)
  {
    UartRasterPrinter_Feed(g_uart_spacing);
  }
  g_raster_last_result = (g_raster_thermal_status == THERMAL_PRINTER_STATUS_OK) ? UART_RASTER_PRINTED : UART_RASTER_PRINT_FAILED;
}

/*
- UartRasterPrinter_ResetParser：使当前串口命令和暂存图块失效
- 1. 恢复命令起始状态并清除待打印行数
- 2. 要求主机重新发送ESC @后再接受图形命令
- 入参：无
- 返回值：无
*/
static void UartRasterPrinter_ResetParser(void)
{
  g_raster_state = UART_RASTER_WAIT_COMMAND;
  g_raster_ready_rows = 0U;
  g_raster_initialized = 0U;
  g_uart_text_length = 0U;
  g_uart_text_width = 0U;
  g_uart_gbk_high = 0U;
  g_uart_wrapped = 0U;
}

/*
- UartRasterPrinter_Init：启动USART1的ASCII/GBK文字与图形命令接收
- 1. 清除上电到初始化期间残留的接收状态
- 2. 使能接收与错误中断，USART1优先级低于USB
- 入参：无；调用前需完成USART1和机芯初始化
- 返回值：无
*/
void UartRasterPrinter_Init(void)
{
  __HAL_UART_CLEAR_OREFLAG(&huart1);
  HAL_NVIC_SetPriority(USART1_IRQn, 1U, 0U);
  __HAL_UART_ENABLE_IT(&huart1, UART_IT_ERR);
  __HAL_UART_ENABLE_IT(&huart1, UART_IT_RXNE);
  HAL_NVIC_EnableIRQ(USART1_IRQn);
}

/*
- UartRasterPrinter_IsBusy：检查串口是否还有待处理的打印内容
- 1. 检查接收队列、文字行、GBK高字节、暂存图块和半条命令
- 2. 返回主循环本地按键仲裁所需的占用状态
- 入参：无
- 返回值：1表示串口内容待处理，0表示串口空闲
*/
uint8_t UartRasterPrinter_IsBusy(void)
{
  return ((g_uart_job_active != 0U) || (g_raster_rx_head != g_raster_rx_tail) || (g_uart_text_length > 0U) || (g_uart_gbk_high != 0U) ||
          (g_raster_ready_rows > 0U) || (g_raster_state != UART_RASTER_WAIT_COMMAND)) ? 1U : 0U;
}

/*
- UartRasterPrinter_OnRxIrq：读取USART1接收字节并交给主循环
- 1. 依次读取SR和DR，清除接收及错误标志
- 2. 记录接收时刻和超时静默标志
- 3. 有接收错误或队列溢出时锁住入队，否则保存一个字节
- 入参：无；由USART1_IRQHandler调用
- 返回值：无
*/
void UartRasterPrinter_OnRxIrq(void)
{
  uint32_t status = huart1.Instance->SR; // 读取DR之前保存接收和错误标志
  uint32_t now;
  uint16_t entry;
  uint16_t next_head;

  if ((status & (UART_FLAG_RXNE | UART_RASTER_RX_ERRORS)) == 0U)
  {
    return;
  }

  entry = (uint8_t)huart1.Instance->DR;
  now = HAL_GetTick();
  if ((now - g_raster_last_rx_tick) >= UART_RASTER_RX_TIMEOUT_MS)
  {
    entry |= UART_RASTER_GAP_FLAG;
  }
  g_raster_last_rx_tick = now;

  next_head = (uint16_t)((g_raster_rx_head + 1U) % UART_RASTER_RX_CAPACITY);
  if (((status & UART_RASTER_RX_ERRORS) != 0U) || (next_head == g_raster_rx_tail))
  {
    g_raster_rx_fault = 1U;
  }
  if (g_raster_rx_fault == 0U)
  {
    g_raster_rx_queue[g_raster_rx_head] = entry;
    g_raster_rx_head = next_head;
  }
}

/*
- UartRasterPrinter_EndBody：校验一条已经完整消费的GS ( L命令
- 1. 识别功能50的固定长度与参数
- 2. 校验功能112的单色、倍率、尺寸和点阵长度
- 3. 完整图块标记为待打印，无效命令使暂存图块失效
- 入参：无
- 返回值：
- 1：收到合法的功能50，由主循环判断是否可以打印
- 0：缓存图块或报告参数错误，当前不触发机芯
*/
static uint8_t UartRasterPrinter_EndBody(void)
{
  uint16_t width;
  uint16_t rows;

  if ((g_raster_body_length == 2U) && (g_raster_body[0] == 0x30U) && (g_raster_body[1] == 0x32U))
  {
    return 1U;
  }

  g_raster_ready_rows = 0U;
  g_raster_last_result = UART_RASTER_INVALID_FRAME;
  if ((g_raster_body_length <= UART_RASTER_STORE_HEADER) || (g_raster_body_length > sizeof(g_raster_body)))
  {
    return 0U;
  }

  width = (uint16_t)(g_raster_body[6] | ((uint16_t)g_raster_body[7] << 8U));
  rows = (uint16_t)(g_raster_body[8] | ((uint16_t)g_raster_body[9] << 8U));
  if ((g_raster_body[0] == 0x30U) && (g_raster_body[1] == 0x70U) &&
      (g_raster_body[2] == 0x30U) && (g_raster_body[3] == 1U) &&
      (g_raster_body[4] == 1U) && (g_raster_body[5] == 0x31U) &&
      (width == FONT24_LINE_DOTS) && (rows > 0U) && (rows <= UART_RASTER_MAX_ROWS) &&
      (g_raster_body_length == UART_RASTER_STORE_HEADER + rows * FONT24_LINE_BYTES))
  {
    g_raster_ready_rows = rows;
    g_raster_last_result = UART_RASTER_BLOCK_READY;
  }
  return 0U;
}

/*
- UartRasterPrinter_ConsumeByte：推进串口命令解析状态
- 1. 在命令边界组合ASCII与GBK双字节字符，或识别ESC @与GS ( L前缀
- 2. 累计两字节长度，再消费整个命令体
- 3. 缓存只容纳首测尺寸，超长命令体只计数并丢弃
- 入参：
- byte：按串口接收顺序取得的一个字节
- 返回值：
- 1：功能50命令接收完成
- 2：文字行已满，需要立即打印
- 0：其余解析结果，当前不触发机芯
*/
static uint8_t UartRasterPrinter_ConsumeByte(uint8_t byte)
{
  switch (g_raster_state)
  {
    case UART_RASTER_WAIT_COMMAND:
      if (g_uart_gbk_high != 0U)
      {
        if ((byte < 0x40U) || (byte > 0xFEU) || (byte == 0x7FU))
        {
          break;
        }
        g_uart_text[g_uart_text_length++] = g_uart_gbk_high;
        g_uart_text[g_uart_text_length++] = byte;
        g_uart_gbk_high = 0U;
        g_uart_wrapped = 0U;
        g_uart_text_width += FONT24_GBK_WIDTH * g_uart_scale_x;
        return (g_uart_text_width == FONT24_LINE_DOTS) ? 2U : 0U;
      }
      if ((byte >= 0x20U) && (byte <= 0x7EU))
      {
        g_uart_text[g_uart_text_length++] = byte;
        g_uart_wrapped = 0U;
        g_uart_text_width += FONT24_ASCII_WIDTH * g_uart_scale_x;
        return (g_uart_text_width == FONT24_LINE_DOTS) ? 2U : 0U;
      }
      if ((byte >= 0x81U) && (byte <= 0xFEU))
      {
        g_uart_gbk_high = byte;
        return 0U;
      }
      if ((byte == 0x0DU) || (byte == 0x0AU))
      {
        if (byte == 0x0DU) { return 0U; } // 保留已打印标志，CRLF与LF使用相同走纸量
        if ((byte == 0x0AU) && (g_uart_wrapped == 0U))
        {
          UartRasterPrinter_Feed(FONT24_HEIGHT * g_uart_scale_y + g_uart_spacing);
        }
        g_uart_wrapped = 0U;
        return 0U;
      }
      if (byte == 0x1BU)
      {
        g_raster_state = UART_RASTER_WAIT_AT;
        return 0U;
      }
      if ((byte == 0x1DU) && (g_raster_initialized != 0U))
      {
        g_raster_state = UART_RASTER_WAIT_PAREN;
        return 0U;
      }
      break;

    case UART_RASTER_WAIT_AT:
      if (byte == 0x40U)
      {
        g_uart_align = 0U;
        g_uart_bold = 0U;
        g_uart_scale_x = 1U;
        g_uart_scale_y = 1U;
        g_uart_spacing = 6U;
        g_uart_wrapped = 0U;
        g_raster_initialized = 1U;
        g_raster_ready_rows = 0U;
        g_raster_state = UART_RASTER_WAIT_COMMAND;
        g_raster_last_result = UART_RASTER_IDLE;
        return 0U;
      }
      if (byte == 0x61U) { g_raster_state = UART_TEXT_ALIGN; return 0U; }
      if (byte == 0x45U) { g_raster_state = UART_TEXT_BOLD; return 0U; }
      if (byte == 0x4AU) { g_raster_state = UART_TEXT_FEED; return 0U; }
      if (byte == 0x6AU) { g_raster_state = UART_TEXT_REVERSE_FEED; return 0U; }
      break;

    case UART_RASTER_WAIT_PAREN:
      if (byte == 0x21U) { g_raster_state = UART_TEXT_SIZE; return 0U; }
      if (byte == 0x28U)
      {
        g_raster_state = UART_RASTER_WAIT_L;
        return 0U;
      }
      break;

    case UART_RASTER_WAIT_L:
      if (byte == 0x4CU)
      {
        g_raster_state = UART_RASTER_WAIT_LENGTH_LOW;
        return 0U;
      }
      break;

    case UART_RASTER_WAIT_LENGTH_LOW:
      g_raster_body_length = byte;
      g_raster_state = UART_RASTER_WAIT_LENGTH_HIGH;
      return 0U;

    case UART_TEXT_ALIGN:
      if (byte >= 48U && byte <= 50U) { byte -= 48U; }
      if (byte > 2U) { break; }
      g_uart_align = byte;
      g_raster_state = UART_RASTER_WAIT_COMMAND;
      return 0U;
    case UART_TEXT_BOLD:
      if (byte == 48U || byte == 49U) { byte -= 48U; }
      if (byte > 1U) { break; }
      g_uart_bold = byte;
      g_raster_state = UART_RASTER_WAIT_COMMAND;
      return 0U;
    case UART_TEXT_SIZE:
      if ((byte & 0xEEU) != 0U) { break; }
      g_uart_scale_x = 1U + (byte >> 4U);
      g_uart_scale_y = 1U + (byte & 1U);
      g_raster_state = UART_RASTER_WAIT_COMMAND;
      return 0U;
    case UART_TEXT_FEED:
      UartRasterPrinter_Feed(byte);
      g_raster_state = UART_RASTER_WAIT_COMMAND;
      return 0U;
    case UART_TEXT_REVERSE_FEED:
      UartRasterPrinter_ReverseFeed(byte);
      g_raster_state = UART_RASTER_WAIT_COMMAND;
      return 0U;

    case UART_RASTER_WAIT_LENGTH_HIGH:
      g_raster_body_length |= (uint16_t)byte << 8U;
      g_raster_body_offset = 0U;
      if (g_raster_body_length != 2U)
      {
        g_raster_ready_rows = 0U;
      }
      if (g_raster_body_length != 0U)
      {
        g_raster_state = UART_RASTER_READ_BODY;
        return 0U;
      }
      break;

    case UART_RASTER_READ_BODY:
      if (g_raster_body_length <= sizeof(g_raster_body))
      {
        g_raster_body[g_raster_body_offset] = byte;
      }
      g_raster_body_offset++;
      if (g_raster_body_offset == g_raster_body_length)
      {
        g_raster_state = UART_RASTER_WAIT_COMMAND;
        return UartRasterPrinter_EndBody();
      }
      return 0U;

    default:
      break;
  }

  UartRasterPrinter_ResetParser();
  g_raster_last_result = UART_RASTER_INVALID_FRAME;
  g_uart_error_pending = 1U;
  g_uart_app_status = 6U;
  return 0U;
}

#include "uart_app_protocol.inc"

/*
- UartRasterPrinter_Process：在主循环解析串口数据并按需打印一个图块
- 1. 处理接收故障或半条命令超时，恢复命令边界
- 2. 在行满、控制命令边界或完整字符静默10毫秒后提交文字行，GBK半字符等待补齐
- 3. USB空闲时处理功能50，接收错误或半字符超时后清理缓存
- 入参：无
- 返回值：无；解析和机芯结果分别记录在调试状态变量中
*/
void UartRasterPrinter_Process(void)
{
  uint32_t interrupt_state;
  uint16_t count; // 本次最多处理一个队列容量的输入，给其他入口留出主循环时间
  uint16_t entry;
  uint16_t rows;
  uint8_t action; // 0继续解析，1打印缓存光栅，2打印文字行
  uint16_t next_width; // 下一个完整字符需要的点宽

  UartApp_CheckTimeout();

  interrupt_state = __get_PRIMASK();
  __disable_irq();
  if (g_raster_rx_fault != 0U)
  {
    g_raster_rx_tail = g_raster_rx_head;
    UartRasterPrinter_ResetParser();
    UartApp_ReceiveFault();
    g_raster_last_result = UART_RASTER_RX_FAULT;
    g_uart_error_pending = 1U;
    if ((HAL_GetTick() - g_raster_last_rx_tick) >= UART_RASTER_RX_TIMEOUT_MS)
    {
      g_raster_rx_fault = 0U;
    }
  }
  else if (((g_raster_state != UART_RASTER_WAIT_COMMAND) || (g_uart_gbk_high != 0U)) && (g_raster_rx_tail == g_raster_rx_head) &&
           ((HAL_GetTick() - g_raster_last_rx_tick) >= UART_RASTER_RX_TIMEOUT_MS))
  {
    UartRasterPrinter_ResetParser();
    g_raster_last_result = UART_RASTER_RX_TIMEOUT;
    g_uart_error_pending = 1U;
  }
  __set_PRIMASK(interrupt_state);

  for (count = 0U; (count < UART_RASTER_RX_CAPACITY) && (g_raster_rx_fault == 0U) && (g_uart_error_pending == 0U) &&
       (g_raster_rx_tail != g_raster_rx_head); count++)
  {
    entry = g_raster_rx_queue[g_raster_rx_tail];
    if ((g_app_rx_length != 0U) || (((uint8_t)entry == 0x1EU) && (g_raster_state == UART_RASTER_WAIT_COMMAND) &&
        (g_uart_gbk_high == 0U) && (g_uart_text_length == 0U)))
    {
      g_raster_rx_tail = (uint16_t)((g_raster_rx_tail + 1U) % UART_RASTER_RX_CAPACITY);
      UartApp_Receive((uint8_t)entry);
      continue;
    }
    if (g_uart_job_active != 0U)
    {
      g_raster_rx_tail = (uint16_t)((g_raster_rx_tail + 1U) % UART_RASTER_RX_CAPACITY);
      continue; // App任务期间只接受校验帧，防止散落字符引起意外打印
    }
    next_width = (((uint8_t)entry >= 0x81U && (uint8_t)entry <= 0xFEU) ? FONT24_GBK_WIDTH : FONT24_ASCII_WIDTH) * g_uart_scale_x;
    if ((g_uart_text_length > 0U) && (g_uart_gbk_high == 0U) && (g_raster_state == UART_RASTER_WAIT_COMMAND) &&
        (((uint8_t)entry < 0x20U) || ((uint8_t)entry == 0x7FU) || ((uint8_t)entry == 0x80U) ||
         ((uint8_t)entry == 0xFFU) || (g_uart_text_width + next_width > FONT24_LINE_DOTS)))
    {
      UartRasterPrinter_PrintText();
      g_uart_wrapped = 1U;
      return;
    }
    g_raster_rx_tail = (uint16_t)((g_raster_rx_tail + 1U) % UART_RASTER_RX_CAPACITY);
    if (((entry & UART_RASTER_GAP_FLAG) != 0U) &&
        ((g_raster_state != UART_RASTER_WAIT_COMMAND) || (g_uart_gbk_high != 0U)))
    {
      UartRasterPrinter_ResetParser();
      g_raster_last_result = UART_RASTER_RX_TIMEOUT;
      g_uart_error_pending = 1U;
    }
    action = UartRasterPrinter_ConsumeByte((uint8_t)entry);
    if (action == 2U)
    {
      UartRasterPrinter_PrintText();
      g_uart_wrapped = 1U;
      return;
    }
    if (action == 0U)
    {
      continue;
    }

    rows = g_raster_ready_rows;
    g_raster_ready_rows = 0U;
    if (g_raster_rx_fault != 0U)
    {
      g_raster_last_result = UART_RASTER_RX_FAULT;
    }
    else if (rows == 0U)
    {
      g_raster_last_result = UART_RASTER_NO_BLOCK;
    }
    else if ((UsbTextPrinter_IsBusy() != 0U) || (PrinterUartBridge_HasPendingPackets() != 0U))
    {
      g_raster_last_result = UART_RASTER_USB_BUSY;
    }
    else
    {
      g_raster_thermal_status = ThermalPrinter_PrintBitmapRows(&g_raster_body[UART_RASTER_STORE_HEADER], rows,
                                                               THERMAL_PRINTER_INITIAL_HEAT_US, 0U);
      g_raster_last_result = (g_raster_thermal_status == THERMAL_PRINTER_STATUS_OK) ? UART_RASTER_PRINTED : UART_RASTER_PRINT_FAILED;
    }
    return;
  }
  if (g_uart_error_pending != 0U)
  {
    g_uart_error_pending = 0U;
    g_uart_text_length = 0U;
    g_uart_text_width = 0U;
    g_uart_gbk_high = 0U;
  }
  else if ((g_uart_text_length > 0U) && (g_uart_gbk_high == 0U) && (g_raster_rx_fault == 0U) &&
           (g_uart_job_active == 0U) && (g_app_rx_length == 0U) &&
           ((HAL_GetTick() - g_raster_last_rx_tick) >= UART_TEXT_IDLE_MS))
  {
    g_uart_app_status = 0U;
    UartRasterPrinter_PrintText();
  }
}
