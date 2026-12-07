#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../App/uart_raster_printer.c"

static MockUartRegisters registers; // 模拟USART硬件
UART_HandleTypeDef huart1 = { &registers }; // 生产接收函数使用的句柄
static uint32_t tick; // 模拟系统毫秒时钟
static uint8_t usb_busy, usb_pending, font_error; // 1时注入对应故障
static ThermalPrinter_Status thermal_error; // 下一次机芯调用返回状态
static unsigned print_calls, feed_rows, render_calls, reply_calls, output_rows; // 调用统计
static uint8_t paper[8192][48], reply[16], rendered_text[1024]; // 机芯点阵、应答与字库输入
static unsigned rendered_length; // 字库累计收到的字节数

/* HAL_GetTick：返回模拟时间；步骤：读取tick。入参：无。返回值：毫秒。 */
uint32_t HAL_GetTick(void) { return tick; }
/* UsbTextPrinter_IsBusy：读取USB占用注入值。入参：无。返回值：0空闲、1忙。 */
uint8_t UsbTextPrinter_IsBusy(void) { return usb_busy; }
/* PrinterUartBridge_HasPendingPackets：读取USB排队注入值。入参：无。返回值：0无包、1有包。 */
uint8_t PrinterUartBridge_HasPendingPackets(void) { return usb_pending; }
/* W25Q128_ReadJedecId：模拟有效字库Flash。步骤：设置JEDEC。入参：id输出地址。返回值：成功。 */
W25Q128_Status W25Q128_ReadJedecId(uint32_t *id) { *id = 0xEF4018U; return W25Q128_STATUS_OK; }
/*
- Font24_RenderText：模拟实际ASCII/GBK宽度和字模左上角，记录编码输入。
- 1. 校验完整GBK；2. 累计点宽；3. 构造24点高的测试字模。
- 入参：text/length为输入，bitmap为输出，width返回点宽。
- 返回值：FONT24_STATUS_OK成功，FLASH_ERROR为注入的字库错误。
*/
Font24_Status Font24_RenderText(const uint8_t *text, uint16_t length, uint8_t bitmap[24][48], uint16_t *width)
{
  uint16_t i, x = 0U; // 文本字节偏移和点宽
  assert(length > 0U && length <= 32U);
  memset(bitmap, 0, 24U * 48U);
  for (i = 0U; i < length; i++)
  {
    bitmap[0][x / 8U] |= (uint8_t)(0x80U >> (x & 7U));
    if (text[i] >= 0x81U)
    {
      assert(++i < length);
      assert(text[i] >= 0x40U && text[i] <= 0xFEU && text[i] != 0x7FU);
      x += 24U;
    }
    else { assert(text[i] >= 0x20U && text[i] <= 0x7EU); x += 12U; }
  }
  *width = x;
  render_calls++;
  assert(rendered_length + length <= sizeof(rendered_text));
  memcpy(rendered_text + rendered_length, text, length);
  rendered_length += length;
  return font_error ? FONT24_STATUS_FLASH_ERROR : FONT24_STATUS_OK;
}
/*
- ThermalPrinter_PrintBitmapRows：记录生产解析器实际提交的点阵。
- 1. 检查8行安全上限与3200us；2. 保存像素并累计调用。
- 入参：bitmap点阵，rows行数，heat脉宽，feed尾部走纸。
- 返回值：thermal_error注入的机芯返回值，0成功。
*/
ThermalPrinter_Status ThermalPrinter_PrintBitmapRows(const uint8_t *bitmap, uint16_t rows, uint16_t heat, uint16_t feed)
{
  assert(rows > 0U && rows <= 8U && heat == 3200U && feed == 0U);
  assert(output_rows + rows <= 8192U);
  memcpy(paper[output_rows], bitmap, rows * 48U);
  output_rows += rows; print_calls++;
  return thermal_error;
}
/* ThermalPrinter_FeedRows：累计分块走纸。步骤：校验并累计。入参：rows点行数。返回值：注入机芯状态。 */
ThermalPrinter_Status ThermalPrinter_FeedRows(uint16_t rows)
{
  assert(rows > 0U && rows <= 8U); feed_rows += rows; return thermal_error;
}
/* ThermalPrinter_ReverseFeedRows：补齐新版机芯接口的主机替身。步骤：累计点行。入参：rows退纸量。返回值：注入状态，0成功。 */
ThermalPrinter_Status ThermalPrinter_ReverseFeedRows(uint16_t rows)
{
  assert(rows > 0U && rows <= 8U); feed_rows += rows; return thermal_error;
}
/* HAL_UART_Transmit：检查应答帧并保存。步骤：校验CRC、复制并计数。入参：h句柄、p应答、length长度、timeout超时。返回值：HAL_OK。 */
HAL_StatusTypeDef HAL_UART_Transmit(UART_HandleTypeDef *h, const uint8_t *p, uint16_t length, uint32_t timeout)
{
  (void)h; (void)timeout;
  assert(length == 16U && p[0] == 0x1EU && p[1] == 0x62U);
  assert(UartApp_Crc(p + 2U, 12U) == UartApp_Read16(p + 14U));
  memcpy(reply, p, 16U); reply_calls++; return HAL_OK;
}
/* rx：通过真实IRQ入口接收字节。步骤：填SR/DR并调用IRQ。入参：p字节、n长度。返回值：无。 */
static void rx(const uint8_t *p, size_t n)
{
  while (n--) { registers.SR = UART_FLAG_RXNE; registers.DR = *p++; UartRasterPrinter_OnRxIrq(); }
}
/* drain：运行主循环直到队列排空。入参：无。返回值：无；迭代超过32次为测试失败。 */
static void drain(void)
{
  unsigned i; // 主循环次数
  for (i = 0U; i < 32U; i++) UartRasterPrinter_Process();
}
/* reset：恢复所有协议和模拟外设状态。步骤：清接收、会话、样式和统计。入参：无。返回值：无。 */
static void reset(void)
{
  tick = 0U; usb_busy = usb_pending = font_error = 0U; thermal_error = THERMAL_PRINTER_STATUS_OK;
  print_calls = feed_rows = render_calls = reply_calls = output_rows = rendered_length = 0U;
  g_raster_rx_head = g_raster_rx_tail = 0U; g_raster_rx_fault = g_uart_error_pending = 0U;
  g_raster_last_rx_tick = 0U;
  UartApp_ReceiveFault(); g_app_session = 0U;
  g_uart_align = g_uart_bold = 0U; g_uart_scale_x = g_uart_scale_y = 1U; g_uart_spacing = 6U;
  g_uart_app_status = g_uart_app_detail = 0U; g_raster_last_result = UART_RASTER_IDLE;
  memset(paper, 0, sizeof(paper));
}
/* frame：组装主机测试请求。步骤：写头、正文和CRC。入参：dst目标、seq序号、op操作、data/length正文。返回值：帧长度。 */
static unsigned frame(uint8_t *dst, uint16_t seq, uint8_t op, const uint8_t *data, uint16_t length)
{
  uint16_t crc; // 帧CRC
  memset(dst, 0, length + 14U); dst[0] = 0x1EU; dst[1] = 0x42U; dst[2] = 1U; dst[3] = op;
  dst[4] = 0x12U; dst[5] = 0x34U;
  dst[8] = (uint8_t)seq; dst[9] = (uint8_t)(seq >> 8U);
  dst[10] = (uint8_t)length; dst[11] = (uint8_t)(length >> 8U);
  if (length) memcpy(dst + 12U, data, length);
  crc = UartApp_Crc(dst + 2U, length + 10U); dst[12U + length] = (uint8_t)crc; dst[13U + length] = (uint8_t)(crc >> 8U);
  return length + 14U;
}
/* request：发送完整测试帧并等待主循环处理。入参：seq/op/data/length为请求字段。返回值：应答状态。 */
static uint8_t request(uint16_t seq, uint8_t op, const uint8_t *data, uint16_t length)
{
  uint8_t bytes[430]; // 最大请求帧
  unsigned n = frame(bytes, seq, op, data, length); // 实际帧长度
  rx(bytes, n); drain(); return reply[10];
}
/* begin：建立干净会话并独占机芯。入参：无。返回值：无；握手失败触发断言。 */
static void begin(void)
{
  static const uint8_t init[] = {0x1BU, 0x40U}; // ESC @
  assert(request(0U, 1U, NULL, 0U) == 0U);
  assert(request(1U, 2U, NULL, 0U) == 0U && UartRasterPrinter_OwnsJob());
  assert(request(2U, 3U, init, sizeof(init)) == 0U);
}
/*
- fixtures：将Java生产代码输出的真实整任务流送给MCU生产解析器。
- 1. 读请求头与正文；2. 拆成20字节BLE片段；3. 检查每帧应答及任务释放。
- 入参：path为Java生成的wire文件。
- 返回值：无；任何不匹配触发断言。
*/
static void fixtures(const char *path)
{
  FILE *f = fopen(path, "rb"); // Java生成的完整任务
  uint8_t bytes[430]; // 单帧
  unsigned frames = 0U; // 已验证请求数
  assert(f); reset();
  while (fread(bytes, 1U, 12U, f) == 12U)
  {
    unsigned n = UartApp_Read16(bytes + 10U) + 2U, offset; // 正文与尾CRC字节数
    assert(n <= 418U && fread(bytes + 12U, 1U, n, f) == n); n += 12U;
    for (offset = 0U; offset < n; offset += 20U)
    {
      unsigned chunk = n - offset > 20U ? 20U : n - offset; // BLE默认MTU分片
      rx(bytes + offset, chunk); drain(); tick += 30U;
    }
    assert(reply_calls == ++frames && reply[10] == 0U);
  }
  fclose(f); assert(frames > 4U && print_calls > 0U && !UartRasterPrinter_OwnsJob());
  printf("Java -> C fixture passed: %s, %u frames, %u output rows\n", path, frames, output_rows);
}
/*
- main：验证分包、幂等、文本样式、错误和Java互操作。
- 1. 运行正常与异常请求；2. 检查实际点阵、走纸和ACK；3. 可选读取Java夹具。
- 入参：argc/argv为wire夹具路径列表。
- 返回值：0成功，断言失败表示回归错误。
*/
int main(int argc, char **argv)
{
  uint8_t bytes[430], raster[406] = {0x1D,0x28,0x4C,0x8A,1,0x30,0x70,0x30,1,1,0x31,0x80,1,8,0}; // 112+50
  const uint8_t mixed[] = {'A',0xC4,0xE3,'B',0x0A}; // A你B
  const uint8_t styled[] = {0x1B,0x61,2,0x1B,0x45,1,0x1D,0x21,0x11,'A',0x0A}; // 右对齐、加粗、双宽高
  const uint8_t print[] = {0x1D,0x28,0x4C,2,0,0x30,0x32}; // 功能50
  unsigned n, split, before, i; // 帧长、拆分位置及计数
  assert(UartApp_Crc((const uint8_t *)"123456789", 9U) == 0x29B1U);
  for (split = 0U; split <= sizeof(mixed) + 14U; split++)
  {
    reset(); begin(); n = frame(bytes, 3U, 3U, mixed, sizeof(mixed));
    rx(bytes, split); drain(); tick += 60U; rx(bytes + split, n - split); drain();
    assert(reply[10] == 0U && render_calls == 1U && output_rows == 24U && feed_rows == 6U);
    assert(rendered_length == 4U && !memcmp(rendered_text, mixed, 4U));
    before = print_calls; rx(bytes, n); drain(); assert(print_calls == before && reply_calls == 5U);
  }
  reset(); begin(); assert(request(3U, 3U, styled, sizeof(styled)) == 0U);
  assert(output_rows == 48U && paper[0][45] == 0xE0U && paper[1][45] == 0xE0U); // 偏移360点，双宽+加粗为3个黑点
  assert(request(4U, 4U, NULL, 0U) == 0U && !UartRasterPrinter_OwnsJob());
  before = feed_rows; assert(request(4U, 4U, NULL, 0U) == 0U && feed_rows == before); // END幂等

  reset(); begin(); n = frame(bytes, 3U, 3U, mixed, sizeof(mixed)); bytes[n - 1U] ^= 1U;
  rx(bytes, n); drain(); assert(print_calls == 0U && reply_calls == 3U);
  assert(request(3U, 3U, mixed, sizeof(mixed)) == 0U && render_calls == 1U);
  assert(request(5U, 3U, mixed, sizeof(mixed)) == 7U && render_calls == 1U);
  assert(request(3U, 3U, styled, sizeof(styled)) == 7U && render_calls == 1U);
  assert(request(3U, 3U, mixed, sizeof(mixed)) == 0U && render_calls == 1U);

  reset(); usb_busy = 1U; assert(request(0U, 1U, NULL, 0U) == 0U); assert(request(1U, 2U, NULL, 0U) == 3U);
  reset(); begin(); usb_pending = 1U; assert(request(3U, 3U, mixed, sizeof(mixed)) == 0U); // 排队USB不能穿插
  reset(); begin(); font_error = 1U; assert(request(3U, 3U, mixed, sizeof(mixed)) == 4U && !UartRasterPrinter_OwnsJob());
  reset(); begin(); thermal_error = THERMAL_PRINTER_STATUS_OUT_OF_PAPER;
  assert(request(3U, 3U, mixed, sizeof(mixed)) == 5U && reply[11] == THERMAL_PRINTER_STATUS_OUT_OF_PAPER && print_calls == 1U);
  before = print_calls; assert(request(3U, 3U, mixed, sizeof(mixed)) == 5U && print_calls == before);
  reset(); begin(); tick += 30001U; drain(); assert(!UartRasterPrinter_OwnsJob()); assert(request(3U, 3U, mixed, sizeof(mixed)) == 2U);
  reset(); begin(); assert(request(3U, 5U, NULL, 0U) == 0U && !UartRasterPrinter_OwnsJob());

  memcpy(raster + 399U, print, sizeof(print)); memset(raster + 15U, 0xAA, 384U);
  reset(); begin(); assert(request(3U, 3U, raster, sizeof(raster)) == 0U && output_rows == 8U && paper[0][0] == 0xAAU);
  before = print_calls; assert(request(3U, 3U, raster, sizeof(raster)) == 0U && before == print_calls);
  reset(); rx(mixed, 4U); drain(); tick += 11U; drain(); assert(render_calls == 1U && output_rows == 24U); // 裸GBK回归
  reset(); rx((const uint8_t *)"A\r\n", 3U); drain(); assert(render_calls == 1U && feed_rows == 6U); // CRLF不得多走空行
  reset(); usb_busy = 1U; rx((const uint8_t *)"\n", 1U); drain(); assert(feed_rows == 0U); // 裸空行也服从USB互斥
  reset(); begin(); n = frame(bytes, 3U, 3U, mixed, sizeof(mixed)); rx(bytes, 10U); drain();
  tick += 3001U; drain(); assert(g_app_rx_length == 0U && render_calls == 0U);
  rx(bytes, n); drain(); assert(reply[10] == 0U && render_calls == 1U); // 半帧静默后整帧重试
  reset(); begin(); assert(request(3U, 3U, (const uint8_t *)"\x1b", 1U) == 6U && !UartRasterPrinter_OwnsJob());
  reset(); begin(); n = frame(bytes, 3U, 3U, mixed, sizeof(mixed)); bytes[10] = 0xA1U; bytes[11] = 1U;
  rx(bytes, n); drain(); assert(g_raster_rx_fault && render_calls == 0U); // 超长帧正文不能变成裸文本
  reset(); memset(bytes, 0, sizeof(bytes)); rx(bytes, 430U); rx(bytes, 100U); drain(); assert(g_raster_rx_fault);
  tick += 1001U; drain(); rx(mixed, 4U); drain(); tick += 11U; drain(); assert(render_calls == 1U);
  for (i = 1U; i < (unsigned)argc; i++) fixtures(argv[i]);
  puts("UART App protocol tests passed: fragmentation, retry deduplication, styles, busy, CRC, sequence, font, paper, timeout, abort, raster and raw GBK");
  return 0;
}
