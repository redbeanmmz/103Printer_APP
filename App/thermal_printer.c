#include "thermal_printer.h"

#include <string.h>

#include "main.h"
#include "spi.h"
#include "tim.h"

#define THERMAL_PRINTER_GROUP_COUNT        6U    // JX-2R-01共有六个64点加热组
#define THERMAL_PRINTER_GROUP_BYTES        8U    // 每个64点加热组对应8字节
#define THERMAL_PRINTER_HEAT_PASS_COUNT     4U    // 每组64点拆成4次加热，每次最多同时导通16点
#define THERMAL_PRINTER_LAT_PULSE_US       1U    // LAT低脉冲时间
#define THERMAL_PRINTER_POWER_SETTLE_MS   10U    // 打印功率开启后的稳定等待时间
#define THERMAL_PRINTER_JOB_TIMEOUT_MS  2000U    // 单次短任务允许的最大功率开启时间
#define THERMAL_PRINTER_SPI_TIMEOUT_MS    20U    // 单点行SPI2发送超时时间
#define THERMAL_PRINTER_ADC_TIMEOUT_MS      2U    // ADC1单次转换最长等待时间
#define THERMAL_PRINTER_ADC_CAL_TIMEOUT_MS 10U    // ADC1复位校准和校准最长等待时间
#define THERMAL_PRINTER_ADC_OPEN_THRESHOLD 4070U  // 接近12位满量程时视为热敏电阻开路
#define THERMAL_PRINTER_BUZZER_PERIOD       487U  // 1MHz TIM2下产生约2.049kHz PWM的ARR值
#define THERMAL_PRINTER_BUZZER_PULSE        244U  // 蜂鸣器PWM约50%占空比
#define THERMAL_PRINTER_TIMER_PERIOD      65535U  // 机芯微秒延时使用的TIM2自由运行周期
#define THERMAL_PRINTER_OVER_TEMP_BEEP_MS   500U  // 过温连续告警时长
#define THERMAL_PRINTER_PAPER_BEEP_MS       100U  // 缺纸每声短响时长
#define THERMAL_PRINTER_PAPER_GAP_MS        100U  // 缺纸三声之间的间隔
#define THERMAL_PRINTER_PAPER_BEEP_COUNT      3U  // 缺纸提示的短响次数
#define THERMAL_PRINTER_PAPER_DEBOUNCE_SAMPLES 3U // PHE状态连续一致的确认采样次数
#define THERMAL_PRINTER_PAPER_DEBOUNCE_MS      5U // PHE相邻确认采样的间隔毫秒数
#define THERMAL_PRINTER_PAPER_EJECT_PHASE_US 2000U // 纸尾排出时每个电机相位保持2ms，对应约500PPS

typedef struct
{
  int8_t temperature_c; // 规格书温度点，单位摄氏度
  uint16_t adc_count;    // 10k上拉、3.3V参考下该阻值对应的12位ADC读数
} ThermalPrinter_TemperaturePoint; // 热敏电阻规格表的离散温度点，不进行插值

static const uint8_t g_motor_phase_table[8][4] =
{
  {1U, 0U, 0U, 1U},
  {0U, 0U, 0U, 1U},
  {0U, 1U, 0U, 1U},
  {0U, 1U, 0U, 0U},
  {0U, 1U, 1U, 0U},
  {0U, 0U, 1U, 0U},
  {1U, 0U, 1U, 0U},
  {1U, 0U, 0U, 0U}
}; // 八相半步表，列顺序依次对应IN1、IN2、IN3、IN4

static const uint8_t g_heat_pass_masks[THERMAL_PRINTER_HEAT_PASS_COUNT] =
{
  0x88U, // 第1次保留每字节bit7和bit3，每个64点组最多导通16点
  0x44U, // 第2次保留每字节bit6和bit2
  0x22U, // 第3次保留每字节bit5和bit1
  0x11U  // 第4次保留每字节bit4和bit0
}; // 四个掩码互不重叠且并集为0xFF，保证每个黑点只加热一次

static const ThermalPrinter_TemperaturePoint g_temperature_table[] =
{
  {-20, 3948U}, {-15, 3907U}, {-10, 3877U}, {-5, 3789U},
  {  0, 3723U}, {  5, 3630U}, { 10, 3510U}, {15, 3378U},
  { 20, 3233U}, { 25, 3071U}, { 30, 2898U}, {35, 2712U},
  { 40, 2514U}, { 45, 2322U}, { 50, 2126U}, {55, 1929U},
  { 60, 1743U}, { 65, 1567U}, { 70, 1403U}, {75, 1251U}
}; // JX-2R-01温阻表换算后的ADC查表值，区间内向更高温度档取值

static uint8_t g_tx_line[FONT24_LINE_BYTES]; // 实际发送给打印头的一行48字节数据
static uint8_t g_motor_phase;                // 当前电机相位下标，范围0至7
static uint8_t g_initialized;                // 0=未初始化，1=TIM2、温度ADC和安全GPIO已就绪
static uint32_t g_job_start_tick;            // 本次打开打印功率时的HAL毫秒时刻
static volatile uint8_t g_abort_requested;   // 异步停止请求：0继续任务，1尽快关热并退出
static volatile uint16_t g_last_temperature_adc; // 最近一次加热前的PA3 ADC原始读数，便于J-Link核对
static volatile int8_t g_last_temperature_c;     // 最近一次查表得到的离散温度
static uint8_t g_powered_job_active;          // 0=当前没有机芯功率任务，1=已经确认有纸并打开机芯功率
static uint8_t g_paper_tail_eject_pending;    // 0=无需排纸，1=活动任务中检测到纸尾，需要关闭STB后受限排纸
static uint8_t g_paper_empty_latched;         // 缺纸锁定：0=尚未确认缺纸，1=PHE已稳定确认无纸，重新稳定有纸后清除

/*
- ThermalPrinter_SetStrobe：设置指定STB加热选通信号
- 1. 根据group选择STB1至STB6对应GPIO
- 2. 根据enabled输出高电平加热或低电平关闭
- 入参：
- group：加热组下标，范围0至5
- enabled：1表示打开该组，0表示关闭该组
- 返回值：
- 无
*/
static void ThermalPrinter_SetStrobe(uint8_t group, uint8_t enabled)
{
  GPIO_PinState state; // 当前需要写入STB GPIO的电平

  state = (enabled != 0U) ? GPIO_PIN_SET : GPIO_PIN_RESET;
  switch (group)
  {
    case 0U: HAL_GPIO_WritePin(STB1_GPIO_Port, STB1_Pin, state); break;
    case 1U: HAL_GPIO_WritePin(STB2_GPIO_Port, STB2_Pin, state); break;
    case 2U: HAL_GPIO_WritePin(STB3_GPIO_Port, STB3_Pin, state); break;
    case 3U: HAL_GPIO_WritePin(STB4_GPIO_Port, STB4_Pin, state); break;
    case 4U: HAL_GPIO_WritePin(STB5_GPIO_Port, STB5_Pin, state); break;
    case 5U: HAL_GPIO_WritePin(STB6_GPIO_Port, STB6_Pin, state); break;
    default: break;
  }
}

/*
- ThermalPrinter_AllStrobesOff：关闭全部六路STB
- 1. 一次性把PB3至PB8对应STB输出为低
- 2. 用于上电、正常结束和异常清理
- 入参：
- 无
- 返回值：
- 无
*/
static void ThermalPrinter_AllStrobesOff(void)
{
  HAL_GPIO_WritePin(GPIOB, STB1_Pin | STB2_Pin | STB3_Pin | STB4_Pin | STB5_Pin | STB6_Pin, GPIO_PIN_RESET);
}

/*
- ThermalPrinter_MotorOff：关闭LB1836的四路电机输入
- 1. 将IN1至IN4全部置低
- 2. 释放当前电机励磁状态
- 入参：
- 无
- 返回值：
- 无
*/
static void ThermalPrinter_MotorOff(void)
{
  HAL_GPIO_WritePin(GPIOB, IN1_Pin | IN2_Pin | IN3_Pin | IN4_Pin, GPIO_PIN_RESET);
}

/*
- ThermalPrinter_BuzzerAlarm：使用PA2/TIM2_CH3输出指定次数的约2.049kHz告警声
- 1. 先关闭STB、电机和打印功率，保证告警期间机芯处于安全态
- 2. 临时把1MHz TIM2周期设为487并使用约50%占空比启动CH3
- 3. 按指定声数执行响声与间隔
- 4. 停止PWM后恢复65535周期并直接重启TIM2微秒时基
- 入参：
- beep_count：告警响声次数，必须大于0
- on_ms：每次响声持续毫秒数
- gap_ms：相邻两声之间的静音毫秒数
- 返回值：
- 无；PWM启动失败时仍恢复TIM2微秒时基
*/
static void ThermalPrinter_BuzzerAlarm(uint8_t beep_count, uint16_t on_ms, uint16_t gap_ms)
{
  uint8_t beep_index;          // 当前执行的告警声下标
  HAL_StatusTypeDef pwm_status;// 当前一声PWM启动结果

  if ((beep_count == 0U) || (on_ms == 0U))
  {
    return;
  }

  ThermalPrinter_EmergencyStop();
  __HAL_TIM_SET_AUTORELOAD(&htim2, THERMAL_PRINTER_BUZZER_PERIOD);
  __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_3, THERMAL_PRINTER_BUZZER_PULSE);
  __HAL_TIM_SET_COUNTER(&htim2, 0U);
  htim2.Instance->EGR = TIM_EGR_UG;

  for (beep_index = 0U; beep_index < beep_count; beep_index++)
  {
    pwm_status = HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_3);
    HAL_Delay(on_ms);
    if (pwm_status == HAL_OK)
    {
      (void)HAL_TIM_PWM_Stop(&htim2, TIM_CHANNEL_3);
    }
    if ((beep_index + 1U) < beep_count)
    {
      HAL_Delay(gap_ms);
    }
  }

  __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_3, 0U);
  __HAL_TIM_SET_AUTORELOAD(&htim2, THERMAL_PRINTER_TIMER_PERIOD);
  __HAL_TIM_SET_COUNTER(&htim2, 0U);
  htim2.Instance->EGR = TIM_EGR_UG;
  __HAL_TIM_ENABLE(&htim2);
}

/*
- ThermalPrinter_InitTemperatureAdc：初始化PA3和ADC1通道3的单次转换及校准
- 1. 把PA3重配置为模拟输入，并打开ADC1时钟
- 2. 将ADC时钟设为72MHz除6，配置通道3和239.5周期采样时间
- 3. 上电ADC后依次执行校准复位和校准，两步都有超时保护
- 入参：
- 无
- 返回值：
- THERMAL_PRINTER_STATUS_OK：ADC1初始化和校准成功
- THERMAL_PRINTER_STATUS_ADC_ERROR：校准复位或校准超时
*/
static ThermalPrinter_Status ThermalPrinter_InitTemperatureAdc(void)
{
  GPIO_InitTypeDef gpio_init = {0}; // PA3模拟输入配置
  uint32_t start_tick;              // ADC校准阶段的超时起始时刻

  __HAL_RCC_GPIOA_CLK_ENABLE();
  gpio_init.Pin = THERMISTOR_Pin;
  gpio_init.Mode = GPIO_MODE_ANALOG;
  HAL_GPIO_Init(THERMISTOR_GPIO_Port, &gpio_init);

  MODIFY_REG(RCC->CFGR, RCC_CFGR_ADCPRE, RCC_CFGR_ADCPRE_DIV6);
  __HAL_RCC_ADC1_CLK_ENABLE();
  ADC1->CR1 = 0U;
  ADC1->CR2 = 0U;
  ADC1->SMPR1 = 0U;
  ADC1->SMPR2 = ADC_SMPR2_SMP3;
  ADC1->SQR1 = 0U;
  ADC1->SQR2 = 0U;
  ADC1->SQR3 = 3U;
  ADC1->CR2 = ADC_CR2_EXTSEL | ADC_CR2_EXTTRIG | ADC_CR2_ADON;
  HAL_Delay(1U);

  SET_BIT(ADC1->CR2, ADC_CR2_RSTCAL);
  start_tick = HAL_GetTick();
  while (READ_BIT(ADC1->CR2, ADC_CR2_RSTCAL) != 0U)
  {
    if ((HAL_GetTick() - start_tick) >= THERMAL_PRINTER_ADC_CAL_TIMEOUT_MS)
    {
      return THERMAL_PRINTER_STATUS_ADC_ERROR;
    }
  }

  SET_BIT(ADC1->CR2, ADC_CR2_CAL);
  start_tick = HAL_GetTick();
  while (READ_BIT(ADC1->CR2, ADC_CR2_CAL) != 0U)
  {
    if ((HAL_GetTick() - start_tick) >= THERMAL_PRINTER_ADC_CAL_TIMEOUT_MS)
    {
      return THERMAL_PRINTER_STATUS_ADC_ERROR;
    }
  }
  return THERMAL_PRINTER_STATUS_OK;
}

/*
- ThermalPrinter_ReadTemperatureAdc：触发一次PA3/ADC1通道3转换并返回12位原始值
- 1. 清理上次状态并用SWSTART启动规则组单次转换
- 2. 等待EOC置位，超过2毫秒则退出
- 3. 读取DR低12位写入调用方缓冲区
- 入参：
- sample：用于返回ADC原始读数的指针
- 返回值：
- THERMAL_PRINTER_STATUS_OK：转换成功
- THERMAL_PRINTER_STATUS_ADC_ERROR：sample为空或ADC转换超时
*/
static ThermalPrinter_Status ThermalPrinter_ReadTemperatureAdc(uint16_t *sample)
{
  uint32_t start_tick; // 本次ADC转换的超时起始时刻

  if (sample == NULL)
  {
    return THERMAL_PRINTER_STATUS_ADC_ERROR;
  }

  ADC1->SR = 0U;
  SET_BIT(ADC1->CR2, ADC_CR2_SWSTART);
  start_tick = HAL_GetTick();
  while (READ_BIT(ADC1->SR, ADC_SR_EOC) == 0U)
  {
    if ((HAL_GetTick() - start_tick) >= THERMAL_PRINTER_ADC_TIMEOUT_MS)
    {
      return THERMAL_PRINTER_STATUS_ADC_ERROR;
    }
  }
  *sample = (uint16_t)(ADC1->DR & 0x0FFFU);
  return THERMAL_PRINTER_STATUS_OK;
}

/*
- ThermalPrinter_AdcToTemperature：按JX-2R-01温阻表把ADC读数转换成离散温度档
- 1. 从低温到高温扫描固定查表
- 2. 区间内选择下一个更高温度档，不使用公式或插值
- 3. 超出表格高温端时饱和为75摄氏度
- 入参：
- sample：PA3的12位ADC原始读数
- 返回值：
- 表格中的离散温度值，范围-20至75摄氏度
*/
static int8_t ThermalPrinter_AdcToTemperature(uint16_t sample)
{
  uint8_t index; // 当前比较的温度表下标

  for (index = 0U; index < (uint8_t)(sizeof(g_temperature_table) / sizeof(g_temperature_table[0])); index++)
  {
    if (sample >= g_temperature_table[index].adc_count)
    {
      return g_temperature_table[index].temperature_c;
    }
  }
  return g_temperature_table[(sizeof(g_temperature_table) / sizeof(g_temperature_table[0])) - 1U].temperature_c;
}

/*
- ThermalPrinter_CheckTemperatureBeforeHeating：在每次STB导通前检查打印头温度
- 1. 读取PA3 ADC原始值并保存调试记录
- 2. 对接近满量程的热敏电阻开路值执行失效安全退出
- 3. 从离散温度表取值，超过65摄氏度时先停机再连续蜂鸣0.5秒
- 入参：
- 无
- 返回值：
- THERMAL_PRINTER_STATUS_OK：当前温度允许加热
- THERMAL_PRINTER_STATUS_ADC_ERROR：ADC转换失败或热敏电阻开路
- THERMAL_PRINTER_STATUS_OVER_TEMPERATURE：查表温度超过设定上限
*/
static ThermalPrinter_Status ThermalPrinter_CheckTemperatureBeforeHeating(void)
{
  uint16_t sample;             // 本次PA3 ADC原始读数
  ThermalPrinter_Status status;// ADC转换返回状态

  status = ThermalPrinter_ReadTemperatureAdc(&sample);
  if (status != THERMAL_PRINTER_STATUS_OK)
  {
    ThermalPrinter_BuzzerAlarm(1U, THERMAL_PRINTER_OVER_TEMP_BEEP_MS, 0U);
    return status;
  }

  g_last_temperature_adc = sample;
  if (sample >= THERMAL_PRINTER_ADC_OPEN_THRESHOLD)
  {
    ThermalPrinter_BuzzerAlarm(1U, THERMAL_PRINTER_OVER_TEMP_BEEP_MS, 0U);
    return THERMAL_PRINTER_STATUS_ADC_ERROR;
  }

  g_last_temperature_c = ThermalPrinter_AdcToTemperature(sample);
  if (g_last_temperature_c > THERMAL_PRINTER_MAX_TEMPERATURE_C)
  {
    ThermalPrinter_BuzzerAlarm(1U, THERMAL_PRINTER_OVER_TEMP_BEEP_MS, 0U);
    return THERMAL_PRINTER_STATUS_OVER_TEMPERATURE;
  }
  return THERMAL_PRINTER_STATUS_OK;
}

/*
- ThermalPrinter_ConfirmPaperPinState：对指定PHE电平执行短时间连续采样确认
- 1. 连续读取PB0/PHE三次
- 2. 任意一次与期望电平不一致就立即判定未稳定
- 3. 相邻采样间隔5毫秒，避免纸张抖动或瞬时干扰触发缺纸
- 入参：
- expected_state：需要确认的PHE电平，GPIO_PIN_SET表示有纸，GPIO_PIN_RESET表示无纸
- 返回值：
- 1：PHE在全部采样中均保持期望电平
- 0：采样期间出现不同电平
*/
static uint8_t ThermalPrinter_ConfirmPaperPinState(GPIO_PinState expected_state)
{
  uint8_t sample_index; // 当前PHE确认采样下标，范围0至THERMAL_PRINTER_PAPER_DEBOUNCE_SAMPLES-1

  for (sample_index = 0U; sample_index < THERMAL_PRINTER_PAPER_DEBOUNCE_SAMPLES; sample_index++)
  {
    if (HAL_GPIO_ReadPin(PHE_GPIO_Port, PHE_Pin) != expected_state)
    {
      return 0U;
    }
    if ((sample_index + 1U) < THERMAL_PRINTER_PAPER_DEBOUNCE_SAMPLES)
    {
      HAL_Delay(THERMAL_PRINTER_PAPER_DEBOUNCE_MS);
    }
  }
  return 1U;
}

/*
- ThermalPrinter_CheckPaper：在加热或普通电机点行动作前确认PB0/PHE纸张状态
- 1. PHE为高电平时立即允许当前动作
- 2. PHE为低电平时经过连续采样确认，瞬时低电平仍按有纸处理
- 3. 稳定缺纸时锁定缺纸状态；若机芯功率任务已开始，则记录需要执行纸尾排出
- 4. 本函数只返回状态，不蜂鸣、不关机，保证上层能先完成纯电机排纸
- 入参：
- 无
- 返回值：
- THERMAL_PRINTER_STATUS_OK：当前有纸或低电平未通过消抖确认
- THERMAL_PRINTER_STATUS_OUT_OF_PAPER：PHE已稳定确认缺纸
*/
static ThermalPrinter_Status ThermalPrinter_CheckPaper(void)
{
  if (HAL_GPIO_ReadPin(PHE_GPIO_Port, PHE_Pin) == GPIO_PIN_SET)
  {
    return THERMAL_PRINTER_STATUS_OK;
  }
  if (ThermalPrinter_ConfirmPaperPinState(GPIO_PIN_RESET) == 0U)
  {
    return THERMAL_PRINTER_STATUS_OK;
  }

  g_paper_empty_latched = 1U;
  if (g_powered_job_active != 0U)
  {
    g_paper_tail_eject_pending = 1U;
  }
  return THERMAL_PRINTER_STATUS_OUT_OF_PAPER;
}

/*
- ThermalPrinter_DelayUs：使用1MHz TIM2执行阻塞微秒延时
- 1. 记录TIM2当前16位计数值
- 2. 使用无符号差值等待指定微秒数并自动处理回绕
- 入参：
- microseconds：需要等待的微秒数，必须小于TIM2周期
- 返回值：
- 无
*/
static void ThermalPrinter_DelayUs(uint16_t microseconds)
{
  uint16_t start; // 延时开始时的TIM2计数值

  start = (uint16_t)__HAL_TIM_GET_COUNTER(&htim2);
  while ((uint16_t)((uint16_t)__HAL_TIM_GET_COUNTER(&htim2) - start) < microseconds)
  {
  }
}

/*
- ThermalPrinter_JobTimedOut：判断打印功率开启时间是否超过2秒
- 1. 读取当前HAL毫秒时刻
- 2. 通过无符号差值与任务上限比较
- 入参：
- 无
- 返回值：
- 1：任务已经超时
- 0：任务仍在允许时间内
*/
static uint8_t ThermalPrinter_JobTimedOut(void)
{
  return ((HAL_GetTick() - g_job_start_tick) >= THERMAL_PRINTER_JOB_TIMEOUT_MS) ? 1U : 0U;
}

/*
- ThermalPrinter_StopStatus：检查当前任务是否收到异步停止请求或已经超时
- 1. 优先检查USB Reset等路径设置的停止标志
- 2. 再检查打印功率开启时间是否超过硬限制
- 入参：
- 无
- 返回值：
- THERMAL_PRINTER_STATUS_OK：任务可以继续
- THERMAL_PRINTER_STATUS_ABORTED：收到异步停止请求
- THERMAL_PRINTER_STATUS_TIMEOUT：功率开启时间超过2秒
*/
static ThermalPrinter_Status ThermalPrinter_StopStatus(void)
{
  if (g_abort_requested != 0U)
  {
    return THERMAL_PRINTER_STATUS_ABORTED;
  }
  if (ThermalPrinter_JobTimedOut() != 0U)
  {
    return THERMAL_PRINTER_STATUS_TIMEOUT;
  }
  return THERMAL_PRINTER_STATUS_OK;
}

/*
- ThermalPrinter_SetMotorPhase：把八相表中的一个相位输出到LB1836
- 1. 读取指定相位的IN1至IN4电平
- 2. 分别写入实际PB11、PB10、PB2和PB1
- 入参：
- phase：电机相位下标，函数只使用其低3位
- 返回值：
- 无
*/
static void ThermalPrinter_SetMotorPhase(uint8_t phase)
{
  const uint8_t *values; // 当前相位的IN1至IN4四个逻辑值

  values = g_motor_phase_table[phase & 0x07U];
  HAL_GPIO_WritePin(IN1_GPIO_Port, IN1_Pin, (values[0] != 0U) ? GPIO_PIN_SET : GPIO_PIN_RESET);
  HAL_GPIO_WritePin(IN2_GPIO_Port, IN2_Pin, (values[1] != 0U) ? GPIO_PIN_SET : GPIO_PIN_RESET);
  HAL_GPIO_WritePin(IN3_GPIO_Port, IN3_Pin, (values[2] != 0U) ? GPIO_PIN_SET : GPIO_PIN_RESET);
  HAL_GPIO_WritePin(IN4_GPIO_Port, IN4_Pin, (values[3] != 0U) ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

/*
- ThermalPrinter_AdvanceMotorRowUnchecked：不读取PHE地推进一个打印点行
- 1. 组合已校准方向常量和本次反向标志，推进或回退电机相位下标
- 2. 每个相位前检查异步停止请求和任务功率超时
- 3. 输出四个半步相位并按调用方给定时间保持
- 4. 仅供已经完成纸张安全判断的普通走纸和受限纸尾排出路径调用
- 入参：
- phase_delay_us：每个半步相位的保持时间，单位微秒，必须大于0
- reverse：0按正常出纸方向，1按相反方向退纸
- 返回值：
- THERMAL_PRINTER_STATUS_OK：四个相位执行完成
- THERMAL_PRINTER_STATUS_INVALID_ARGUMENT：相位保持时间为0
- THERMAL_PRINTER_STATUS_TIMEOUT：任务超过允许时间
- THERMAL_PRINTER_STATUS_ABORTED：USB Reset等路径请求终止任务
*/
static ThermalPrinter_Status ThermalPrinter_AdvanceMotorRowUnchecked(uint16_t phase_delay_us, uint8_t reverse)
{
  uint8_t count; // 当前点行已经执行的半步相位数
  ThermalPrinter_Status stop_status; // 当前停止请求或超时检查结果

  if (phase_delay_us == 0U)
  {
    return THERMAL_PRINTER_STATUS_INVALID_ARGUMENT;
  }

  for (count = 0U; count < THERMAL_PRINTER_PHASES_PER_ROW; count++)
  {
    stop_status = ThermalPrinter_StopStatus();
    if (stop_status != THERMAL_PRINTER_STATUS_OK)
    {
      return stop_status;
    }
    g_motor_phase = (uint8_t)((g_motor_phase + (((THERMAL_PRINTER_MOTOR_REVERSED != 0U) ^ (reverse != 0U)) ? 7U : 1U)) & 0x07U);
    ThermalPrinter_SetMotorPhase(g_motor_phase);
    ThermalPrinter_DelayUs(phase_delay_us);
  }
  return THERMAL_PRINTER_STATUS_OK;
}

/*
- ThermalPrinter_AdvanceMotorRow：在纸张联锁保护下推进一个打印点行
- 1. 走纸前经过消抖确认PHE仍然有纸
- 2. 调用无PHE检查的底层函数完成四个半步相位
- 3. 走纸后再次检查PHE，捕获恰好在本点行内越过传感器的纸尾
- 入参：
- 无
- 返回值：
- THERMAL_PRINTER_STATUS_OK：四个相位执行完成
- THERMAL_PRINTER_STATUS_TIMEOUT：任务超过2秒
- THERMAL_PRINTER_STATUS_ABORTED：USB Reset等路径请求终止任务
- THERMAL_PRINTER_STATUS_OUT_OF_PAPER：走纸前或走纸后稳定检测到缺纸，并已请求纸尾排出
*/
static ThermalPrinter_Status ThermalPrinter_AdvanceMotorRow(void)
{
  ThermalPrinter_Status status; // 纸张检查或底层电机推进结果

  status = ThermalPrinter_CheckPaper();
  if (status != THERMAL_PRINTER_STATUS_OK)
  {
    return status;
  }

  status = ThermalPrinter_AdvanceMotorRowUnchecked(THERMAL_PRINTER_MOTOR_PHASE_DELAY_US, 0U);
  if (status != THERMAL_PRINTER_STATUS_OK)
  {
    return status;
  }
  return ThermalPrinter_CheckPaper();
}

/*
- ThermalPrinter_EjectPaperTail：在全部STB关闭后把已越过PHE的剩余纸尾送出滚轴
- 1. 强制关闭六路STB，确保排纸过程中绝不加热
- 2. 重新开始独立的2秒电机安全计时
- 3. 以约500PPS低速执行固定点行数，期间故意忽略PHE低电平
- 4. 每个电机相位仍检查USB Reset停止请求和超时
- 入参：
- 无
- 返回值：
- THERMAL_PRINTER_STATUS_OK：固定纸尾距离已经排出
- THERMAL_PRINTER_STATUS_TIMEOUT：纸尾排出超过2秒
- THERMAL_PRINTER_STATUS_ABORTED：USB Reset等路径请求终止排纸
- 其他：底层电机推进返回的参数错误
*/
static ThermalPrinter_Status ThermalPrinter_EjectPaperTail(void)
{
  uint16_t row;                // 当前已经完成的纸尾排出点行数
  ThermalPrinter_Status status;// 当前纸尾排出状态

  ThermalPrinter_AllStrobesOff();
  g_job_start_tick = HAL_GetTick();
  status = THERMAL_PRINTER_STATUS_OK;
  for (row = 0U; row < THERMAL_PRINTER_PAPER_TAIL_EJECT_ROWS; row++)
  {
    status = ThermalPrinter_AdvanceMotorRowUnchecked(THERMAL_PRINTER_PAPER_EJECT_PHASE_US, 0U);
    if (status != THERMAL_PRINTER_STATUS_OK)
    {
      break;
    }
  }
  return status;
}

#if THERMAL_PRINTER_REVERSE_DOTS
/*
- ThermalPrinter_ReverseByte：反转一个字节内的位顺序
- 1. 交换相邻位、二位组和四位组
- 2. 返回完全镜像后的字节
- 入参：
- value：需要反转位序的原始字节
- 返回值：
- 位7至位0顺序完全颠倒后的字节
*/
static uint8_t ThermalPrinter_ReverseByte(uint8_t value)
{
  value = (uint8_t)(((value & 0x55U) << 1) | ((value >> 1) & 0x55U));
  value = (uint8_t)(((value & 0x33U) << 2) | ((value >> 2) & 0x33U));
  return (uint8_t)((value << 4) | (value >> 4));
}
#endif

/*
- ThermalPrinter_PrepareTxLine：根据统一镜像选项准备实际发送点行
- 1. 正常模式直接复制48字节
- 2. 镜像模式同时反转字节顺序和每字节位顺序
- 入参：
- row：原始384点点行
- 返回值：
- 无
*/
static void ThermalPrinter_PrepareTxLine(const uint8_t *row)
{
  uint8_t index; // 当前复制或反转的点行字节下标

  for (index = 0U; index < FONT24_LINE_BYTES; index++)
  {
#if THERMAL_PRINTER_REVERSE_DOTS
    g_tx_line[FONT24_LINE_BYTES - 1U - index] = ThermalPrinter_ReverseByte(row[index]);
#else
    g_tx_line[index] = row[index];
#endif
  }
}

/*
- ThermalPrinter_GroupHasDots：判断一个64点加热组是否包含黑点
- 1. 定位该组对应的8字节点阵
- 2. 任一字节非零即判定需要加热
- 入参：
- group：加热组下标，范围0至5
- 返回值：
- 1：该组存在至少一个黑点
- 0：该组全白，可跳过加热
*/
static uint8_t ThermalPrinter_GroupHasDots(uint8_t group)
{
  uint8_t index; // 当前检查的组内字节下标
  uint8_t start; // 当前组在48字节点行中的起始下标

  start = (uint8_t)(group * THERMAL_PRINTER_GROUP_BYTES);
  for (index = 0U; index < THERMAL_PRINTER_GROUP_BYTES; index++)
  {
    if (g_tx_line[start + index] != 0U)
    {
      return 1U;
    }
  }
  return 0U;
}

/*
- ThermalPrinter_OutputDotLine：把一个384点行拆成低峰值子行并完成受限加热
- 1. 使用四个互斥位掩码把每个64点STB分区拆成四次，每次最多同时导通16点
- 2. 每次重新准备正常或镜像后的48字节点行，并只保留当前子行黑点
- 3. 通过SPI2发送当前子行，产生LAT低脉冲完成锁存
- 4. 首次加热前检查有纸，每次STB导通前读取PA3并查固定温度表
- 5. 依次使能存在黑点的STB分区，每个原始黑点在四次子行中只加热一次
- 6. 每个子行和STB脉冲前检查USB Reset停止请求及2秒功率超时
- 入参：
- row：需要输出的一行48字节点阵
- heat_pulse_us：每个黑点实际获得的加热脉冲微秒数，不得超过安全上限
- 返回值：
- THERMAL_PRINTER_STATUS_OK：发送和加热成功
- THERMAL_PRINTER_STATUS_SPI_ERROR：SPI2发送失败
- THERMAL_PRINTER_STATUS_TIMEOUT：任务超过2秒
- THERMAL_PRINTER_STATUS_ABORTED：USB Reset等路径请求终止任务
- THERMAL_PRINTER_STATUS_ADC_ERROR：PA3 ADC转换失败或热敏电阻开路
- THERMAL_PRINTER_STATUS_OVER_TEMPERATURE：查表温度超过65摄氏度
- THERMAL_PRINTER_STATUS_OUT_OF_PAPER：加热前检测到缺纸
*/
static ThermalPrinter_Status ThermalPrinter_OutputDotLine(const uint8_t *row, uint16_t heat_pulse_us)
{
  uint8_t byte_index;           // 当前应用子行掩码的点阵字节下标
  uint8_t group;                // 当前处理的STB加热组下标
  uint8_t heat_pass;            // 当前低峰值加热子行下标，范围0至3
  HAL_StatusTypeDef hal_status; // SPI2发送返回状态
  ThermalPrinter_Status stop_status; // 当前停止请求或超时检查结果

  stop_status = ThermalPrinter_CheckPaper();
  if (stop_status != THERMAL_PRINTER_STATUS_OK)
  {
    return stop_status;
  }

  for (heat_pass = 0U; heat_pass < THERMAL_PRINTER_HEAT_PASS_COUNT; heat_pass++)
  {
    stop_status = ThermalPrinter_StopStatus();
    if (stop_status != THERMAL_PRINTER_STATUS_OK)
    {
      return stop_status;
    }

    ThermalPrinter_PrepareTxLine(row);
    for (byte_index = 0U; byte_index < FONT24_LINE_BYTES; byte_index++)
    {
      g_tx_line[byte_index] &= g_heat_pass_masks[heat_pass];
    }

    hal_status = HAL_SPI_Transmit(&hspi2, g_tx_line, FONT24_LINE_BYTES, THERMAL_PRINTER_SPI_TIMEOUT_MS);
    if (hal_status != HAL_OK)
    {
      return THERMAL_PRINTER_STATUS_SPI_ERROR;
    }

    HAL_GPIO_WritePin(LAT_GPIO_Port, LAT_Pin, GPIO_PIN_RESET);
    ThermalPrinter_DelayUs(THERMAL_PRINTER_LAT_PULSE_US);
    HAL_GPIO_WritePin(LAT_GPIO_Port, LAT_Pin, GPIO_PIN_SET);

    for (group = 0U; group < THERMAL_PRINTER_GROUP_COUNT; group++)
    {
      if (ThermalPrinter_GroupHasDots(group) != 0U)
      {
        stop_status = ThermalPrinter_StopStatus();
        if (stop_status != THERMAL_PRINTER_STATUS_OK)
        {
          return stop_status;
        }
        stop_status = ThermalPrinter_CheckTemperatureBeforeHeating();
        if (stop_status != THERMAL_PRINTER_STATUS_OK)
        {
          return stop_status;
        }
        ThermalPrinter_SetStrobe(group, 1U);
        ThermalPrinter_DelayUs(heat_pulse_us);
        ThermalPrinter_SetStrobe(group, 0U);
      }
    }
  }
  return THERMAL_PRINTER_STATUS_OK;
}

/*
- ThermalPrinter_BeginPoweredJob：以安全顺序打开打印机构功率
- 1. 清除上一次低层任务的纸尾排出请求，并确认当前已经稳定装纸
- 2. 关闭全部STB和电机输入并保持LAT高
- 3. 记录任务开始时间，拉高PB14并等待功率稳定10毫秒
- 4. 标记当前已经进入活动功率任务，后续缺纸将被识别为打印中纸尾
- 入参：
- 无
- 返回值：
- THERMAL_PRINTER_STATUS_OK：打印功率已经打开
- THERMAL_PRINTER_STATUS_NOT_INITIALIZED：TIM2驱动尚未初始化
- THERMAL_PRINTER_STATUS_OUT_OF_PAPER：开始任务前没有稳定检测到纸张
*/
static ThermalPrinter_Status ThermalPrinter_BeginPoweredJob(void)
{
  ThermalPrinter_Status paper_status; // 打开功率前的纸张检查结果

  if (g_initialized == 0U)
  {
    return THERMAL_PRINTER_STATUS_NOT_INITIALIZED;
  }

  g_powered_job_active = 0U;
  g_paper_tail_eject_pending = 0U;
  if (g_paper_empty_latched != 0U)
  {
    if (ThermalPrinter_ConfirmPaperPinState(GPIO_PIN_SET) == 0U)
    {
      return THERMAL_PRINTER_STATUS_OUT_OF_PAPER;
    }
    g_paper_empty_latched = 0U;
  }
  paper_status = ThermalPrinter_CheckPaper();
  if (paper_status != THERMAL_PRINTER_STATUS_OK)
  {
    return paper_status;
  }

  ThermalPrinter_AllStrobesOff();
  ThermalPrinter_MotorOff();
  HAL_GPIO_WritePin(LAT_GPIO_Port, LAT_Pin, GPIO_PIN_SET);
  g_job_start_tick = HAL_GetTick();
  HAL_GPIO_WritePin(PWR_CTRL_GPIO_Port, PWR_CTRL_Pin, GPIO_PIN_SET);
  HAL_Delay(THERMAL_PRINTER_POWER_SETTLE_MS);
  g_powered_job_active = 1U;
  return THERMAL_PRINTER_STATUS_OK;
}

/*
- ThermalPrinter_FinishPoweredJob：统一结束正常、缺纸或异常的机芯功率任务
- 1. 若活动任务中确认纸尾越过PHE，先保持STB关闭并执行固定距离纯电机排纸
- 2. 无论正常或异常都关闭STB、电机和打印功率
- 3. 缺纸任务在排纸和停机完成后再响三次短声；USB Reset中止时不阻塞蜂鸣
- 4. 排纸发生超时或异步中止时返回对应的更高优先级错误
- 入参：
- status：打印、加热或普通走纸阶段产生的原始任务状态
- 返回值：
- THERMAL_PRINTER_STATUS_OUT_OF_PAPER：缺纸已处理，纸尾排出成功并完成三声告警
- THERMAL_PRINTER_STATUS_TIMEOUT：原任务或纸尾排出阶段超时
- THERMAL_PRINTER_STATUS_ABORTED：USB Reset等路径中止任务或纸尾排出
- 其他：透传原任务错误状态
*/
static ThermalPrinter_Status ThermalPrinter_FinishPoweredJob(ThermalPrinter_Status status)
{
  uint8_t paper_out;                  // 1=原始错误为缺纸，需要在安全停机后提示三声
  ThermalPrinter_Status eject_status; // 固定距离纸尾排出的执行结果

  paper_out = (status == THERMAL_PRINTER_STATUS_OUT_OF_PAPER) ? 1U : 0U;
  if ((paper_out != 0U) && (g_paper_tail_eject_pending != 0U) && (g_powered_job_active != 0U))
  {
    g_paper_tail_eject_pending = 0U;
    eject_status = ThermalPrinter_EjectPaperTail();
    if (eject_status != THERMAL_PRINTER_STATUS_OK)
    {
      status = eject_status;
    }
  }

  ThermalPrinter_EmergencyStop();
  if ((paper_out != 0U) && (status != THERMAL_PRINTER_STATUS_ABORTED))
  {
    ThermalPrinter_BuzzerAlarm(THERMAL_PRINTER_PAPER_BEEP_COUNT, THERMAL_PRINTER_PAPER_BEEP_MS, THERMAL_PRINTER_PAPER_GAP_MS);
  }
  return status;
}

/*
- ThermalPrinter_Init：以可重复调用方式初始化共享机芯驱动、1MHz TIM2和温度ADC
- 1. 已经初始化时直接返回成功，避免USB与本地入口重复启动同一个TIM2
- 2. 首次调用时先关闭全部STB、电机和打印功率，并保持LAT为空闲高电平
- 3. 清除电机相位、异步停止和纸尾排出状态，并记录上电时PHE缺纸状态
- 4. 启动TIM2基本计数器用于微秒延时
- 5. 初始化并校准PA3/ADC1，成功后记录初始化完成
- 入参：
- 无
- 返回值：
- THERMAL_PRINTER_STATUS_OK：首次初始化成功，或机芯驱动此前已经初始化
- THERMAL_PRINTER_STATUS_NOT_INITIALIZED：首次启动TIM2失败
- THERMAL_PRINTER_STATUS_ADC_ERROR：ADC1校准复位或校准超时
*/
ThermalPrinter_Status ThermalPrinter_Init(void)
{
  ThermalPrinter_Status adc_status; // PA3/ADC1初始化与校准结果

  if (g_initialized != 0U)
  {
    return THERMAL_PRINTER_STATUS_OK;
  }

  g_initialized = 0U;
  g_motor_phase = 0U;
  g_abort_requested = 0U;
  g_powered_job_active = 0U;
  g_paper_tail_eject_pending = 0U;
  ThermalPrinter_EmergencyStop();
  g_paper_empty_latched = (HAL_GPIO_ReadPin(PHE_GPIO_Port, PHE_Pin) == GPIO_PIN_RESET) ? 1U : 0U;
  if (HAL_TIM_Base_Start(&htim2) != HAL_OK)
  {
    return THERMAL_PRINTER_STATUS_NOT_INITIALIZED;
  }
  adc_status = ThermalPrinter_InitTemperatureAdc();
  if (adc_status != THERMAL_PRINTER_STATUS_OK)
  {
    ThermalPrinter_EmergencyStop();
    return adc_status;
  }
  g_initialized = 1U;
  return THERMAL_PRINTER_STATUS_OK;
}

/*
- ThermalPrinter_RequestAbort：从USB Reset等异步路径请求当前机芯任务尽快停止
- 1. 只设置单字节停止标志，不在中断中执行SPI、延时或长时间GPIO操作
- 2. 打印循环会在下一电机相位或下一STB脉冲前识别该标志
- 入参：
- 无
- 返回值：
- 无
*/
void ThermalPrinter_RequestAbort(void)
{
  g_abort_requested = 1U;
}

/*
- ThermalPrinter_ClearAbort：在主循环完成USB Reset清理后允许后续机芯任务重新启动
- 1. 清除异步停止标志
- 2. 不直接打开功率、不驱动电机也不改变STB安全电平
- 入参：
- 无
- 返回值：
- 无
*/
void ThermalPrinter_ClearAbort(void)
{
  g_abort_requested = 0U;
}

/*
- ThermalPrinter_EmergencyStop：无条件关闭机芯所有可能产生动作或加热的输出
- 1. 关闭全部六路STB
- 2. 关闭电机四路输入并把LAT恢复高电平
- 3. 拉低PB14切断打印头和电机功率
- 4. 清除活动功率任务和待排纸标志，但保留已经锁定的缺纸状态
- 入参：
- 无
- 返回值：
- 无
*/
void ThermalPrinter_EmergencyStop(void)
{
  ThermalPrinter_AllStrobesOff();
  ThermalPrinter_MotorOff();
  HAL_GPIO_WritePin(LAT_GPIO_Port, LAT_Pin, GPIO_PIN_SET);
  HAL_GPIO_WritePin(PWR_CTRL_GPIO_Port, PWR_CTRL_Pin, GPIO_PIN_RESET);
  g_powered_job_active = 0U;
  g_paper_tail_eject_pending = 0U;
}

/*
- ThermalPrinter_FeedRows：在始终关闭STB的条件下执行短距离走纸
- 1. 检查行数并安全打开打印机构功率
- 2. 按每点行四个半步低速驱动电机
- 3. 打印中确认纸尾时关闭STB并执行固定距离纯电机排纸
- 4. 正常或异常结束时统一断电，缺纸排纸后再告警三声
- 入参：
- rows：需要前进的打印点行数
- 返回值：
- THERMAL_PRINTER_STATUS_OK：走纸完成
- THERMAL_PRINTER_STATUS_INVALID_ARGUMENT：rows为0
- THERMAL_PRINTER_STATUS_NOT_INITIALIZED：驱动尚未初始化
- THERMAL_PRINTER_STATUS_TIMEOUT：功率开启超过2秒
- THERMAL_PRINTER_STATUS_ABORTED：USB Reset等路径请求终止走纸
- THERMAL_PRINTER_STATUS_OUT_OF_PAPER：开始前无纸，或走纸中检测到纸尾且已完成受限排纸和告警
*/
ThermalPrinter_Status ThermalPrinter_FeedRows(uint16_t rows)
{
  uint16_t row;                // 当前已经执行的走纸点行数
  ThermalPrinter_Status status;// 当前任务状态

  if (rows == 0U)
  {
    return THERMAL_PRINTER_STATUS_INVALID_ARGUMENT;
  }
  status = ThermalPrinter_BeginPoweredJob();
  if (status != THERMAL_PRINTER_STATUS_OK)
  {
    return ThermalPrinter_FinishPoweredJob(status);
  }

  for (row = 0U; row < rows; row++)
  {
    status = ThermalPrinter_AdvanceMotorRow();
    if (status != THERMAL_PRINTER_STATUS_OK)
    {
      break;
    }
  }
  return ThermalPrinter_FinishPoweredJob(status);
}

/*
- ThermalPrinter_ReverseFeedRows：保持全部STB关闭，按正常出纸的相反方向退纸。
- 1. 校验点行数并经有纸检查安全上电。
- 2. 每点行前后检查PHE，每个反向相位前保留异步停止和2秒功率超时检查。
- 3. 停止时取消纸尾前向排出请求，统一关闭STB、电机与打印功率。
- 入参：rows为需要退回的点行数，必须大于0。
- 返回值：OK表示退纸完成；INVALID_ARGUMENT表示0行；NOT_INITIALIZED表示未初始化；
- OUT_OF_PAPER表示缺纸并已停止，不执行前向纸尾排出；TIMEOUT/ABORTED表示超时或异步中止。
*/
ThermalPrinter_Status ThermalPrinter_ReverseFeedRows(uint16_t rows)
{
  uint16_t row; // 当前已完成的反向点行数
  ThermalPrinter_Status status; // 供电、纸张或电机的执行结果

  if (rows == 0U) { return THERMAL_PRINTER_STATUS_INVALID_ARGUMENT; }
  status = ThermalPrinter_BeginPoweredJob();
  for (row = 0U; (row < rows) && (status == THERMAL_PRINTER_STATUS_OK); row++)
  {
    status = ThermalPrinter_CheckPaper();
    if (status == THERMAL_PRINTER_STATUS_OK)
    {
      status = ThermalPrinter_AdvanceMotorRowUnchecked(THERMAL_PRINTER_MOTOR_PHASE_DELAY_US, 1U);
    }
    if (status == THERMAL_PRINTER_STATUS_OK) { status = ThermalPrinter_CheckPaper(); }
  }
  g_paper_tail_eject_pending = 0U; // 退纸缺纸必须就地停止，不能转入正常出纸的100行排纸路径
  return ThermalPrinter_FinishPoweredJob(status);
}

/*
- ThermalPrinter_PrintSparsePattern：打印覆盖六个64点分区的稀疏竖线
- 1. 构造每个分区包含连续8个黑点的48字节点行
- 2. 连续打印24个相同点行并逐行走纸
- 3. 图案完成后继续走纸32点行便于观察
- 4. 打印中确认纸尾时停止加热、受限排纸，随后统一断电并告警
- 入参：
- heat_pulse_us：每个非空STB组的加热脉宽，不得超过 THERMAL_PRINTER_MAX_HEAT_US
- 返回值：
- THERMAL_PRINTER_STATUS_OK：稀疏图案打印完成
- THERMAL_PRINTER_STATUS_INVALID_ARGUMENT：加热脉宽超出范围
- THERMAL_PRINTER_STATUS_SPI_ERROR：SPI2发送失败
- THERMAL_PRINTER_STATUS_TIMEOUT：功率开启超过2秒
- THERMAL_PRINTER_STATUS_ABORTED：USB Reset等路径请求终止任务
- THERMAL_PRINTER_STATUS_ADC_ERROR：PA3 ADC转换失败或热敏电阻开路
- THERMAL_PRINTER_STATUS_OVER_TEMPERATURE：查表温度超过65摄氏度
- THERMAL_PRINTER_STATUS_OUT_OF_PAPER：开始前无纸，或打印中检测到纸尾且已完成受限排纸和告警
*/
ThermalPrinter_Status ThermalPrinter_PrintSparsePattern(uint16_t heat_pulse_us)
{
  uint8_t sparse_row[FONT24_LINE_BYTES]; // 六个64点分区各含连续8个黑点的测试行
  uint8_t group;                         // 当前设置测试点的加热组
  uint8_t row;                           // 当前打印的测试图案行
  uint16_t feed_row;                     // 当前执行的末尾走纸点行数
  ThermalPrinter_Status status;          // 当前任务状态

  if ((heat_pulse_us == 0U) || (heat_pulse_us > THERMAL_PRINTER_MAX_HEAT_US))
  {
    return THERMAL_PRINTER_STATUS_INVALID_ARGUMENT;
  }

  memset(sparse_row, 0, sizeof(sparse_row));
  for (group = 0U; group < THERMAL_PRINTER_GROUP_COUNT; group++)
  {
    sparse_row[group * THERMAL_PRINTER_GROUP_BYTES] = 0xFFU;
  }

  status = ThermalPrinter_BeginPoweredJob();
  if (status != THERMAL_PRINTER_STATUS_OK)
  {
    return ThermalPrinter_FinishPoweredJob(status);
  }
  for (row = 0U; row < FONT24_HEIGHT; row++)
  {
    status = ThermalPrinter_OutputDotLine(sparse_row, heat_pulse_us);
    if (status == THERMAL_PRINTER_STATUS_OK)
    {
      status = ThermalPrinter_AdvanceMotorRow();
    }
    if (status != THERMAL_PRINTER_STATUS_OK)
    {
      break;
    }
  }

  if (status == THERMAL_PRINTER_STATUS_OK)
  {
    for (feed_row = 0U; feed_row < THERMAL_PRINTER_DEFAULT_FINAL_FEED_ROWS; feed_row++)
    {
      status = ThermalPrinter_AdvanceMotorRow();
      if (status != THERMAL_PRINTER_STATUS_OK)
      {
        break;
      }
    }
  }
  return ThermalPrinter_FinishPoweredJob(status);
}

/*
- ThermalPrinter_PrintBitmapRows：打印指定行数的384点宽连续位图并执行末尾走纸
- 1. 校验连续位图、点行数和加热脉宽并安全打开打印功率
- 2. 按每行48字节定位点阵，逐点行发送、锁存、分组加热和驱动电机
- 3. 位图完成后按调用方要求继续走纸
- 4. 打印中确认纸尾时停止加热、受限排纸，随后统一关热、停机并断电
- 入参：
- bitmap：连续存放的384点宽位图首地址，每个点行固定占48字节
- row_count：需要打印的有效点行数，必须大于0
- heat_pulse_us：每个非空STB组的加热脉宽，不得超过 THERMAL_PRINTER_MAX_HEAT_US
- trailing_feed_rows：位图完成后的额外走纸点行数，允许为0
- 返回值：
- THERMAL_PRINTER_STATUS_OK：全部有效点行和末尾走纸完成
- THERMAL_PRINTER_STATUS_INVALID_ARGUMENT：位图为空、点行数为0或脉宽非法
- THERMAL_PRINTER_STATUS_SPI_ERROR：SPI2发送失败
- THERMAL_PRINTER_STATUS_TIMEOUT：功率开启超过2秒
- THERMAL_PRINTER_STATUS_ABORTED：USB Reset等异步路径请求终止任务
- THERMAL_PRINTER_STATUS_ADC_ERROR：PA3 ADC转换失败或热敏电阻开路
- THERMAL_PRINTER_STATUS_OVER_TEMPERATURE：查表温度超过65摄氏度
- THERMAL_PRINTER_STATUS_OUT_OF_PAPER：开始前无纸，或打印中检测到纸尾且已完成受限排纸和告警
*/
ThermalPrinter_Status ThermalPrinter_PrintBitmapRows(const uint8_t *bitmap, uint16_t row_count, uint16_t heat_pulse_us, uint16_t trailing_feed_rows)
{
  uint16_t row;                  // 当前打印的位图点行下标
  uint16_t feed_row;             // 当前执行的末尾走纸点行数
  ThermalPrinter_Status status;  // 当前任务状态

  if ((bitmap == NULL) || (row_count == 0U) || (heat_pulse_us == 0U) || (heat_pulse_us > THERMAL_PRINTER_MAX_HEAT_US))
  {
    return THERMAL_PRINTER_STATUS_INVALID_ARGUMENT;
  }

  status = ThermalPrinter_BeginPoweredJob();
  if (status != THERMAL_PRINTER_STATUS_OK)
  {
    return ThermalPrinter_FinishPoweredJob(status);
  }

  for (row = 0U; row < row_count; row++)
  {
    status = ThermalPrinter_OutputDotLine(&bitmap[(uint32_t)row * FONT24_LINE_BYTES], heat_pulse_us);
    if (status == THERMAL_PRINTER_STATUS_OK)
    {
      status = ThermalPrinter_AdvanceMotorRow();
    }
    if (status != THERMAL_PRINTER_STATUS_OK)
    {
      break;
    }
  }

  if (status == THERMAL_PRINTER_STATUS_OK)
  {
    for (feed_row = 0U; feed_row < trailing_feed_rows; feed_row++)
    {
      status = ThermalPrinter_AdvanceMotorRow();
      if (status != THERMAL_PRINTER_STATUS_OK)
      {
        break;
      }
    }
  }

  return ThermalPrinter_FinishPoweredJob(status);
}

/*
- ThermalPrinter_PrintBitmap24：打印一行24点高、384点宽的文本位图并执行指定末尾走纸
- 1. 校验二维位图首地址
- 2. 把24行固定高度和连续点阵首地址交给ThermalPrinter_PrintBitmapRows处理
- 入参：
- bitmap：24行、每行48字节的待打印点阵
- heat_pulse_us：每个非空STB组的加热脉宽，不得超过 THERMAL_PRINTER_MAX_HEAT_US
- trailing_feed_rows：文字完成后的额外走纸点行数，允许为0
- 返回值：
- THERMAL_PRINTER_STATUS_OK：24个点行和末尾走纸完成
- THERMAL_PRINTER_STATUS_INVALID_ARGUMENT：位图为空或脉宽非法
- 其他：透传ThermalPrinter_PrintBitmapRows返回的机芯错误状态
*/
ThermalPrinter_Status ThermalPrinter_PrintBitmap24(const uint8_t bitmap[FONT24_HEIGHT][FONT24_LINE_BYTES], uint16_t heat_pulse_us, uint16_t trailing_feed_rows)
{
  if (bitmap == NULL)
  {
    return THERMAL_PRINTER_STATUS_INVALID_ARGUMENT;
  }
  return ThermalPrinter_PrintBitmapRows(&bitmap[0][0], FONT24_HEIGHT, heat_pulse_us, trailing_feed_rows);
}
