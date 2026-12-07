#include "w25q128.h"

#include "main.h"
#include "spi.h"

#define W25Q128_COMMAND_READ_JEDEC_ID 0x9FU // JEDEC ID读取命令
#define W25Q128_COMMAND_READ_DATA     0x03U // 普通24位地址读取命令
#define W25Q128_SPI_TIMEOUT_MS        20U   // 单次阻塞SPI操作最长等待时间

/*
- W25Q128_Select：控制W25Q128的软件片选信号
- 1. 根据selected决定PA4输出电平
- 2. selected为1时拉低CS，selected为0时拉高CS
- 入参：
- selected：1表示选中W25Q128，0表示释放W25Q128
- 返回值：
- 无
*/
static void W25Q128_Select(uint8_t selected)
{
  HAL_GPIO_WritePin(SPI1_NSS_GPIO_Port, SPI1_NSS_Pin, (selected != 0U) ? GPIO_PIN_RESET : GPIO_PIN_SET);
}

/*
- W25Q128_InitSafe：把W25Q128片选恢复到未选中安全状态
- 1. 将PA4片选信号拉高
- 2. 不发送任何Flash命令，也不修改Flash内容
- 入参：
- 无
- 返回值：
- 无
*/
void W25Q128_InitSafe(void)
{
  W25Q128_Select(0U);
}

/*
- W25Q128_ReadJedecId：读取W25Q128的三字节JEDEC器件标识
- 1. 检查输出指针
- 2. 拉低CS并发送0x9F命令
- 3. 读取厂商、存储类型和容量三个字节
- 4. 无论成功或失败都拉高CS
- 入参：
- jedec_id：用于返回24位JEDEC ID的变量地址
- 返回值：
- W25Q128_STATUS_OK：读取成功
- W25Q128_STATUS_INVALID_ARGUMENT：jedec_id为空
- W25Q128_STATUS_SPI_ERROR：SPI发送或接收失败
*/
W25Q128_Status W25Q128_ReadJedecId(uint32_t *jedec_id)
{
  uint8_t command = W25Q128_COMMAND_READ_JEDEC_ID; // 本次发送的JEDEC ID命令
  uint8_t id_bytes[3] = {0xFFU, 0xFFU, 0xFFU};     // 接收厂商、类型和容量字节
  HAL_StatusTypeDef hal_status;                    // HAL SPI调用返回状态

  if (jedec_id == NULL)
  {
    return W25Q128_STATUS_INVALID_ARGUMENT;
  }

  W25Q128_Select(1U);
  hal_status = HAL_SPI_Transmit(&hspi1, &command, 1U, W25Q128_SPI_TIMEOUT_MS);
  if (hal_status == HAL_OK)
  {
    hal_status = HAL_SPI_Receive(&hspi1, id_bytes, sizeof(id_bytes), W25Q128_SPI_TIMEOUT_MS);
  }
  W25Q128_Select(0U);

  if (hal_status != HAL_OK)
  {
    *jedec_id = 0U;
    return W25Q128_STATUS_SPI_ERROR;
  }

  *jedec_id = ((uint32_t)id_bytes[0] << 16) | ((uint32_t)id_bytes[1] << 8) | id_bytes[2];
  return W25Q128_STATUS_OK;
}

/*
- W25Q128_Read：从W25Q128指定24位地址读取连续数据
- 1. 检查缓冲区、长度和地址范围
- 2. 拉低CS并发送0x03命令及三字节地址
- 3. 通过SPI1接收指定长度数据
- 4. 无论成功或失败都拉高CS
- 入参：
- address：W25Q128中的起始字节地址
- data：保存读取数据的目标缓冲区
- length：需要读取的字节数
- 返回值：
- W25Q128_STATUS_OK：读取成功
- W25Q128_STATUS_INVALID_ARGUMENT：data为空或length为0
- W25Q128_STATUS_ADDRESS_OVERFLOW：读取范围超过16 MiB容量
- W25Q128_STATUS_SPI_ERROR：SPI发送或接收失败
*/
W25Q128_Status W25Q128_Read(uint32_t address, uint8_t *data, uint16_t length)
{
  uint8_t command[4];           // 0x03命令和24位读取地址
  HAL_StatusTypeDef hal_status; // HAL SPI调用返回状态

  if ((data == NULL) || (length == 0U))
  {
    return W25Q128_STATUS_INVALID_ARGUMENT;
  }
  if ((address >= W25Q128_CAPACITY_BYTES) || ((uint32_t)length > (W25Q128_CAPACITY_BYTES - address)))
  {
    return W25Q128_STATUS_ADDRESS_OVERFLOW;
  }

  command[0] = W25Q128_COMMAND_READ_DATA;
  command[1] = (uint8_t)(address >> 16);
  command[2] = (uint8_t)(address >> 8);
  command[3] = (uint8_t)address;

  W25Q128_Select(1U);
  hal_status = HAL_SPI_Transmit(&hspi1, command, sizeof(command), W25Q128_SPI_TIMEOUT_MS);
  if (hal_status == HAL_OK)
  {
    hal_status = HAL_SPI_Receive(&hspi1, data, length, W25Q128_SPI_TIMEOUT_MS);
  }
  W25Q128_Select(0U);

  return (hal_status == HAL_OK) ? W25Q128_STATUS_OK : W25Q128_STATUS_SPI_ERROR;
}
