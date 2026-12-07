// 此文件由uart_raster_printer.c包含，复用流式解析器且无需改动Keil工程文件列表。
#define UART_APP_PAYLOAD_MAX 416U // 单帧含最多8行点阵及112/50命令，完整帧430字节
#define UART_APP_HEADER_SIZE 12U // RS B、版本、操作、会话号、序号、长度
#define UART_APP_JOB_TIMEOUT 30000U // 30秒没有新帧则释放机芯，必须重新握手
#define UART_APP_FRAME_TIMEOUT 3000U // 一帧跨多个BLE包时允许的最大收包静默

static uint8_t g_app_rx[UART_APP_HEADER_SIZE + UART_APP_PAYLOAD_MAX + 2U]; // 当前完整帧
static uint16_t g_app_rx_length; // 已收帧字节数，0表示等待RS
static uint32_t g_app_session; // HELLO建立的非零随机会话号
static uint16_t g_app_sequence; // 最近已经处理并缓存应答的帧序号
static uint16_t g_app_request_crc; // 最近帧校验，区分同序号不同内容
static uint8_t g_app_reply[16]; // 上一帧应答，用于丢确认后安全重发
static uint8_t g_app_has_reply; // 1表示应答缓存有效
static uint8_t g_app_session_valid; // 超时后为0，禁止旧会话继续打印
static uint32_t g_app_activity_tick; // 最近一条有效会话帧的处理时刻

/*
- UartApp_Read16：读取协议小端16位字段。
- 1. 读取低字节；2. 合并高字节。
- 入参：p指向至少2字节的字段。
- 返回值：无符号16位字段值，无错误码。
*/
static uint16_t UartApp_Read16(const uint8_t *p)
{
  return (uint16_t)(p[0] | ((uint16_t)p[1] << 8U));
}

/*
- UartApp_Read32：读取协议小端会话号。
- 1. 读取低16位；2. 合并高16位。
- 入参：p指向至少4字节的字段。
- 返回值：无符号32位会话号，无错误码。
*/
static uint32_t UartApp_Read32(const uint8_t *p)
{
  return (uint32_t)UartApp_Read16(p) | ((uint32_t)UartApp_Read16(p + 2U) << 16U);
}

/*
- UartApp_Crc：计算CRC-16/CCITT-FALSE。
- 1. 初值FFFF；2. 按字节异或并用多项式1021逐位更新。
- 入参：p为数据地址，length为字节数。
- 返回值：16位CRC，无错误码。
*/
static uint16_t UartApp_Crc(const uint8_t *p, uint16_t length)
{
  uint16_t crc = 0xFFFFU; // CCITT-FALSE初始值
  uint16_t i; // 当前字节
  uint8_t bit; // 当前位
  for (i = 0U; i < length; i++)
  {
    crc ^= (uint16_t)p[i] << 8U;
    for (bit = 0U; bit < 8U; bit++)
    {
      crc = (crc & 0x8000U) ? (uint16_t)((crc << 1U) ^ 0x1021U) : (uint16_t)(crc << 1U);
    }
  }
  return crc;
}

/*
- UartApp_SendReply：生成并发送当前帧的固定长度应答。
- 1. 拷贝版本、操作、会话与序号；2. 写入状态和上限；3. 追加CRC并从主循环发送。
- 入参：status为0成功或1至8协议错误，detail为字库/机芯错误枚举。
- 返回值：无；发送失败可由App同序号重试恢复。
*/
static void UartApp_SendReply(uint8_t status, uint8_t detail)
{
  uint16_t crc; // 应答CRC
  g_app_reply[0] = 0x1EU;
  g_app_reply[1] = 0x62U;
  memcpy(&g_app_reply[2], &g_app_rx[2], 8U);
  g_app_reply[3] |= 0x80U;
  g_app_reply[10] = status;
  g_app_reply[11] = detail;
  g_app_reply[12] = (uint8_t)UART_APP_PAYLOAD_MAX;
  g_app_reply[13] = (uint8_t)(UART_APP_PAYLOAD_MAX >> 8U);
  crc = UartApp_Crc(&g_app_reply[2], 12U);
  g_app_reply[14] = (uint8_t)crc;
  g_app_reply[15] = (uint8_t)(crc >> 8U);
  (void)HAL_UART_Transmit(&huart1, g_app_reply, sizeof(g_app_reply), 100U);
}

/*
- UartApp_Release：释放App独占并丢弃未完成内容。
- 1. 清除任务标志；2. 恢复ESC/POS起始边界。
- 入参：无。
- 返回值：无；不改变任何机芯加热、下载或调试配置。
*/
static void UartApp_Release(void)
{
  g_uart_job_active = 0U;
  UartRasterPrinter_ResetParser();
}

/*
- UartRasterPrinter_OwnsJob：供主循环仲裁USB队列处理。
- 1. 返回App是否处于BEGIN至END/ABORT间的独占阶段。
- 入参：无。
- 返回值：1为App独占，0为USB可处理。
*/
uint8_t UartRasterPrinter_OwnsJob(void)
{
  return g_uart_job_active;
}

/*
- UartApp_PrintRaster：消费暂存图块并调用原机芯接口。
- 1. 校验存在图块；2. 以原加热参数打印；3. 保存机芯错误。
- 入参：无。
- 返回值：无；status=2无图块、5机芯错误、0成功。
*/
static void UartApp_PrintRaster(void)
{
  uint16_t rows = g_raster_ready_rows; // 本次已校验的点行数
  g_raster_ready_rows = 0U;
  if (rows == 0U) { g_uart_app_status = 2U; return; }
  g_raster_thermal_status = ThermalPrinter_PrintBitmapRows(&g_raster_body[UART_RASTER_STORE_HEADER], rows,
                                                           THERMAL_PRINTER_INITIAL_HEAT_US, 0U);
  g_raster_last_result = (g_raster_thermal_status == THERMAL_PRINTER_STATUS_OK) ? UART_RASTER_PRINTED : UART_RASTER_PRINT_FAILED;
  if (g_raster_thermal_status != THERMAL_PRINTER_STATUS_OK)
  {
    g_uart_app_status = 5U;
    g_uart_app_detail = (uint8_t)g_raster_thermal_status;
  }
}

/*
- UartApp_Execute：执行一帧完整且CRC正确的ESC/POS数据。
- 1. 逐字节复用原解析器；2. 在命令边界和满行时打印文字；3. 执行112/50并拒绝末尾半命令。
- 入参：data为命令体，length为1至416字节的长度。
- 返回值：无；错误保存在g_uart_app_status/detail，失败可能已产生部分出纸。
*/
static void UartApp_Execute(const uint8_t *data, uint16_t length)
{
  uint16_t i; // 当前命令体字节偏移
  uint16_t width; // 下一字符的缩放后点宽
  uint8_t action; // 原解析器的动作：0继续、1打印图块、2打印满行
  g_uart_app_executing = 1U;
  for (i = 0U; (i < length) && (g_uart_app_status == 0U); i++)
  {
    width = ((data[i] >= 0x81U && data[i] <= 0xFEU) ? FONT24_GBK_WIDTH : FONT24_ASCII_WIDTH) * g_uart_scale_x;
    if ((g_uart_text_length > 0U) && (g_uart_gbk_high == 0U) && (g_raster_state == UART_RASTER_WAIT_COMMAND) &&
        ((data[i] < 0x20U) || (g_uart_text_width + width > FONT24_LINE_DOTS)))
    {
      UartRasterPrinter_PrintText();
      g_uart_wrapped = 1U;
      if (g_uart_app_status != 0U) { break; }
    }
    action = UartRasterPrinter_ConsumeByte(data[i]);
    if (action == 2U) { UartRasterPrinter_PrintText(); g_uart_wrapped = 1U; }
    else if (action == 1U) { UartApp_PrintRaster(); }
    else if (g_raster_last_result == UART_RASTER_INVALID_FRAME) { g_uart_app_status = 6U; }
  }
  if ((g_uart_text_length != 0U) || (g_uart_gbk_high != 0U) || (g_raster_state != UART_RASTER_WAIT_COMMAND))
  {
    g_uart_app_status = 6U; // 每帧必须在完整命令或文本行边界结束
  }
  g_uart_app_executing = 0U;
}

/*
- UartApp_HandleFrame：处理一条校验正确的请求，提供幂等的停等传输。
- 1. 同会话同序号同CRC直接重发缓存，绝不重复出纸。
- 2. 校验HELLO/BEGIN/DATA/END/ABORT的状态和序号。
- 3. 主循环执行后生成应答，失败释放独占，禁止失败任务继续。
- 入参：length为数据长度，crc为请求校验值。
- 返回值：无；应答status=0成功、2状态、3忙、4字库、5机芯、6命令、7序号。
*/
static void UartApp_HandleFrame(uint16_t length, uint16_t crc)
{
  uint32_t session = UartApp_Read32(&g_app_rx[4]); // 本帧随机会话号
  uint16_t seq = UartApp_Read16(&g_app_rx[8]); // 本帧递增序号
  uint8_t op = g_app_rx[3]; // 1握手、2开始、3数据、4结束、5取消
  uint8_t status = 0U; // 本帧处理结果
  if (g_app_has_reply && session == g_app_session && seq == g_app_sequence && crc == g_app_request_crc)
  {
    (void)HAL_UART_Transmit(&huart1, g_app_reply, sizeof(g_app_reply), 100U);
    g_app_activity_tick = HAL_GetTick();
    return;
  }
  if (op == 1U && seq == 0U && length == 0U && session != 0U && session != g_app_session)
  {
    if (g_uart_job_active != 0U) { status = 3U; }
    else
    {
      g_app_session = session;
      g_app_session_valid = 1U;
      g_app_has_reply = 0U;
      UartRasterPrinter_ResetParser();
      g_uart_error_pending = 0U;
    }
  }
  else if (!g_app_session_valid || session != g_app_session) { status = 2U; }
  else if (!g_app_has_reply || seq != (uint16_t)(g_app_sequence + 1U)) { status = 7U; }
  else if (op == 2U && length == 0U && !g_uart_job_active)
  {
    if (UsbTextPrinter_IsBusy() || PrinterUartBridge_HasPendingPackets()) { status = 3U; }
    else { g_uart_job_active = 1U; UartRasterPrinter_ResetParser(); g_uart_error_pending = 0U; }
  }
  else if (op == 3U && length > 0U && g_uart_job_active)
  {
    g_uart_app_status = 0U;
    g_uart_app_detail = 0U;
    g_raster_last_result = UART_RASTER_IDLE;
    UartApp_Execute(&g_app_rx[UART_APP_HEADER_SIZE], length);
    status = g_uart_app_status;
    if (status != 0U) { UartApp_Release(); }
  }
  else if (op == 4U && length == 0U && g_uart_job_active)
  {
    g_uart_app_status = 0U;
    g_uart_app_detail = 0U;
    UartRasterPrinter_Feed(24U);
    status = g_uart_app_status;
    UartApp_Release();
  }
  else if (op == 5U && length == 0U) { UartApp_Release(); }
  else { status = 2U; }

  // 状态/序号错误不覆盖上一条已执行帧的应答缓存。
  if (status == 2U || status == 7U || session != g_app_session || (status == 3U && op == 1U))
  {
    uint8_t saved[16]; // 保留真正已执行帧的应答
    memcpy(saved, g_app_reply, sizeof(saved));
    UartApp_SendReply(status, 0U);
    memcpy(g_app_reply, saved, sizeof(saved));
    return;
  }
  g_app_sequence = seq;
  g_app_request_crc = crc;
  g_app_has_reply = 1U;
  g_app_activity_tick = HAL_GetTick();
  UartApp_SendReply(status, (status == 4U || status == 5U) ? g_uart_app_detail : 0U);
}

/*
- UartApp_ReceiveFault：串口丢字节时取消当前帧和会话。
- 1. 丢弃接收帧；2. 释放任务；3. 要求静默恢复后重新HELLO。
- 入参：无。
- 返回值：无；App将通过应答超时发现故障。
*/
static void UartApp_ReceiveFault(void)
{
  g_app_rx_length = 0U;
  g_app_session_valid = 0U;
  g_app_has_reply = 0U;
  UartApp_Release();
}

/*
- UartApp_CheckTimeout：主循环检查分帧静默与独占租约超时。
- 1. 超过3秒没有续包则丢弃当前帧；2. 超过30秒没有有效请求则释放任务和会话。
- 入参：无。
- 返回值：无；超时不会重新执行旧任务。
*/
static void UartApp_CheckTimeout(void)
{
  if (g_app_rx_length && HAL_GetTick() - g_raster_last_rx_tick >= UART_APP_FRAME_TIMEOUT)
  {
    g_app_rx_length = 0U;
  }
  if (g_app_session_valid && HAL_GetTick() - g_app_activity_tick >= UART_APP_JOB_TIMEOUT)
  {
    UartApp_ReceiveFault();
  }
}

/*
- UartApp_Receive：按长度接收App帧，帧体中的任意字节均不进入文本解析。
- 1. 识别RS B与版本；2. 校验416字节上限并收齐；3. 验证CRC后执行。
- 入参：byte为USART队列中的一个字节。
- 返回值：无；CRC或版本错误静默丢弃，App以同序号重试。
*/
static void UartApp_Receive(uint8_t byte)
{
  uint16_t length; // 当前声明的数据长度
  uint16_t crc; // 帧尾校验值
  g_app_rx[g_app_rx_length++] = byte;
  if ((g_app_rx_length == 2U && byte != 0x42U) || (g_app_rx_length == 3U && byte != 1U))
  {
    UartApp_ReceiveFault();
    g_raster_rx_fault = 1U; // 错误帧头后整段丢弃，避免其正文落入裸文本入口
    return;
  }
  if (g_app_rx_length < UART_APP_HEADER_SIZE) { return; }
  length = UartApp_Read16(&g_app_rx[10]);
  if (length > UART_APP_PAYLOAD_MAX)
  {
    UartApp_ReceiveFault();
    g_raster_rx_fault = 1U; // 丢弃超长帧余下字节，静默恢复前禁止落入裸文本入口
    return;
  }
  if (g_app_rx_length < UART_APP_HEADER_SIZE + length + 2U) { return; }
  crc = UartApp_Read16(&g_app_rx[UART_APP_HEADER_SIZE + length]);
  if (crc == UartApp_Crc(&g_app_rx[2], UART_APP_HEADER_SIZE - 2U + length))
  {
    UartApp_HandleFrame(length, crc);
  }
  g_app_rx_length = 0U;
}
