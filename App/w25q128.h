#ifndef __W25Q128_H
#define __W25Q128_H

#include <stdint.h>

// W25Q128 容量为 16 MiB，所有只读地址必须落在此范围内
#define W25Q128_CAPACITY_BYTES 0x01000000UL

// W25Q128 只读驱动返回状态
typedef enum
{
  W25Q128_STATUS_OK = 0,
  W25Q128_STATUS_INVALID_ARGUMENT,
  W25Q128_STATUS_ADDRESS_OVERFLOW,
  W25Q128_STATUS_SPI_ERROR
} W25Q128_Status;

void W25Q128_InitSafe(void);
W25Q128_Status W25Q128_ReadJedecId(uint32_t *jedec_id);
W25Q128_Status W25Q128_Read(uint32_t address, uint8_t *data, uint16_t length);

#endif /* __W25Q128_H */
