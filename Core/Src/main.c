/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "spi.h"
#include "tim.h"
#include "usart.h"
#include "usb_device.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "local_print_demo.h"
#include "printer_uart_bridge.h"
#include "uart_raster_printer.h"
#include "usb_text_printer.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/*
- ResetDiagnostics_Log：在USART1可用后输出本次启动的RCC复位来源
- 串口用于二进制协议时直接返回
- 1. 把RCC_CSR原始值转换为8位十六进制，便于核对CMS32实际标志位
- 2. 分别输出外部引脚、掉电检测、软件、看门狗和低功耗复位标志
- 3. 没有任何已知复位标志时输出NO RCC FLAG，用于识别异常跳回Reset_Handler
- 入参：
- reset_flags：HAL_Init之后保存的RCC_CSR寄存器原始值
- 返回值：
- 无；USART1发送失败不会阻止后续安全初始化
*/
static void ResetDiagnostics_Log(uint32_t reset_flags)
{
  static const uint8_t hex_digits[] = "0123456789ABCDEF"; // 十六进制字符查表
  char csr_text[] = "RESET CSR=0x00000000\r\n";          // RCC_CSR原始值日志模板
  uint32_t known_flags;                                  // 当前芯片头文件支持的复位标志集合
  uint8_t index;                                         // 当前转换的十六进制数字下标

  if (USART1_DIAGNOSTICS_ENABLED == 0U)
  {
    return;
  }

  for (index = 0U; index < 8U; index++)
  {
    csr_text[12U + index] = (char)hex_digits[(reset_flags >> ((7U - index) * 4U)) & 0x0FU];
  }
  (void)HAL_UART_Transmit(&huart1, (uint8_t *)csr_text, (uint16_t)(sizeof(csr_text) - 1U), 100U);

  known_flags = RCC_CSR_PINRSTF | RCC_CSR_PORRSTF | RCC_CSR_SFTRSTF | RCC_CSR_IWDGRSTF | RCC_CSR_WWDGRSTF | RCC_CSR_LPWRRSTF;
  if ((reset_flags & RCC_CSR_PINRSTF) != 0U)
  {
    static const uint8_t text[] = "RESET CAUSE: PIN/NRST\r\n";
    (void)HAL_UART_Transmit(&huart1, (uint8_t *)text, (uint16_t)(sizeof(text) - 1U), 100U);
  }
  if ((reset_flags & RCC_CSR_PORRSTF) != 0U)
  {
    static const uint8_t text[] = "RESET CAUSE: POR/PDR POWER\r\n";
    (void)HAL_UART_Transmit(&huart1, (uint8_t *)text, (uint16_t)(sizeof(text) - 1U), 100U);
  }
  if ((reset_flags & RCC_CSR_SFTRSTF) != 0U)
  {
    static const uint8_t text[] = "RESET CAUSE: SOFTWARE\r\n";
    (void)HAL_UART_Transmit(&huart1, (uint8_t *)text, (uint16_t)(sizeof(text) - 1U), 100U);
  }
  if ((reset_flags & RCC_CSR_IWDGRSTF) != 0U)
  {
    static const uint8_t text[] = "RESET CAUSE: IWDG\r\n";
    (void)HAL_UART_Transmit(&huart1, (uint8_t *)text, (uint16_t)(sizeof(text) - 1U), 100U);
  }
  if ((reset_flags & RCC_CSR_WWDGRSTF) != 0U)
  {
    static const uint8_t text[] = "RESET CAUSE: WWDG\r\n";
    (void)HAL_UART_Transmit(&huart1, (uint8_t *)text, (uint16_t)(sizeof(text) - 1U), 100U);
  }
  if ((reset_flags & RCC_CSR_LPWRRSTF) != 0U)
  {
    static const uint8_t text[] = "RESET CAUSE: LOW POWER\r\n";
    (void)HAL_UART_Transmit(&huart1, (uint8_t *)text, (uint16_t)(sizeof(text) - 1U), 100U);
  }
  if ((reset_flags & known_flags) == 0U)
  {
    static const uint8_t text[] = "RESET CAUSE: NO RCC FLAG\r\n";
    (void)HAL_UART_Transmit(&huart1, (uint8_t *)text, (uint16_t)(sizeof(text) - 1U), 100U);
  }
}

/* USER CODE END 0 */

/*
- main：初始化硬件并在主循环顺序处理各个打印入口
- 1. 初始化HAL、外设、USB和机芯应用
- 2. 启用USART1接收
- 3. 优先处理USB，再处理串口，最后根据两个入口的占用状态处理本地按键
- 入参：无
- 返回值：无；正常运行时持续执行主循环
*/
int main(void)
{

  /* USER CODE BEGIN 1 */
  uint8_t local_print_allowed; // 1允许按键独占机芯，0表示USB或串口仍有待处理内容
  uint32_t reset_flags;        // HAL初始化后立即保存、等待USART1输出的RCC复位标志

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */
  reset_flags = RCC->CSR;

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  PrinterUartBridge_Init();

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_USB_DEVICE_Init();
  MX_USART1_UART_Init();
  MX_SPI1_Init();
  MX_SPI2_Init();
  MX_TIM2_Init();
  /* USER CODE BEGIN 2 */
  UsbTextPrinter_Init();
  LocalPrintDemo_Init();
  UartRasterPrinter_Init();

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    UsbTextPrinter_Process();
    if (UartRasterPrinter_OwnsJob() == 0U)
    {
      PrinterUartBridge_Process();
    }
    UartRasterPrinter_Process();

    // USB或串口有待打印内容时，按键只完成消抖，等待共享机芯空闲
    local_print_allowed = ((UsbTextPrinter_IsBusy() == 0U) && (PrinterUartBridge_HasPendingPackets() == 0U) &&
                           (UartRasterPrinter_IsBusy() == 0U)) ? 1U : 0U;
    LocalPrintDemo_Process(local_print_allowed);

//		HAL_GPIO_TogglePin(GPIOB,GPIO_PIN_9);
//		HAL_GPIO_TogglePin(GPIOB,GPIO_PIN_8);
//		HAL_Delay(500);

		
		
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.Prediv1Source = RCC_PREDIV1_SOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
  RCC_OscInitStruct.PLL2.PLL2State = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_USB;
  PeriphClkInit.UsbClockSelection = RCC_USBCLKSOURCE_PLL_DIV3;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure the Systick interrupt time
  */
  __HAL_RCC_PLLI2S_ENABLE();
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
