#ifndef __FONT24_H
#define __FONT24_H

#include <stdint.h>

#define FONT24_HEIGHT           24U  // 统一字高为24点
#define FONT24_ASCII_WIDTH      12U  // ASCII字符宽度为12点
#define FONT24_GBK_WIDTH        24U  // GBK中文字符宽度为24点
#define FONT24_LINE_DOTS       384U  // JX-2R-01每行点数
#define FONT24_LINE_BYTES       48U  // 384点对应48字节

// 24点阵字库解析和排版返回状态
typedef enum
{
  FONT24_STATUS_OK = 0,
  FONT24_STATUS_INVALID_ARGUMENT,
  FONT24_STATUS_UNSUPPORTED_CHARACTER,
  FONT24_STATUS_INCOMPLETE_GBK,
  FONT24_STATUS_LINE_OVERFLOW,
  FONT24_STATUS_FLASH_ERROR,
  FONT24_STATUS_SAMPLE_INVALID
} Font24_Status;

typedef struct
{
  uint32_t ascii_a_address;  // ASCII字符A在W25Q128中的绝对地址
  uint32_t ni_address;       // GBK字符“你”在W25Q128中的绝对地址
  uint32_t hao_address;      // GBK字符“好”在W25Q128中的绝对地址
  uint16_t ascii_a_length;   // ASCII字符A的字模长度，固定48字节
  uint16_t ni_length;        // GBK字符“你”的字模长度，固定72字节
  uint16_t hao_length;       // GBK字符“好”的字模长度，固定72字节
  uint32_t ascii_a_checksum; // ASCII字符A字模的FNV-1a摘要
  uint32_t ni_checksum;      // GBK字符“你”字模的FNV-1a摘要
  uint32_t hao_checksum;     // GBK字符“好”字模的FNV-1a摘要
  uint32_t combined_checksum;// 三个样本连续计算得到的FNV-1a摘要
} Font24_SampleReport; // 字库只读阶段通过USART1输出的三个样本报告

Font24_Status Font24_ValidateSamples(Font24_SampleReport *report);
Font24_Status Font24_RenderText(const uint8_t *text, uint16_t length, uint8_t bitmap[FONT24_HEIGHT][FONT24_LINE_BYTES], uint16_t *used_width);

#endif /* __FONT24_H */
