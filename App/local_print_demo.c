#include "local_print_demo.h"

#include <stdio.h>
#include <string.h>

#if LOCAL_PRINT_DEMO_MODE == LOCAL_PRINT_DEMO_MODE_IMAGE
#include "cms_logo.h"
#endif
#include "font24.h"
#include "main.h"
#include "thermal_printer.h"
#include "usart.h"
#include "w25q128.h"

#define LOCAL_PRINT_DEBOUNCE_MS   20U // 按键电平持续稳定20毫秒才确认变化
#define LOCAL_PRINT_COOLDOWN_MS  500U // 任意两次按键任务之间的最短间隔
#define LOCAL_PRINT_IMAGE_CHUNK_ROWS 16U // 图片每次最多打印16点行，为2秒机芯功率上限保留余量

typedef enum
{
  LOCAL_PRINT_STATE_DISABLED = 0,
  LOCAL_PRINT_STATE_READY,
  LOCAL_PRINT_STATE_BUSY
} LocalPrintState; // 演示状态：禁用、等待按键、正在执行任务

#if LOCAL_PRINT_DEMO_MODE != LOCAL_PRINT_DEMO_MODE_IMAGE
static const uint8_t g_local_text0[] =
{
  0x41U, 0x42U, 0x43U,             // ABC
  0xC4U, 0xE3U, 0xBAU, 0xC3U,     // GBK：你好
  0x31U, 0x32U, 0x33U,             // 123
  0x21U, 0x40U, 0x23U, 0x24U, 0x25U, 0x26U, 0x2AU // !@#$%&*
}; // 固定本地测试字节串，不依赖源文件中文编码
// 1. 中微半导体（深圳）股份有限公司
static const uint8_t g_local_text1[] =
{
    0xD6U, 0xD0U, 0xCEU, 0xA2U,             // GBK：中微
    0xB0U, 0xEBU, 0xB5U, 0xBCU, 0xCCU, 0xE5U, // GBK：半导体
    0xA3U, 0xA8U,                           // GBK：（
    0xC9U, 0xEEU, 0xDBU, 0xDAU,             // GBK：深圳
    0xA3U, 0xA9U,                           // GBK：）
    0xB9U, 0xC9U, 0xB7U, 0xDDU,             // GBK：股份
    0xD3U, 0xD0U, 0xCFU, 0xDEU,             // GBK：有限
    0xB9U, 0xABU, 0xCBU, 0xBEU              // GBK：公司
};

// 2. 股票代码：688380
static const uint8_t g_local_text2[] =
{
    0xB9U, 0xC9U, 0xC6U, 0xB1U,             // GBK：股票
    0xB4U, 0xFAU, 0xC2U, 0xEBU,             // GBK：代码
    0xA3U, 0xBAU,                           // GBK：：
    0x36U, 0x38U, 0x38U, 0x33U, 0x38U, 0x30U // ASCII：688380
};

// 3. 专注数模混合信号及模拟芯片
static const uint8_t g_local_text3[] =
{
    0xD7U, 0xA8U, 0xD7U, 0xA2U,             // GBK：专注
    0xCAU, 0xFDU, 0xC4U, 0xA3U,             // GBK：数模
    0xBBU, 0xECU, 0xBAU, 0xCFU,             // GBK：混合
    0xD0U, 0xC5U, 0xBAU, 0xC5U,             // GBK：信号
    0xBCU, 0xB0U,                           // GBK：及
    0xC4U, 0xA3U, 0xC4U, 0xE2U,             // GBK：模拟
    0xD0U, 0xBEU, 0xC6U, 0xACU              // GBK：芯片
};

// 4. 主营8位及32位MCU、SoC、ASIC、功率器件等
static const uint8_t g_local_text4[] =
{
    0xD6U, 0xF7U, 0xD3U, 0xAAU,             // GBK：主营
    0x38U,                                  // ASCII：8
    0xCEU, 0xBBU, 0xBCU, 0xB0U,             // GBK：位及
    0x33U, 0x32U,                           // ASCII：32
    0xCEU, 0xBBU,                           // GBK：位
    0x4DU, 0x43U, 0x55U,                    // ASCII：MCU
    0xA1U, 0xA2U,                           // GBK：、
    0x53U, 0x6FU, 0x43U,                    // ASCII：SoC
    0xA1U, 0xA2U,                           // GBK：、
    0x41U, 0x53U, 0x49U, 0x43U,             // ASCII：ASIC
    0xB5U, 0xC8U                            // GBK：等
};

// 5. 打造以MCU为核心的平台型企业
static const uint8_t g_local_text5[] =
{
    0xB4U, 0xF2U, 0xD4U, 0xECU,             // GBK：打造
    0xD2U, 0xD4U,                           // GBK：以
    0x4DU, 0x43U, 0x55U,                    // ASCII：MCU
    0xCEU, 0xAAU,                           // GBK：为
    0xBAU, 0xCBU, 0xD0U, 0xC4U,             // GBK：核心
    0xB5U, 0xC4U,                           // GBK：的
    0xC6U, 0xBDU, 0xCCU, 0xA8U,             // GBK：平台
    0xD0U, 0xCDU,                           // GBK：型
    0xC6U, 0xF3U, 0xD2U, 0xB5U              // GBK：企业
};

// 6. 提供整套解决方案
static const uint8_t g_local_text6[] =
{
    0xCCU, 0xE1U, 0xB9U, 0xA9U,             // GBK：提供
    0xD5U, 0xFBU, 0xCCU, 0xD7U,             // GBK：整套
    0xBDU, 0xE2U, 0xBEU, 0xF6U,             // GBK：解决
    0xB7U, 0xBDU, 0xB0U, 0xB8U              // GBK：方案
};

// 7. USB微型热敏打印机方案演示
static const uint8_t g_local_text7[] =
{
    0x55U, 0x53U, 0x42U,                    // ASCII：USB
    0xCEU, 0xA2U, 0xD0U, 0xCDU,             // GBK：微型
    0xC8U, 0xC8U, 0xC3U, 0xF4U,             // GBK：热敏
    0xB4U, 0xF2U, 0xD3U, 0xA1U,             // GBK：打印
    0xBBU, 0xFAU,                           // GBK：机
    0xB7U, 0xBDU, 0xB0U, 0xB8U,             // GBK：方案
    0xD1U, 0xDDU, 0xCAU, 0xBEU              // GBK：演示
};
#endif

static uint8_t g_text_bitmap[FONT24_HEIGHT][FONT24_LINE_BYTES]; // 本地文字或图片分块共用的24x384点阵缓冲区
static char g_log_buffer[96];                                  // USART1诊断文本格式化缓冲区
static LocalPrintState g_state;                                // 当前演示运行状态
static uint8_t g_key_candidate;                                // 最近一次读取的候选按键状态：0弹起，1按下
static uint8_t g_key_stable;                                   // 已通过20毫秒消抖的稳定按键状态
static uint32_t g_key_change_tick;                             // 候选按键状态最后变化的毫秒时刻
static uint32_t g_next_allowed_tick;                           // 冷却结束、允许下次任务的毫秒时刻

/*
- LocalPrintDemo_Log：通过USART1发送一条短诊断文本
- 1. 检查USART1诊断开关和字符串指针
- 2. 计算受控长度并阻塞发送到USART1
- 入参：
- text：以0结尾的诊断文本
- 返回值：
- 无
*/
static void LocalPrintDemo_Log(const char *text)
{
  size_t length; // 当前诊断文本的字节数

  if ((USART1_DIAGNOSTICS_ENABLED == 0U) || (text == NULL))
  {
    return;
  }
  length = strlen(text);
  if (length > 0U)
  {
    (void)HAL_UART_Transmit(&huart1, (uint8_t *)text, (uint16_t)length, 100U);
  }
}

/*
- LocalPrintDemo_LogValue：格式化并输出一个名称和32位十六进制值
- 1. 检查USART1诊断开关
- 2. 使用静态缓冲区生成固定格式文本并检查长度
- 3. 通过USART1发送
- 入参：
- name：数值名称
- value：需要显示的32位数值
- 返回值：
- 无
*/
static void LocalPrintDemo_LogValue(const char *name, uint32_t value)
{
  int length; // snprintf返回的格式化字符数

  if (USART1_DIAGNOSTICS_ENABLED == 0U)
  {
    return;
  }

  length = snprintf(g_log_buffer, sizeof(g_log_buffer), "%s0x%08lX\r\n", name, (unsigned long)value);
  if ((length > 0) && ((size_t)length < sizeof(g_log_buffer)))
  {
    (void)HAL_UART_Transmit(&huart1, (uint8_t *)g_log_buffer, (uint16_t)length, 100U);
  }
}

#if LOCAL_PRINT_DEMO_MODE != LOCAL_PRINT_DEMO_MODE_IMAGE
/*
- LocalPrintDemo_LogFontReport：输出A、你、好三个字库样本的诊断报告
- 1. 分别输出三个样本的Flash地址和字模长度
- 2. 分别输出三个样本摘要和组合摘要
- 入参：
- report：Font24已校验通过的样本报告
- 返回值：
- 无
*/
static void LocalPrintDemo_LogFontReport(const Font24_SampleReport *report)
{
  if (report == NULL)
  {
    return;
  }

  LocalPrintDemo_LogValue("FONT A ADDR=", report->ascii_a_address);
  LocalPrintDemo_LogValue("FONT A LEN=", report->ascii_a_length);
  LocalPrintDemo_LogValue("FONT A HASH=", report->ascii_a_checksum);
  LocalPrintDemo_LogValue("FONT NI ADDR=", report->ni_address);
  LocalPrintDemo_LogValue("FONT NI LEN=", report->ni_length);
  LocalPrintDemo_LogValue("FONT NI HASH=", report->ni_checksum);
  LocalPrintDemo_LogValue("FONT HAO ADDR=", report->hao_address);
  LocalPrintDemo_LogValue("FONT HAO LEN=", report->hao_length);
  LocalPrintDemo_LogValue("FONT HAO HASH=", report->hao_checksum);
  LocalPrintDemo_LogValue("FONT ALL HASH=", report->combined_checksum);
}

/*
- LocalPrintDemo_IsAcceptedJedecId：判断读取到的器件是否为允许的128 Mbit SPI NOR
- 1. 接受常见W25Q128JV标识EF4018
- 2. 接受同容量的Winbond兼容系列标识EF7018
- 3. 接受实际板卡读到的Dosilicon DS25Q4AA系列标识E54018
- 入参：
- jedec_id：24位JEDEC器件标识
- 返回值：
- 1：标识属于允许的W25Q128
- 0：标识不匹配，本地打印必须禁用
*/
static uint8_t LocalPrintDemo_IsAcceptedJedecId(uint32_t jedec_id)
{
  return ((jedec_id == 0x00EF4018UL) || (jedec_id == 0x00EF7018UL) || (jedec_id == 0x00E54018UL)) ? 1U : 0U;
}
#endif

/*
- LocalPrintDemo_TimeReached：以支持HAL时基回绕的方式判断截止时刻是否到达
- 1. 计算当前时刻与截止时刻的有符号差值
- 2. 差值大于等于0时认为已经到达
- 入参：
- now：当前HAL毫秒时刻
- deadline：目标截止时刻
- 返回值：
- 1：已经到达或超过截止时刻
- 0：仍处于等待区间
*/
static uint8_t LocalPrintDemo_TimeReached(uint32_t now, uint32_t deadline)
{
  return (((int32_t)(now - deadline)) >= 0) ? 1U : 0U;
}

#if LOCAL_PRINT_DEMO_MODE == LOCAL_PRINT_DEMO_MODE_IMAGE
/*
- LocalPrintDemo_PrintCmsLogo：把320x107单色CMS Logo居中分块打印到384点机芯
- 1. 每次清空24行、每行48字节的共用点阵缓冲区
- 2. 将图片每行40字节复制到左右各4字节留白的居中位置
- 3. 每块最多提交16个有效点行，为单次机芯功率任务的2秒上限保留余量
- 4. 块间不额外走纸，最后一块完成后执行默认末尾露纸
- 入参：
- 无
- 返回值：
- THERMAL_PRINTER_STATUS_OK：107个图片点行和末尾露纸全部完成
- 其他：透传任一图片分块的机芯打印错误状态
*/
static ThermalPrinter_Status LocalPrintDemo_PrintCmsLogo(void)
{
  uint16_t source_row;           // 当前图片分块在107行源点阵中的起始行
  uint16_t chunk_row;            // 当前分块内正在复制的点行下标
  uint16_t chunk_rows;           // 当前分块需要打印的有效点行数，范围1至LOCAL_PRINT_IMAGE_CHUNK_ROWS
  uint16_t trailing_feed_rows;   // 当前分块结束后的额外走纸量，非末块为0
  ThermalPrinter_Status status;  // 当前图片分块的机芯打印结果

  source_row = 0U;
  status = THERMAL_PRINTER_STATUS_OK;
  while (source_row < CMS_LOGO_HEIGHT_ROWS)
  {
    chunk_rows = CMS_LOGO_HEIGHT_ROWS - source_row;
    if (chunk_rows > LOCAL_PRINT_IMAGE_CHUNK_ROWS)
    {
      chunk_rows = LOCAL_PRINT_IMAGE_CHUNK_ROWS;
    }

    (void)memset(g_text_bitmap, 0, sizeof(g_text_bitmap));
    for (chunk_row = 0U; chunk_row < chunk_rows; chunk_row++)
    {
      (void)memcpy(&g_text_bitmap[chunk_row][(FONT24_LINE_BYTES - CMS_LOGO_ROW_BYTES) / 2U],
                   &gImage_CmsLogo_pic[(uint32_t)(source_row + chunk_row) * CMS_LOGO_ROW_BYTES],
                   CMS_LOGO_ROW_BYTES);
    }

    trailing_feed_rows = ((source_row + chunk_rows) >= CMS_LOGO_HEIGHT_ROWS) ? THERMAL_PRINTER_DEFAULT_FINAL_FEED_ROWS : 0U;
    status = ThermalPrinter_PrintBitmapRows(&g_text_bitmap[0][0], chunk_rows, THERMAL_PRINTER_INITIAL_HEAT_US, trailing_feed_rows);
    if (status != THERMAL_PRINTER_STATUS_OK)
    {
      return status;
    }
    source_row = (uint16_t)(source_row + chunk_rows);
  }
  return status;
}
#endif

/*
- LocalPrintDemo_RunSelectedMode：执行当前编译选择的单次本地测试任务
- 1. 字库模式只重新读取并校验样本
- 2. 电机模式只走纸并强制保持全部STB关闭
- 3. 图案、文字或图片模式使用THERMAL_PRINTER_INITIAL_HEAT_US指定的受限脉冲打印
- 4. 图片模式把320x107点阵居中分成最多16行一块连续打印
- 5. 输出任务结果，失败时再次执行紧急停止
- 入参：
- 无
- 返回值：
- 无
*/
static void LocalPrintDemo_RunSelectedMode(void)
{
#if LOCAL_PRINT_DEMO_MODE == LOCAL_PRINT_DEMO_MODE_FONT_CHECK
  Font24_SampleReport font_report;   // A、你、好三个字库样本的诊断报告
  Font24_Status font_status;         // 字库校验返回状态
#else
  ThermalPrinter_Status print_status;// 机芯任务返回状态
#endif

  g_state = LOCAL_PRINT_STATE_BUSY;

#if LOCAL_PRINT_DEMO_MODE == LOCAL_PRINT_DEMO_MODE_FONT_CHECK
  font_status = Font24_ValidateSamples(&font_report);
  if (font_status == FONT24_STATUS_OK)
  {
    LocalPrintDemo_LogFontReport(&font_report);
    LocalPrintDemo_Log("FONT CHECK OK\r\n");
  }
  else
  {
    LocalPrintDemo_LogValue("FONT ERROR=", (uint32_t)font_status);
    g_state = LOCAL_PRINT_STATE_DISABLED;
    return;
  }
  g_next_allowed_tick = HAL_GetTick() + LOCAL_PRINT_COOLDOWN_MS;
  g_state = LOCAL_PRINT_STATE_READY;
  return;
#elif LOCAL_PRINT_DEMO_MODE == LOCAL_PRINT_DEMO_MODE_MOTOR_TEST
  print_status = ThermalPrinter_FeedRows(32U);
#elif LOCAL_PRINT_DEMO_MODE == LOCAL_PRINT_DEMO_MODE_PATTERN
  print_status = ThermalPrinter_PrintSparsePattern(THERMAL_PRINTER_INITIAL_HEAT_US);
#elif LOCAL_PRINT_DEMO_MODE == LOCAL_PRINT_DEMO_MODE_TEXT
  print_status = ThermalPrinter_PrintBitmap24(g_text_bitmap, THERMAL_PRINTER_INITIAL_HEAT_US, THERMAL_PRINTER_DEFAULT_FINAL_FEED_ROWS);
#elif LOCAL_PRINT_DEMO_MODE == LOCAL_PRINT_DEMO_MODE_IMAGE
  print_status = LocalPrintDemo_PrintCmsLogo();
#else
#error "Unsupported LOCAL_PRINT_DEMO_MODE"
#endif

#if LOCAL_PRINT_DEMO_MODE != LOCAL_PRINT_DEMO_MODE_FONT_CHECK
  if (print_status == THERMAL_PRINTER_STATUS_OK)
  {
    LocalPrintDemo_Log("LOCAL TASK OK\r\n");
  }
  else
  {
    ThermalPrinter_EmergencyStop();
    LocalPrintDemo_LogValue("LOCAL TASK ERROR=", (uint32_t)print_status);
  }
  g_next_allowed_tick = HAL_GetTick() + LOCAL_PRINT_COOLDOWN_MS;
  g_state = LOCAL_PRINT_STATE_READY;
#endif
}

/*
- LocalPrintDemo_Init：初始化本地字库和按键打印演示
- 1. 初始化机芯安全状态并启动TIM2
- 2. 图片模式的数据位于内部Flash，只记录图片参数，不依赖W25Q128字库
- 3. 其他模式读取并校验W25Q128、字模样本并预排固定测试字符串
- 4. 当前模式所需的任一步失败都保持断电并禁用按键任务
- 入参：
- 无
- 返回值：
- 无；结果通过USART1日志和内部状态表示
*/
void LocalPrintDemo_Init(void)
{
#if LOCAL_PRINT_DEMO_MODE != LOCAL_PRINT_DEMO_MODE_IMAGE
  uint32_t jedec_id;                 // W25Q128的24位JEDEC标识
  uint16_t used_width;               // 固定测试字符串实际占用点数
  Font24_SampleReport font_report;   // A、你、好三个字库样本的诊断报告
  W25Q128_Status flash_status;       // W25Q128读取状态
  Font24_Status font_status;         // 字库校验和排版状态
#endif
  ThermalPrinter_Status print_status;// 机芯安全初始化状态

  g_state = LOCAL_PRINT_STATE_DISABLED;
  g_key_candidate = 0U;
  g_key_stable = 0U;
  g_key_change_tick = HAL_GetTick();
  g_next_allowed_tick = HAL_GetTick();

  print_status = ThermalPrinter_Init();
#if LOCAL_PRINT_DEMO_MODE != LOCAL_PRINT_DEMO_MODE_IMAGE
  W25Q128_InitSafe();
#endif
  if (print_status != THERMAL_PRINTER_STATUS_OK)
  {
    LocalPrintDemo_LogValue("PRINTER INIT ERROR=", (uint32_t)print_status);
    return;
  }

#if LOCAL_PRINT_DEMO_MODE != LOCAL_PRINT_DEMO_MODE_IMAGE
  flash_status = W25Q128_ReadJedecId(&jedec_id);
  LocalPrintDemo_LogValue("W25Q JEDEC=", jedec_id);
  if (flash_status != W25Q128_STATUS_OK)
  {
    LocalPrintDemo_LogValue("W25Q SPI ERROR=", (uint32_t)flash_status);
    return;
  }
  if (LocalPrintDemo_IsAcceptedJedecId(jedec_id) == 0U)
  {
    LocalPrintDemo_Log("W25Q UNSUPPORTED ID\r\n");
    return;
  }

  font_status = Font24_ValidateSamples(&font_report);
  if (font_status != FONT24_STATUS_OK)
  {
    LocalPrintDemo_LogValue("FONT ERROR=", (uint32_t)font_status);
    return;
  }
  LocalPrintDemo_LogFontReport(&font_report);

  font_status = Font24_RenderText(g_local_text7, (uint16_t)sizeof(g_local_text7), g_text_bitmap, &used_width);
  if (font_status != FONT24_STATUS_OK)
  {
    LocalPrintDemo_LogValue("RENDER ERROR=", (uint32_t)font_status);
    return;
  }
  LocalPrintDemo_LogValue("TEXT WIDTH=", used_width);
#endif
  LocalPrintDemo_LogValue("LOCAL MODE=", LOCAL_PRINT_DEMO_MODE);
  #if LOCAL_PRINT_DEMO_MODE == LOCAL_PRINT_DEMO_MODE_IMAGE
  LocalPrintDemo_LogValue("IMAGE WIDTH=", CMS_LOGO_WIDTH_DOTS);
  LocalPrintDemo_LogValue("IMAGE HEIGHT=", CMS_LOGO_HEIGHT_ROWS);
  #endif
  #if (LOCAL_PRINT_DEMO_MODE == LOCAL_PRINT_DEMO_MODE_PATTERN) || (LOCAL_PRINT_DEMO_MODE == LOCAL_PRINT_DEMO_MODE_TEXT) || (LOCAL_PRINT_DEMO_MODE == LOCAL_PRINT_DEMO_MODE_IMAGE)
  LocalPrintDemo_LogValue("HEAT US=", THERMAL_PRINTER_INITIAL_HEAT_US);
  #endif
  LocalPrintDemo_LogValue("COOLDOWN MS=", LOCAL_PRINT_COOLDOWN_MS);
  LocalPrintDemo_Log("LOCAL DEMO READY\r\n");
  g_state = LOCAL_PRINT_STATE_READY;
}

/*
- LocalPrintDemo_Process：在主循环中消抖PA0，并在USB未占用机芯时执行一次本地打印
- 1. 无论USB是否忙碌都持续读取按键，以保证按下和释放事件不会滞留
- 2. 候选状态稳定20毫秒后更新稳定状态
- 3. 稳定状态首次变为按下且冷却结束时，检查上层给出的机芯使用许可
- 4. 允许时执行本地任务；USB忙碌时只输出提示并消费本次按下事件
- 5. 按住期间不重复触发，释放后才允许下一次按下
- 入参：
- print_allowed：1表示USB任务和接收队列均空闲，本地任务可以独占机芯；0表示本次按下不得打印
- 返回值：
- 无
*/
void LocalPrintDemo_Process(uint8_t print_allowed)
{
  uint32_t now;    // 当前HAL毫秒时刻
  uint8_t raw_key; // 当前PA0原始按键状态：0弹起，1按下

  if (g_state == LOCAL_PRINT_STATE_DISABLED)
  {
    return;
  }

  now = HAL_GetTick();
  raw_key = (HAL_GPIO_ReadPin(KEY_GPIO_Port, KEY_Pin) == GPIO_PIN_RESET) ? 1U : 0U;
  if (raw_key != g_key_candidate)
  {
    g_key_candidate = raw_key;
    g_key_change_tick = now;
    return;
  }

  if ((g_key_candidate != g_key_stable) && ((now - g_key_change_tick) >= LOCAL_PRINT_DEBOUNCE_MS))
  {
    g_key_stable = g_key_candidate;
    if ((g_key_stable != 0U) && (g_state == LOCAL_PRINT_STATE_READY) && (LocalPrintDemo_TimeReached(now, g_next_allowed_tick) != 0U))
    {
      if (print_allowed != 0U)
      {
        LocalPrintDemo_RunSelectedMode();
      }
      else
      {
        LocalPrintDemo_Log("LOCAL BLOCKED: USB BUSY\r\n");
      }
    }
  }
}
