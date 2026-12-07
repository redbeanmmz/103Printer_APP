#ifndef __THERMAL_PRINTER_H
#define __THERMAL_PRINTER_H

#include <stdint.h>

#include "font24.h"

#define THERMAL_PRINTER_INITIAL_HEAT_US        3200U // 约7.2V、室温条件下使用的固定加热脉宽
#define THERMAL_PRINTER_MAX_HEAT_US            3200U // 未接入温度补偿前禁止超过规格书低温建议范围
#define THERMAL_PRINTER_MOTOR_PHASE_DELAY_US 1500U // 低速电机相位保持时间
#define THERMAL_PRINTER_PHASES_PER_ROW           4U // 每个打印点行前进的半步相位数
#define THERMAL_PRINTER_MOTOR_REVERSED            1 // 实机已确认：1为正向出纸，0为反向走纸
#define THERMAL_PRINTER_REVERSE_DOTS               0 // 0按参考位序发送，1整行左右反转
#define THERMAL_PRINTER_DEFAULT_FINAL_FEED_ROWS  24U // 打印任务结束后露出最后一行的默认走纸量
#define THERMAL_PRINTER_PAPER_TAIL_EJECT_ROWS    100U // 纸尾离开PHE后纯电机排出的点行数，初始值需按实机传感器至滚轴出口距离标定
#define THERMAL_PRINTER_MAX_TEMPERATURE_C          65 // 超过此温度禁止STB加热，对应规格书基板温度上限

// 机芯驱动返回状态
typedef enum
{
  THERMAL_PRINTER_STATUS_OK = 0,          // 机芯动作成功
  THERMAL_PRINTER_STATUS_NOT_INITIALIZED, // TIM2或机芯安全初始化未完成
  THERMAL_PRINTER_STATUS_INVALID_ARGUMENT,// 调用参数无效
  THERMAL_PRINTER_STATUS_SPI_ERROR,       // SPI2发送打印点行失败
  THERMAL_PRINTER_STATUS_TIMEOUT,         // 打印功率开启时间超限
  THERMAL_PRINTER_STATUS_ABORTED,         // USB Reset等异步路径请求终止
  THERMAL_PRINTER_STATUS_ADC_ERROR,       // PA3 ADC转换或热敏电阻回路异常
  THERMAL_PRINTER_STATUS_OVER_TEMPERATURE,// 打印头查表温度超过设定上限
  THERMAL_PRINTER_STATUS_OUT_OF_PAPER     // PB0/PHE低电平，当前缺纸
} ThermalPrinter_Status;

ThermalPrinter_Status ThermalPrinter_Init(void);
void ThermalPrinter_RequestAbort(void);
void ThermalPrinter_ClearAbort(void);
void ThermalPrinter_EmergencyStop(void);
ThermalPrinter_Status ThermalPrinter_FeedRows(uint16_t rows);
ThermalPrinter_Status ThermalPrinter_ReverseFeedRows(uint16_t rows);
ThermalPrinter_Status ThermalPrinter_PrintSparsePattern(uint16_t heat_pulse_us);
ThermalPrinter_Status ThermalPrinter_PrintBitmapRows(const uint8_t *bitmap, uint16_t row_count, uint16_t heat_pulse_us, uint16_t trailing_feed_rows);
ThermalPrinter_Status ThermalPrinter_PrintBitmap24(const uint8_t bitmap[FONT24_HEIGHT][FONT24_LINE_BYTES], uint16_t heat_pulse_us, uint16_t trailing_feed_rows);

#endif /* __THERMAL_PRINTER_H */
