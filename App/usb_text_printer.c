#include "usb_text_printer.h"

#include <stdio.h>
#include <string.h>

#include "font24.h"
#include "thermal_printer.h"
#include "usart.h"
#include "w25q128.h"

#define USB_TEXT_PRINTER_LINE_BUFFER_SIZE  64U // 单个384点行保存ASCII与GBK字节的容量
#define USB_TEXT_PRINTER_LINE_GAP_ROWS      8U // 相邻24点文字行之间的额外走纸点行数
#define USB_TEXT_PRINTER_TAB_SPACES         4U // 过滤结果中的TAB统一展开为空格数
#define USB_TEXT_PRINTER_LOG_BUFFER_SIZE   80U // USART1诊断日志格式化缓冲区长度

typedef enum
{
  USB_TEXT_PRINTER_STATE_DISABLED = 0, // 字库或机芯初始化失败，不接受打印任务
  USB_TEXT_PRINTER_STATE_IDLE,         // 空闲，等待新Job Start或字符数据
  USB_TEXT_PRINTER_STATE_ACTIVE,       // 正在接收并打印当前Job
  USB_TEXT_PRINTER_STATE_DISCARDING    // 当前Job已终止，丢弃剩余数据直到Job End或新Job Start
} UsbTextPrinter_State; // USB文字打印状态：禁用、空闲、正在接收任务、已终止并丢弃剩余任务数据

static uint8_t g_usb_line_text[USB_TEXT_PRINTER_LINE_BUFFER_SIZE]; // 当前待排版物理行的ASCII与GBK字节
static uint8_t g_usb_line_bitmap[FONT24_HEIGHT][FONT24_LINE_BYTES]; // 当前物理行查字库后生成的24x384点阵
static char g_usb_log_buffer[USB_TEXT_PRINTER_LOG_BUFFER_SIZE];     // USART1诊断日志格式化缓冲区
static UsbTextPrinter_State g_usb_text_state;                      // 当前USB文字打印状态
static uint16_t g_usb_line_length;                                 // 当前物理行已经保存的字符字节数
static uint16_t g_usb_line_width;                                  // 当前物理行已经占用的点数
static uint16_t g_usb_last_trailing_rows;                           // 最近一个已打印行之后累计走纸点行数
static uint8_t g_usb_pending_gbk_high;                              // 尚未配对的GBK高字节，0表示没有
static uint8_t g_usb_job_has_output;                               // 当前任务是否已经打印或执行过空行走纸
static volatile uint8_t g_usb_reset_pending;                       // USB异步复位请求：0无，1等待主循环清理

/*
- UsbTextPrinter_Log：通过USART1输出一条USB文字打印诊断日志
- 1. 检查字符串指针
- 2. 在主循环中阻塞发送短日志
- 入参：
- text：以NUL结尾的日志字符串
- 返回值：
- 无；UART错误不改变机芯安全状态
*/
static void UsbTextPrinter_Log(const char *text)
{
  if ((USART1_DIAGNOSTICS_ENABLED == 0U) || (text == NULL))
  {
    return;
  }
  (void)HAL_UART_Transmit(&huart1, (uint8_t *)text, (uint16_t)strlen(text), 100U);
}

/*
- UsbTextPrinter_LogValue：把32位诊断值格式化为十六进制并通过USART1输出
- 1. 检查字段名称
- 2. 格式化名称、8位十六进制值和换行
- 3. 调用短日志发送函数
- 入参：
- name：诊断字段名称
- value：需要输出的32位数值
- 返回值：
- 无
*/
static void UsbTextPrinter_LogValue(const char *name, uint32_t value)
{
  if (name == NULL)
  {
    return;
  }
  (void)snprintf(g_usb_log_buffer, sizeof(g_usb_log_buffer), "%s0x%08lX\r\n", name, (unsigned long)value);
  UsbTextPrinter_Log(g_usb_log_buffer);
}

/*
- UsbTextPrinter_IsAcceptedJedecId：判断外置Flash是否属于当前允许的128 Mbit器件
- 1. 比较Winbond W25Q128标识
- 2. 比较兼容系列和当前实板Dosilicon标识
- 入参：
- jedec_id：读取到的24位JEDEC ID
- 返回值：
- 1：允许继续查字库
- 0：器件标识不匹配
*/
static uint8_t UsbTextPrinter_IsAcceptedJedecId(uint32_t jedec_id)
{
  return ((jedec_id == 0x00EF4018UL) || (jedec_id == 0x00EF7018UL) || (jedec_id == 0x00E54018UL)) ? 1U : 0U;
}

/*
- UsbTextPrinter_ClearJob：清除当前任务的行缓存和GBK跨包状态
- 1. 清空当前字符行及长度、点宽
- 2. 清除待配对GBK高字节
- 3. 清除任务输出和末尾走纸记录
- 入参：
- 无
- 返回值：
- 无
*/
static void UsbTextPrinter_ClearJob(void)
{
  (void)memset(g_usb_line_text, 0, sizeof(g_usb_line_text));
  g_usb_line_length = 0U;
  g_usb_line_width = 0U;
  g_usb_last_trailing_rows = 0U;
  g_usb_pending_gbk_high = 0U;
  g_usb_job_has_output = 0U;
}

/*
- UsbTextPrinter_PrintCurrentLine：查字库并打印当前已经收齐的一个物理行
- 1. 拒绝空行或未完成的GBK字符
- 2. 调用Font24把字符行排成24x384点阵
- 3. 在打开机芯功率前记录实际点宽，区分排版错误与打印期间复位
- 4. 使用THERMAL_PRINTER_INITIAL_HEAT_US指定的脉宽打印并走纸指定距离
- 5. 成功后清空当前行并记录末尾走纸量
- 入参：
- trailing_feed_rows：当前行打印完成后的额外走纸点行数
- 返回值：
- USB_TEXT_PRINTER_STATUS_OK：当前行打印完成
- USB_TEXT_PRINTER_STATUS_UNSUPPORTED_CHARACTER：GBK字符不完整
- USB_TEXT_PRINTER_STATUS_FONT_ERROR：查字库或排版失败
- USB_TEXT_PRINTER_STATUS_PRINTER_ERROR：SPI、超时或机芯任务失败
- USB_TEXT_PRINTER_STATUS_ABORTED：USB Reset终止了当前行
*/
static UsbTextPrinter_Status UsbTextPrinter_PrintCurrentLine(uint16_t trailing_feed_rows)
{
  uint16_t used_width;                 // Font24返回的当前行实际点宽
  Font24_Status font_status;           // 当前行查字库和排版结果
  ThermalPrinter_Status print_status;  // 当前行机芯打印结果

  if ((g_usb_line_length == 0U) || (g_usb_pending_gbk_high != 0U))
  {
    return USB_TEXT_PRINTER_STATUS_UNSUPPORTED_CHARACTER;
  }

  font_status = Font24_RenderText(g_usb_line_text, g_usb_line_length, g_usb_line_bitmap, &used_width);
  if (font_status != FONT24_STATUS_OK)
  {
    UsbTextPrinter_LogValue("USB FONT ERROR=", (uint32_t)font_status);
    return USB_TEXT_PRINTER_STATUS_FONT_ERROR;
  }

  UsbTextPrinter_LogValue("USB LINE BEGIN=", used_width);
  print_status = ThermalPrinter_PrintBitmap24(g_usb_line_bitmap, THERMAL_PRINTER_INITIAL_HEAT_US, trailing_feed_rows);
  if (print_status == THERMAL_PRINTER_STATUS_ABORTED)
  {
    return USB_TEXT_PRINTER_STATUS_ABORTED;
  }
  if (print_status != THERMAL_PRINTER_STATUS_OK)
  {
    UsbTextPrinter_LogValue("USB PRINT ERROR=", (uint32_t)print_status);
    return USB_TEXT_PRINTER_STATUS_PRINTER_ERROR;
  }

  UsbTextPrinter_LogValue("USB LINE WIDTH=", used_width);
  (void)memset(g_usb_line_text, 0, sizeof(g_usb_line_text));
  g_usb_line_length = 0U;
  g_usb_line_width = 0U;
  g_usb_last_trailing_rows = trailing_feed_rows;
  g_usb_job_has_output = 1U;
  return USB_TEXT_PRINTER_STATUS_OK;
}

/*
- UsbTextPrinter_FeedBlankLine：为一个没有字符的物理行执行等高走纸
- 1. 计算24点字高和行间距之和
- 2. 在STB保持关闭的条件下驱动电机
- 3. 更新任务已经产生输出及末尾走纸记录
- 入参：
- 无
- 返回值：
- USB_TEXT_PRINTER_STATUS_OK：空行走纸完成
- USB_TEXT_PRINTER_STATUS_ABORTED：USB Reset终止了走纸
- USB_TEXT_PRINTER_STATUS_PRINTER_ERROR：机芯走纸失败
*/
static UsbTextPrinter_Status UsbTextPrinter_FeedBlankLine(void)
{
  ThermalPrinter_Status print_status; // 空行走纸的机芯返回状态

  print_status = ThermalPrinter_FeedRows(FONT24_HEIGHT + USB_TEXT_PRINTER_LINE_GAP_ROWS);
  if (print_status == THERMAL_PRINTER_STATUS_ABORTED)
  {
    return USB_TEXT_PRINTER_STATUS_ABORTED;
  }
  if (print_status != THERMAL_PRINTER_STATUS_OK)
  {
    UsbTextPrinter_LogValue("USB FEED ERROR=", (uint32_t)print_status);
    return USB_TEXT_PRINTER_STATUS_PRINTER_ERROR;
  }

  g_usb_last_trailing_rows = FONT24_HEIGHT + USB_TEXT_PRINTER_LINE_GAP_ROWS;
  g_usb_job_has_output = 1U;
  return USB_TEXT_PRINTER_STATUS_OK;
}

/*
- UsbTextPrinter_AppendCharacter：把一个完整ASCII或GBK字符加入当前384点行
- 1. 检查字符字节数和行缓冲区容量
- 2. 当前行放不下字符时先打印该行实现自动换行
- 3. 复制字符字节并累加字符点宽
- 入参：
- bytes：完整字符的1字节ASCII或2字节GBK编码
- byte_count：字符编码字节数，只允许1或2
- dot_width：字符点宽，只允许12或24
- 返回值：
- USB_TEXT_PRINTER_STATUS_OK：字符已经加入当前行
- USB_TEXT_PRINTER_STATUS_INVALID_ARGUMENT：字符参数或缓存容量非法
- 其他：自动换行打印当前行时产生的错误
*/
static UsbTextPrinter_Status UsbTextPrinter_AppendCharacter(const uint8_t *bytes, uint8_t byte_count, uint8_t dot_width)
{
  UsbTextPrinter_Status status; // 自动换行打印结果

  if ((bytes == NULL) || ((byte_count != 1U) && (byte_count != 2U)) || ((dot_width != FONT24_ASCII_WIDTH) && (dot_width != FONT24_GBK_WIDTH)))
  {
    return USB_TEXT_PRINTER_STATUS_INVALID_ARGUMENT;
  }

  if ((uint16_t)(g_usb_line_width + dot_width) > FONT24_LINE_DOTS)
  {
    status = UsbTextPrinter_PrintCurrentLine(USB_TEXT_PRINTER_LINE_GAP_ROWS);
    if (status != USB_TEXT_PRINTER_STATUS_OK)
    {
      return status;
    }
  }

  if ((uint16_t)(g_usb_line_length + byte_count) > USB_TEXT_PRINTER_LINE_BUFFER_SIZE)
  {
    return USB_TEXT_PRINTER_STATUS_INVALID_ARGUMENT;
  }

  (void)memcpy(&g_usb_line_text[g_usb_line_length], bytes, byte_count);
  g_usb_line_length += byte_count;
  g_usb_line_width += dot_width;
  return USB_TEXT_PRINTER_STATUS_OK;
}

/*
- UsbTextPrinter_HandleLineBreak：处理过滤字符流中的一个物理换行
- 1. 拒绝在GBK双字节中间换行
- 2. 非空行立即查字库打印并保留8点行间距
- 3. 空行按24点字高加行间距走纸
- 入参：
- 无
- 返回值：
- USB_TEXT_PRINTER_STATUS_OK：换行处理完成
- USB_TEXT_PRINTER_STATUS_UNSUPPORTED_CHARACTER：GBK字符未完成
- 其他：打印或走纸错误
*/
static UsbTextPrinter_Status UsbTextPrinter_HandleLineBreak(void)
{
  if (g_usb_pending_gbk_high != 0U)
  {
    return USB_TEXT_PRINTER_STATUS_UNSUPPORTED_CHARACTER;
  }
  if (g_usb_line_length > 0U)
  {
    return UsbTextPrinter_PrintCurrentLine(USB_TEXT_PRINTER_LINE_GAP_ROWS);
  }
  return UsbTextPrinter_FeedBlankLine();
}

/*
- UsbTextPrinter_Init：初始化USB字符打印所需的机芯和外置字库
- 1. 把应用置为禁用并初始化机芯安全状态
- 2. 读取并校验W25Q128 JEDEC ID
- 3. 校验A、你、好三个字模样本
- 4. 全部通过后进入空闲状态并输出READY日志
- 入参：
- 无
- 返回值：
- 无；失败原因通过USART1日志和DISABLED状态表示
*/
void UsbTextPrinter_Init(void)
{
  uint32_t jedec_id;                 // 外置Flash的24位JEDEC ID
  Font24_SampleReport sample_report; // A、你、好字模抽样校验报告
  Font24_Status font_status;         // 字模抽样校验结果
  W25Q128_Status flash_status;       // SPI Flash读取结果
  ThermalPrinter_Status print_status;// 机芯初始化结果

  g_usb_text_state = USB_TEXT_PRINTER_STATE_DISABLED;
  g_usb_reset_pending = 0U;
  UsbTextPrinter_ClearJob();

  print_status = ThermalPrinter_Init();
  W25Q128_InitSafe();
  if (print_status != THERMAL_PRINTER_STATUS_OK)
  {
    UsbTextPrinter_LogValue("USB PRINTER INIT ERROR=", (uint32_t)print_status);
    return;
  }

  // 读取并校验外置Flash JEDEC ID
  flash_status = W25Q128_ReadJedecId(&jedec_id);
  UsbTextPrinter_LogValue("USB W25Q JEDEC=", jedec_id);
  if ((flash_status != W25Q128_STATUS_OK) || (UsbTextPrinter_IsAcceptedJedecId(jedec_id) == 0U))
  {
    UsbTextPrinter_LogValue("USB W25Q ERROR=", (uint32_t)flash_status);
    return;
  }

  font_status = Font24_ValidateSamples(&sample_report);
  if (font_status != FONT24_STATUS_OK)
  {
    UsbTextPrinter_LogValue("USB FONT CHECK ERROR=", (uint32_t)font_status);
    return;
  }

  g_usb_text_state = USB_TEXT_PRINTER_STATE_IDLE;
  UsbTextPrinter_LogValue("USB HEAT US=", THERMAL_PRINTER_INITIAL_HEAT_US);
  UsbTextPrinter_Log("USB TEXT READY\r\n");
}

/*
- UsbTextPrinter_Process：在主循环中执行异步USB Reset留下的清理请求
- 1. 检查单字节复位标志
- 2. 无条件关闭机芯输出并清空未完成字符任务
- 3. 未禁用时恢复到空闲状态
- 入参：
- 无
- 返回值：
- 无
*/
void UsbTextPrinter_Process(void)
{
  if (g_usb_reset_pending == 0U)
  {
    return;
  }

  ThermalPrinter_EmergencyStop();
  UsbTextPrinter_ClearJob();
  if (g_usb_text_state != USB_TEXT_PRINTER_STATE_DISABLED)
  {
    g_usb_text_state = USB_TEXT_PRINTER_STATE_IDLE;
  }
  g_usb_reset_pending = 0U;
  ThermalPrinter_ClearAbort();
  UsbTextPrinter_Log("USB JOB RESET\r\n");
}

/*
- UsbTextPrinter_IsBusy：判断USB字符打印是否仍占用或即将清理共享机芯
- 1. 检查是否存在正常打印或因缺纸、过温而丢弃剩余数据的USB任务
- 2. 检查USB中断是否已经提出异步Reset清理请求
- 3. 任一条件成立都禁止本地按键任务插入
- 入参：
- 无
- 返回值：
- 1：USB任务活动或等待Reset清理，共享机芯不可供本地打印使用
- 0：USB字符打印状态为空闲或禁用
*/
uint8_t UsbTextPrinter_IsBusy(void)
{
  return ((g_usb_text_state == USB_TEXT_PRINTER_STATE_ACTIVE) ||
          (g_usb_text_state == USB_TEXT_PRINTER_STATE_DISCARDING) ||
          (g_usb_reset_pending != 0U)) ? 1U : 0U;
}

/*
- UsbTextPrinter_RequestReset：从USB中断调用链请求停止并清理当前文字任务
- 1. 设置主循环待处理复位标志
- 2. 请求机芯打印循环在下一安全检查点退出
- 入参：
- 无
- 返回值：
- 无
*/
void UsbTextPrinter_RequestReset(void)
{
  g_usb_reset_pending = 1U;
  ThermalPrinter_RequestAbort();
}

/*
- UsbTextPrinter_BeginJob：开始一个新的APD字符打印任务
- 1. 检查字库和机芯是否已经初始化
- 2. 丢弃未正常结束的上一任务残留
- 3. 清空行缓存并进入ACTIVE状态
- 入参：
- 无
- 返回值：
- USB_TEXT_PRINTER_STATUS_OK：新任务已经开始
- USB_TEXT_PRINTER_STATUS_NOT_READY：应用尚未初始化或等待复位
*/
UsbTextPrinter_Status UsbTextPrinter_BeginJob(void)
{
  if ((g_usb_text_state == USB_TEXT_PRINTER_STATE_DISABLED) || (g_usb_reset_pending != 0U))
  {
    return USB_TEXT_PRINTER_STATUS_NOT_READY;
  }

  if (g_usb_text_state == USB_TEXT_PRINTER_STATE_ACTIVE)
  {
    UsbTextPrinter_Log("USB JOB RESTART\r\n");
  }
  UsbTextPrinter_ClearJob();
  g_usb_text_state = USB_TEXT_PRINTER_STATE_ACTIVE;
  UsbTextPrinter_Log("USB JOB START\r\n");
  return USB_TEXT_PRINTER_STATUS_OK;
}

/*
- UsbTextPrinter_ConsumeData：消费过滤后的ASCII、GBK和物理换行字节
- 1. 已终止任务时丢弃后续字符，直到Job End或新Job Start
- 2. 空闲时自动建立任务，避免依赖USB包边界
- 3. 忽略CR、按LF提交物理行、把TAB展开为四个空格
- 4. 保存跨USB包的GBK高字节并严格校验低字节
- 5. 按384点宽度追加字符，必要时自动打印换行
- 入参：
- data：过滤后的字符字节数组
- length：数组有效字节数
- 返回值：
- USB_TEXT_PRINTER_STATUS_OK：全部字符已经消费
- USB_TEXT_PRINTER_STATUS_INVALID_ARGUMENT：输入参数无效
- USB_TEXT_PRINTER_STATUS_UNSUPPORTED_CHARACTER：遇到字库不支持的编码
- 其他：查字库或机芯打印错误
*/
UsbTextPrinter_Status UsbTextPrinter_ConsumeData(const uint8_t *data, uint16_t length)
{
  uint16_t index;             // 当前消费的过滤字符下标
  uint8_t byte;               // 当前过滤字符字节
  uint8_t character[2];       // 当前完整ASCII或GBK字符编码
  uint8_t tab_index;          // TAB展开的空格计数
  UsbTextPrinter_Status status;// 当前追加、换行或打印结果

  if ((data == NULL) || (length == 0U))
  {
    return USB_TEXT_PRINTER_STATUS_INVALID_ARGUMENT;
  }
  if (g_usb_reset_pending != 0U)
  {
    return USB_TEXT_PRINTER_STATUS_ABORTED;
  }
  if (g_usb_text_state == USB_TEXT_PRINTER_STATE_DISCARDING)
  {
    return USB_TEXT_PRINTER_STATUS_OK;
  }
  if (g_usb_text_state == USB_TEXT_PRINTER_STATE_IDLE)
  {
    status = UsbTextPrinter_BeginJob();
    if (status != USB_TEXT_PRINTER_STATUS_OK)
    {
      return status;
    }
  }
  if (g_usb_text_state != USB_TEXT_PRINTER_STATE_ACTIVE)
  {
    return USB_TEXT_PRINTER_STATUS_NOT_READY;
  }

  for (index = 0U; index < length; index++)
  {
    if (g_usb_reset_pending != 0U)
    {
      return USB_TEXT_PRINTER_STATUS_ABORTED;
    }

    byte = data[index];
    if (g_usb_pending_gbk_high != 0U)
    {
      if ((byte < 0x40U) || (byte > 0xFEU) || (byte == 0x7FU))
      {
        return USB_TEXT_PRINTER_STATUS_UNSUPPORTED_CHARACTER;
      }
      character[0] = g_usb_pending_gbk_high;
      character[1] = byte;
      g_usb_pending_gbk_high = 0U;
      status = UsbTextPrinter_AppendCharacter(character, 2U, FONT24_GBK_WIDTH);
    }
    else if (byte == (uint8_t)'\r')
    {
      continue;
    }
    else if (byte == (uint8_t)'\n')
    {
      status = UsbTextPrinter_HandleLineBreak();
    }
    else if (byte == (uint8_t)'\t')
    {
      character[0] = (uint8_t)' ';
      status = USB_TEXT_PRINTER_STATUS_OK;
      for (tab_index = 0U; tab_index < USB_TEXT_PRINTER_TAB_SPACES; tab_index++)
      {
        status = UsbTextPrinter_AppendCharacter(character, 1U, FONT24_ASCII_WIDTH);
        if (status != USB_TEXT_PRINTER_STATUS_OK)
        {
          break;
        }
      }
    }
    else if ((byte >= 0x20U) && (byte <= 0x7EU))
    {
      character[0] = byte;
      status = UsbTextPrinter_AppendCharacter(character, 1U, FONT24_ASCII_WIDTH);
    }
    else if ((byte >= 0x81U) && (byte <= 0xFEU))
    {
      g_usb_pending_gbk_high = byte;
      status = USB_TEXT_PRINTER_STATUS_OK;
    }
    else
    {
      return USB_TEXT_PRINTER_STATUS_UNSUPPORTED_CHARACTER;
    }

    if (status != USB_TEXT_PRINTER_STATUS_OK)
    {
      return status;
    }
  }

  return USB_TEXT_PRINTER_STATUS_OK;
}

/*
- UsbTextPrinter_EndJob：结束APD任务并保证最后一行和末尾露纸完成
- 1. 已因缺纸、过温或其他错误终止时，只清理并恢复空闲
- 2. 拒绝不完整GBK字符
- 3. 有未打印字符时以32点末尾走纸打印最后一行
- 4. 最后一行已因换行提前打印时补足32点末尾走纸
- 5. 清理任务并恢复空闲状态
- 入参：
- 无
- 返回值：
- USB_TEXT_PRINTER_STATUS_OK：任务正常结束
- USB_TEXT_PRINTER_STATUS_UNSUPPORTED_CHARACTER：末尾GBK字符不完整
- USB_TEXT_PRINTER_STATUS_PRINTER_ERROR：最后一行或补充走纸失败
- USB_TEXT_PRINTER_STATUS_ABORTED：任务被USB Reset终止
*/
UsbTextPrinter_Status UsbTextPrinter_EndJob(void)
{
  uint16_t remaining_feed_rows;       // 为露出最后一行仍需补充的走纸点行数
  ThermalPrinter_Status print_status; // 补充走纸返回状态
  UsbTextPrinter_Status status;       // 最后一行打印结果

  if (g_usb_reset_pending != 0U)
  {
    return USB_TEXT_PRINTER_STATUS_ABORTED;
  }
  if (g_usb_text_state == USB_TEXT_PRINTER_STATE_DISCARDING)
  {
    UsbTextPrinter_ClearJob();
    g_usb_text_state = USB_TEXT_PRINTER_STATE_IDLE;
    UsbTextPrinter_Log("USB JOB DISCARDED\r\n");
    return USB_TEXT_PRINTER_STATUS_OK;
  }
  if (g_usb_text_state == USB_TEXT_PRINTER_STATE_IDLE)
  {
    return USB_TEXT_PRINTER_STATUS_OK;
  }
  if (g_usb_text_state != USB_TEXT_PRINTER_STATE_ACTIVE)
  {
    return USB_TEXT_PRINTER_STATUS_NOT_READY;
  }
  if (g_usb_pending_gbk_high != 0U)
  {
    return USB_TEXT_PRINTER_STATUS_UNSUPPORTED_CHARACTER;
  }

  if (g_usb_line_length > 0U)
  {
    status = UsbTextPrinter_PrintCurrentLine(THERMAL_PRINTER_DEFAULT_FINAL_FEED_ROWS);
    if (status != USB_TEXT_PRINTER_STATUS_OK)
    {
      UsbTextPrinter_ClearJob();
      g_usb_text_state = USB_TEXT_PRINTER_STATE_IDLE;
      return status;
    }
  }
  else if ((g_usb_job_has_output != 0U) && (g_usb_last_trailing_rows < THERMAL_PRINTER_DEFAULT_FINAL_FEED_ROWS))
  {
    remaining_feed_rows = THERMAL_PRINTER_DEFAULT_FINAL_FEED_ROWS - g_usb_last_trailing_rows;
    print_status = ThermalPrinter_FeedRows(remaining_feed_rows);
    if (print_status == THERMAL_PRINTER_STATUS_ABORTED)
    {
      UsbTextPrinter_ClearJob();
      g_usb_text_state = USB_TEXT_PRINTER_STATE_IDLE;
      return USB_TEXT_PRINTER_STATUS_ABORTED;
    }
    if (print_status != THERMAL_PRINTER_STATUS_OK)
    {
      UsbTextPrinter_LogValue("USB FINAL FEED ERROR=", (uint32_t)print_status);
      UsbTextPrinter_ClearJob();
      g_usb_text_state = USB_TEXT_PRINTER_STATE_IDLE;
      return USB_TEXT_PRINTER_STATUS_PRINTER_ERROR;
    }
  }

  UsbTextPrinter_Log("USB JOB OK\r\n");
  UsbTextPrinter_ClearJob();
  g_usb_text_state = USB_TEXT_PRINTER_STATE_IDLE;
  return USB_TEXT_PRINTER_STATUS_OK;
}

/*
- UsbTextPrinter_AbortJob：在机芯安全或数据错误后终止当前字符任务
- 1. 无条件关闭机芯加热、电机和功率
- 2. 清除未完成行及GBK跨包状态
- 3. 正在打印时进入DISCARDING，丢弃本Job剩余字符且保留Job边界识别
- 4. 遇到Job End恢复空闲，遇到新Job Start则直接开始新任务
- 入参：
- 无
- 返回值：
- 无
*/
void UsbTextPrinter_AbortJob(void)
{
  ThermalPrinter_EmergencyStop();
  UsbTextPrinter_ClearJob();
  if (g_usb_text_state == USB_TEXT_PRINTER_STATE_ACTIVE)
  {
    g_usb_text_state = USB_TEXT_PRINTER_STATE_DISCARDING;
  }
  UsbTextPrinter_Log("USB JOB ABORT\r\n");
}
