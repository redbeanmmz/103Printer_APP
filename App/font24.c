#include "font24.h"

#include <string.h>

#include "w25q128.h"

#define FONT24_ASCII_BASE_ADDRESS 0x00000600UL // 参考字库12x24 ASCII起始地址
#define FONT24_GBK_BASE_ADDRESS   0x000C2640UL // 参考字库24x24 GBK起始地址
#define FONT24_ASCII_GLYPH_BYTES  48U         // ASCII每行2字节，共24行
#define FONT24_GBK_GLYPH_BYTES    72U         // 中文每行3字节，共24行
#define FONT24_GBK_ROW_SLOTS      191UL       // 每个GBK高字节对应的低字节槽位数

static uint8_t g_font24_glyph_buffer[FONT24_GBK_GLYPH_BYTES]; // 当前从W25Q128读出的单字符字模

/*
- Font24_IsBufferBlank：判断一个字模缓冲区是否完全为00或完全为FF
- 1. 扫描全部字节并分别记录是否出现非00和非FF数据
- 2. 两类变化都出现时立即判定为有效非空数据
- 入参：
- data：待检查字模缓冲区
- length：缓冲区字节数
- 返回值：
- 1：缓冲区完全为00或完全为FF
- 0：缓冲区包含有效变化数据
*/
static uint8_t Font24_IsBufferBlank(const uint8_t *data, uint16_t length)
{
  uint16_t index;         // 当前检查的字节下标
  uint8_t has_non_zero;   // 1表示已经发现非00字节
  uint8_t has_non_ff;     // 1表示已经发现非FF字节

  has_non_zero = 0U;
  has_non_ff = 0U;
  for (index = 0U; index < length; index++)
  {
    if (data[index] != 0x00U)
    {
      has_non_zero = 1U;
    }
    if (data[index] != 0xFFU)
    {
      has_non_ff = 1U;
    }
    if ((has_non_zero != 0U) && (has_non_ff != 0U))
    {
      return 0U;
    }
  }
  return 1U;
}

/*
- Font24_UpdateChecksum：把一段字模数据累加到FNV-1a摘要
- 1. 逐字节异或当前摘要
- 2. 使用FNV质数更新摘要
- 入参：
- checksum：当前摘要值
- data：参与摘要计算的数据
- length：数据字节数
- 返回值：
- 更新后的32位摘要
*/
static uint32_t Font24_UpdateChecksum(uint32_t checksum, const uint8_t *data, uint16_t length)
{
  uint16_t index; // 当前参与摘要计算的字节下标

  for (index = 0U; index < length; index++)
  {
    checksum ^= data[index];
    checksum *= 16777619UL;
  }
  return checksum;
}

/*
- Font24_ReadAsciiGlyph：从参考字库区域读取一个12x24 ASCII字模
- 1. 校验字符是否位于0x20至0x7E
- 2. 根据字符序号和48字节步长计算Flash地址
- 3. 通过W25Q128只读驱动读取字模
- 入参：
- ascii：需要读取的ASCII字符
- glyph：至少48字节的字模目标缓冲区
- 返回值：
- FONT24_STATUS_OK：读取成功
- FONT24_STATUS_UNSUPPORTED_CHARACTER：字符不在支持范围
- FONT24_STATUS_FLASH_ERROR：W25Q128读取失败
*/
static Font24_Status Font24_ReadAsciiGlyph(uint8_t ascii, uint8_t *glyph)
{
  uint32_t address;         // ASCII字模在W25Q128中的绝对地址
  W25Q128_Status flash_status; // W25Q128驱动返回状态

  if ((ascii < 0x20U) || (ascii > 0x7EU))
  {
    return FONT24_STATUS_UNSUPPORTED_CHARACTER;
  }

  address = FONT24_ASCII_BASE_ADDRESS + ((uint32_t)(ascii - 0x20U) * FONT24_ASCII_GLYPH_BYTES);
  flash_status = W25Q128_Read(address, glyph, FONT24_ASCII_GLYPH_BYTES);
  return (flash_status == W25Q128_STATUS_OK) ? FONT24_STATUS_OK : FONT24_STATUS_FLASH_ERROR;
}

/*
- Font24_ReadGbkGlyph：从参考字库区域读取一个24x24 GBK字模
- 1. 校验GBK高低字节及0x7F空洞
- 2. 按191槽布局计算字符序号和72字节字模地址
- 3. 通过W25Q128只读驱动读取字模
- 入参：
- gbk_high：GBK双字节编码的高字节
- gbk_low：GBK双字节编码的低字节
- glyph：至少72字节的字模目标缓冲区
- 返回值：
- FONT24_STATUS_OK：读取成功
- FONT24_STATUS_UNSUPPORTED_CHARACTER：GBK字节范围非法
- FONT24_STATUS_FLASH_ERROR：W25Q128读取失败
*/
static Font24_Status Font24_ReadGbkGlyph(uint8_t gbk_high, uint8_t gbk_low, uint8_t *glyph)
{
  uint32_t slot;            // GBK字符在191槽字库中的序号
  uint32_t address;         // 中文字模在W25Q128中的绝对地址
  W25Q128_Status flash_status; // W25Q128驱动返回状态

  if ((gbk_high < 0x81U) || (gbk_high > 0xFEU) || (gbk_low < 0x40U) || (gbk_low > 0xFEU) || (gbk_low == 0x7FU))
  {
    return FONT24_STATUS_UNSUPPORTED_CHARACTER;
  }

  slot = ((uint32_t)(gbk_high - 0x81U) * FONT24_GBK_ROW_SLOTS) + (uint32_t)(gbk_low - 0x40U);
  address = FONT24_GBK_BASE_ADDRESS + (slot * FONT24_GBK_GLYPH_BYTES);
  flash_status = W25Q128_Read(address, glyph, FONT24_GBK_GLYPH_BYTES);
  return (flash_status == W25Q128_STATUS_OK) ? FONT24_STATUS_OK : FONT24_STATUS_FLASH_ERROR;
}

/*
- Font24_BlitGlyph：把单字符字模按位拼入384点行缓存
- 1. 按24行遍历字模
- 2. 按字符有效宽度读取MSB first像素
- 3. 将黑点写入目标行缓存对应位置
- 入参：
- glyph：源字符字模
- glyph_width：源字模有效宽度，支持12或24点
- row_bytes：源字模每行占用字节数
- x_offset：字符在目标点行中的水平起点
- bitmap：24行、每行48字节的目标点阵
- 返回值：
- 无
*/
static void Font24_BlitGlyph(const uint8_t *glyph, uint8_t glyph_width, uint8_t row_bytes, uint16_t x_offset, uint8_t bitmap[FONT24_HEIGHT][FONT24_LINE_BYTES])
{
  uint8_t row;          // 当前处理的字模行
  uint8_t column;       // 当前处理的字模列
  uint16_t target_dot;  // 当前像素在384点目标行中的位置
  uint16_t source_index;// 当前像素所在的源字模字节下标

  for (row = 0U; row < FONT24_HEIGHT; row++)
  {
    for (column = 0U; column < glyph_width; column++)
    {
      source_index = ((uint16_t)row * row_bytes) + (column >> 3);
      if ((glyph[source_index] & (uint8_t)(0x80U >> (column & 0x07U))) != 0U)
      {
        target_dot = x_offset + column;
        bitmap[row][target_dot >> 3] |= (uint8_t)(0x80U >> (target_dot & 0x07U));
      }
    }
  }
}

/*
- Font24_ValidateSamples：验证参考字库中的A、你、好三个样本并生成报告
- 1. 依次读取ASCII A以及GBK编码的你和好
- 2. 拒绝全00或全FF字模
- 3. 返回各样本的地址、长度、摘要和组合摘要
- 入参：
- report：用于返回三个样本诊断信息的结构体地址
- 返回值：
- FONT24_STATUS_OK：三个样本均有效
- FONT24_STATUS_INVALID_ARGUMENT：report为空
- FONT24_STATUS_FLASH_ERROR：读取W25Q128失败
- FONT24_STATUS_SAMPLE_INVALID：至少一个样本全00或全FF
*/
Font24_Status Font24_ValidateSamples(Font24_SampleReport *report)
{
  Font24_Status status; // 当前样本读取和校验状态
  uint32_t value;       // 三个样本累计生成的FNV-1a摘要

  if (report == NULL)
  {
    return FONT24_STATUS_INVALID_ARGUMENT;
  }

  memset(report, 0, sizeof(*report));
  report->ascii_a_address = FONT24_ASCII_BASE_ADDRESS + ((uint32_t)('A' - 0x20) * FONT24_ASCII_GLYPH_BYTES);
  report->ni_address = FONT24_GBK_BASE_ADDRESS + ((((uint32_t)(0xC4U - 0x81U) * FONT24_GBK_ROW_SLOTS) + (0xE3U - 0x40U)) * FONT24_GBK_GLYPH_BYTES);
  report->hao_address = FONT24_GBK_BASE_ADDRESS + ((((uint32_t)(0xBAU - 0x81U) * FONT24_GBK_ROW_SLOTS) + (0xC3U - 0x40U)) * FONT24_GBK_GLYPH_BYTES);
  report->ascii_a_length = FONT24_ASCII_GLYPH_BYTES;
  report->ni_length = FONT24_GBK_GLYPH_BYTES;
  report->hao_length = FONT24_GBK_GLYPH_BYTES;

  value = 2166136261UL;
  status = Font24_ReadAsciiGlyph((uint8_t)'A', g_font24_glyph_buffer);
  if ((status != FONT24_STATUS_OK) || (Font24_IsBufferBlank(g_font24_glyph_buffer, FONT24_ASCII_GLYPH_BYTES) != 0U))
  {
    return (status == FONT24_STATUS_OK) ? FONT24_STATUS_SAMPLE_INVALID : status;
  }
  report->ascii_a_checksum = Font24_UpdateChecksum(2166136261UL, g_font24_glyph_buffer, FONT24_ASCII_GLYPH_BYTES);
  value = Font24_UpdateChecksum(value, g_font24_glyph_buffer, FONT24_ASCII_GLYPH_BYTES);

  status = Font24_ReadGbkGlyph(0xC4U, 0xE3U, g_font24_glyph_buffer);
  if ((status != FONT24_STATUS_OK) || (Font24_IsBufferBlank(g_font24_glyph_buffer, FONT24_GBK_GLYPH_BYTES) != 0U))
  {
    return (status == FONT24_STATUS_OK) ? FONT24_STATUS_SAMPLE_INVALID : status;
  }
  report->ni_checksum = Font24_UpdateChecksum(2166136261UL, g_font24_glyph_buffer, FONT24_GBK_GLYPH_BYTES);
  value = Font24_UpdateChecksum(value, g_font24_glyph_buffer, FONT24_GBK_GLYPH_BYTES);

  status = Font24_ReadGbkGlyph(0xBAU, 0xC3U, g_font24_glyph_buffer);
  if ((status != FONT24_STATUS_OK) || (Font24_IsBufferBlank(g_font24_glyph_buffer, FONT24_GBK_GLYPH_BYTES) != 0U))
  {
    return (status == FONT24_STATUS_OK) ? FONT24_STATUS_SAMPLE_INVALID : status;
  }
  report->hao_checksum = Font24_UpdateChecksum(2166136261UL, g_font24_glyph_buffer, FONT24_GBK_GLYPH_BYTES);
  value = Font24_UpdateChecksum(value, g_font24_glyph_buffer, FONT24_GBK_GLYPH_BYTES);

  report->combined_checksum = value;
  return FONT24_STATUS_OK;
}

/*
- Font24_RenderText：把ASCII与双字节GBK混合文本排成一行24点高点阵
- 1. 清空24行、每行48字节的目标缓存
- 2. 严格识别ASCII或合法GBK双字节字符
- 3. 从W25Q128读取字模并按12点或24点宽度拼接
- 4. 检查384点行宽并返回实际使用宽度
- 入参：
- text：ASCII与GBK混合字节串
- length：字节串长度，不包含字符串终止符
- bitmap：24行、每行48字节的目标点阵缓存
- used_width：用于返回实际占用点数的变量地址
- 返回值：
- FONT24_STATUS_OK：排版成功
- FONT24_STATUS_INVALID_ARGUMENT：参数为空或长度为0
- FONT24_STATUS_UNSUPPORTED_CHARACTER：遇到不支持的字节
- FONT24_STATUS_INCOMPLETE_GBK：末尾只有GBK高字节
- FONT24_STATUS_LINE_OVERFLOW：字符总宽度超过384点
- FONT24_STATUS_FLASH_ERROR：读取W25Q128失败
*/
Font24_Status Font24_RenderText(const uint8_t *text, uint16_t length, uint8_t bitmap[FONT24_HEIGHT][FONT24_LINE_BYTES], uint16_t *used_width)
{
  uint16_t offset;       // 当前解析到的文本字节偏移
  uint16_t x_offset;     // 下一个字符在点行中的水平起点
  uint8_t glyph_width;   // 当前字符有效宽度，ASCII为12，中文为24
  uint8_t glyph_row_bytes;// 当前字模每行字节数，ASCII为2，中文为3
  Font24_Status status;  // 当前字符读取状态

  if ((text == NULL) || (bitmap == NULL) || (used_width == NULL) || (length == 0U))
  {
    return FONT24_STATUS_INVALID_ARGUMENT;
  }

  memset(bitmap, 0, FONT24_HEIGHT * FONT24_LINE_BYTES);
  offset = 0U;
  x_offset = 0U;

  while (offset < length)
  {
    if ((text[offset] >= 0x20U) && (text[offset] <= 0x7EU))
    {
      glyph_width = FONT24_ASCII_WIDTH;
      glyph_row_bytes = 2U;
      status = Font24_ReadAsciiGlyph(text[offset], g_font24_glyph_buffer);
      offset++;
    }
    else if ((text[offset] >= 0x81U) && (text[offset] <= 0xFEU))
    {
      if ((uint16_t)(offset + 1U) >= length)
      {
        return FONT24_STATUS_INCOMPLETE_GBK;
      }
      glyph_width = FONT24_GBK_WIDTH;
      glyph_row_bytes = 3U;
      status = Font24_ReadGbkGlyph(text[offset], text[offset + 1U], g_font24_glyph_buffer);
      offset += 2U;
    }
    else
    {
      return FONT24_STATUS_UNSUPPORTED_CHARACTER;
    }

    if (status != FONT24_STATUS_OK)
    {
      return status;
    }
    if ((uint16_t)(x_offset + glyph_width) > FONT24_LINE_DOTS)
    {
      return FONT24_STATUS_LINE_OVERFLOW;
    }

    Font24_BlitGlyph(g_font24_glyph_buffer, glyph_width, glyph_row_bytes, x_offset, bitmap);
    x_offset += glyph_width;
  }

  *used_width = x_offset;
  return FONT24_STATUS_OK;
}
