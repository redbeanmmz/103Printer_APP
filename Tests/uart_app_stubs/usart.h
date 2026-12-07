#ifndef UART_APP_TEST_USART_H
#define UART_APP_TEST_USART_H
#include <stdint.h>
typedef struct { uint32_t SR, DR; } MockUartRegisters; // 主机模拟的USART寄存器
typedef struct { MockUartRegisters *Instance; } UART_HandleTypeDef; // 只保留生产代码实际使用的成员
typedef enum { HAL_OK = 0, HAL_ERROR = 1 } HAL_StatusTypeDef; // 模拟UART发送返回值
extern UART_HandleTypeDef huart1;
#define UART_FLAG_PE 1U
#define UART_FLAG_FE 2U
#define UART_FLAG_NE 4U
#define UART_FLAG_ORE 8U
#define UART_FLAG_RXNE 32U
#define UART_IT_ERR 1U
#define UART_IT_RXNE 2U
#define USART1_IRQn 37U
#define __HAL_UART_CLEAR_OREFLAG(h) ((void)(h))
#define __HAL_UART_ENABLE_IT(h, it) ((void)(h), (void)(it))
#define HAL_NVIC_SetPriority(a,b,c) ((void)(a),(void)(b),(void)(c))
#define HAL_NVIC_EnableIRQ(a) ((void)(a))
#define __get_PRIMASK() 0U
#define __disable_irq() ((void)0)
#define __set_PRIMASK(a) ((void)(a))
uint32_t HAL_GetTick(void);
HAL_StatusTypeDef HAL_UART_Transmit(UART_HandleTypeDef *h, const uint8_t *p, uint16_t length, uint32_t timeout);
#endif
