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
#include "string.h"
#include "stdio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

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
SPI_HandleTypeDef hspi1;

UART_HandleTypeDef huart2;

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART2_UART_Init(void);
static void MX_SPI1_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
#define MCP2515_CS_PORT GPIOB
#define MCP2515_CS_PIN  GPIO_PIN_6

void MCP2515_CS_Low(void)
{
    HAL_GPIO_WritePin(MCP2515_CS_PORT,
                      MCP2515_CS_PIN,
                      GPIO_PIN_RESET);
}

void MCP2515_CS_High(void)
{
    HAL_GPIO_WritePin(MCP2515_CS_PORT,
                      MCP2515_CS_PIN,
                      GPIO_PIN_SET);
}

void MCP2515_Reset(void)
{
    uint8_t cmd = 0xC0;

    MCP2515_CS_Low();

    HAL_SPI_Transmit(&hspi1,
                     &cmd,
                     1,
                     HAL_MAX_DELAY);

    MCP2515_CS_High();

    HAL_Delay(10);
}

uint8_t MCP2515_ReadRegister(uint8_t address)
{
    uint8_t tx[2];
    uint8_t rx[2];

    tx[0] = 0x03;       // READ command
    tx[1] = address;

    MCP2515_CS_Low();

    HAL_SPI_TransmitReceive(&hspi1,
                            tx,
                            rx,
                            2,
                            HAL_MAX_DELAY);

    uint8_t dummy = 0x00;
    uint8_t data;

    HAL_SPI_TransmitReceive(&hspi1,
                            &dummy,
                            &data,
                            1,
                            HAL_MAX_DELAY);

    MCP2515_CS_High();

    return data;
}

void MCP2515_WriteRegister(uint8_t address, uint8_t data)
{
    uint8_t tx[3];

    tx[0] = 0x02;
    tx[1] = address;
    tx[2] = data;

    MCP2515_CS_Low();

    HAL_SPI_Transmit(&hspi1,
                     tx,
                     3,
                     HAL_MAX_DELAY);

    MCP2515_CS_High();
}
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_USART2_UART_Init();
  MX_SPI1_Init();
  /* USER CODE BEGIN 2 */
  /* USER CODE BEGIN 2 */

  char msg[100];
  uint32_t start_cycles;
  uint32_t end_cycles;
  uint32_t elapsed_cycles;

  #define TEST_COUNT 10000
  /* CS must be HIGH when idle */
  MCP2515_CS_High();
  HAL_Delay(100);

  /* STM32 startup message */
  sprintf(msg, "STM32 started\r\n");
  HAL_UART_Transmit(&huart2,
                    (uint8_t *)msg,
                    strlen(msg),
                    HAL_MAX_DELAY);

  /* Reset MCP2515 */
  sprintf(msg, "Resetting MCP2515...\r\n");
  HAL_UART_Transmit(&huart2,
                    (uint8_t *)msg,
                    strlen(msg),
                    HAL_MAX_DELAY);

  MCP2515_Reset();
  HAL_Delay(100);

  /* Verify MCP2515 after reset */
  uint8_t canstat = MCP2515_ReadRegister(0x0E);
  uint8_t canctrl = MCP2515_ReadRegister(0x0F);

  sprintf(msg, "CANSTAT = 0x%02X\r\n", canstat);
  HAL_UART_Transmit(&huart2,
                    (uint8_t *)msg,
                    strlen(msg),
                    HAL_MAX_DELAY);

  sprintf(msg, "CANCTRL = 0x%02X\r\n", canctrl);
  HAL_UART_Transmit(&huart2,
                    (uint8_t *)msg,
                    strlen(msg),
                    HAL_MAX_DELAY);

  HAL_Delay(1000);
  CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;

  DWT->CYCCNT = 0;

  DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;

  /* Verify DWT counter is running */
  uint32_t dwt_test_start = DWT->CYCCNT;

  for (volatile uint32_t i = 0; i < 1000; i++)
  {
      __NOP();
  }

  uint32_t dwt_test_end = DWT->CYCCNT;

  if (dwt_test_end == dwt_test_start)
  {
      sprintf(msg,
              "ERROR: DWT counter not running\r\n");

      HAL_UART_Transmit(&huart2,
                        (uint8_t *)msg,
                        strlen(msg),
                        HAL_MAX_DELAY);
  }
  else
  {
      sprintf(msg,
              "DWT counter OK\r\n");

      HAL_UART_Transmit(&huart2,
                        (uint8_t *)msg,
                        strlen(msg),
                        HAL_MAX_DELAY);
  }
  /* USER CODE END 2 */


  /* Infinite loop */
  /* USER CODE BEGIN WHILE */

//  while (1)
//  {
//      /*
//       * Write CANCTRL = 0x85
//       *
//       * 0x85 = Normal mode request
//       */
//      MCP2515_WriteRegister(0x0F, 0x85);
//
//      HAL_Delay(10);
//
//      /*
//       * Read CANCTRL back
//       */
//      uint8_t value = MCP2515_ReadRegister(0x0F);
//
//      sprintf(msg,
//              "CANCTRL = 0x%02X\r\n",
//              value);
//
//      HAL_UART_Transmit(&huart2,
//                        (uint8_t *)msg,
//                        strlen(msg),
//                        HAL_MAX_DELAY);
//
//      HAL_Delay(1000);
//
//      /*
//       * Write CANCTRL = 0x87
//       *
//       * 0x87 = Configuration mode
//       */
//      MCP2515_WriteRegister(0x0F, 0x87);
//
//      HAL_Delay(10);
//
//      /*
//       * Read CANCTRL back
//       */
//      value = MCP2515_ReadRegister(0x0F);
//
//      sprintf(msg,
//              "CANCTRL = 0x%02X\r\n",
//              value);
//
//      HAL_UART_Transmit(&huart2,
//                        (uint8_t *)msg,
//                        strlen(msg),
//                        HAL_MAX_DELAY);
//
//      HAL_Delay(1000);
//  }
  while (1)
  {
      uint8_t tx[3] = {0x03, 0x0E, 0x00};
      uint8_t rx[3];

      /* Start timing */
      DWT->CYCCNT = 0;
      start_cycles = DWT->CYCCNT;

      for (uint32_t i = 0; i < TEST_COUNT; i++)
      {
          MCP2515_CS_Low();

          HAL_SPI_TransmitReceive(&hspi1,
                                  tx,
                                  rx,
                                  3,
                                  HAL_MAX_DELAY);

          MCP2515_CS_High();
      }

      /* Stop timing */
      end_cycles = DWT->CYCCNT;

      elapsed_cycles = end_cycles - start_cycles;

      /*
       * Check whether DWT is actually counting.
       */
      if (elapsed_cycles == 0)
      {
          sprintf(msg,
                  "\r\nERROR: DWT counter is not running!\r\n");

          HAL_UART_Transmit(&huart2,
                            (uint8_t *)msg,
                            strlen(msg),
                            HAL_MAX_DELAY);

          HAL_Delay(2000);
          continue;
      }

      /*
       * CPU clock = 84 MHz
       * 84 cycles = 1 us
       */
      uint32_t elapsed_us =
          (elapsed_cycles + 42) / 84;

      /*
       * Prevent divide-by-zero.
       */
      if (elapsed_us == 0)
      {
          sprintf(msg,
                  "\r\nERROR: elapsed time is zero!\r\n");

          HAL_UART_Transmit(&huart2,
                            (uint8_t *)msg,
                            strlen(msg),
                            HAL_MAX_DELAY);

          HAL_Delay(2000);
          continue;
      }

      uint32_t total_bytes = TEST_COUNT * 3;

      /*
       * Use uint64_t so the multiplication
       * does not overflow.
       */
      uint64_t throughput =
          ((uint64_t)total_bytes * 1000000ULL)
          / elapsed_us;

      uint32_t throughput_kbps =
          (uint32_t)(throughput / 1000ULL);

      sprintf(msg,
              "\r\nSPI SPEED TEST\r\n"
              "Transfers        : %lu\r\n"
              "Bytes transferred: %lu\r\n"
              "Elapsed time     : %lu us\r\n"
              "Throughput       : %lu bytes/s\r\n"
              "Throughput       : %lu kB/s\r\n",
              TEST_COUNT,
              total_bytes,
              elapsed_us,
              (uint32_t)throughput,
              throughput_kbps);

      HAL_UART_Transmit(&huart2,
                        (uint8_t *)msg,
                        strlen(msg),
                        HAL_MAX_DELAY);

      HAL_Delay(2000);
  }
  /* USER CODE END WHILE */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE2);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 16;
  RCC_OscInitStruct.PLL.PLLN = 336;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV4;
  RCC_OscInitStruct.PLL.PLLQ = 7;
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
}

/**
  * @brief SPI1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_SPI1_Init(void)
{

  /* USER CODE BEGIN SPI1_Init 0 */

  /* USER CODE END SPI1_Init 0 */

  /* USER CODE BEGIN SPI1_Init 1 */

  /* USER CODE END SPI1_Init 1 */
  /* SPI1 parameter configuration*/
  hspi1.Instance = SPI1;
  hspi1.Init.Mode = SPI_MODE_MASTER;
  hspi1.Init.Direction = SPI_DIRECTION_2LINES;
  hspi1.Init.DataSize = SPI_DATASIZE_8BIT;
  hspi1.Init.CLKPolarity = SPI_POLARITY_LOW;
  hspi1.Init.CLKPhase = SPI_PHASE_1EDGE;
  hspi1.Init.NSS = SPI_NSS_SOFT;
  hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_16;
  hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi1.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi1.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi1.Init.CRCPolynomial = 10;
  if (HAL_SPI_Init(&hspi1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI1_Init 2 */

  /* USER CODE END SPI1_Init 2 */

}

/**
  * @brief USART2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART2_UART_Init(void)
{

  /* USER CODE BEGIN USART2_Init 0 */

  /* USER CODE END USART2_Init 0 */

  /* USER CODE BEGIN USART2_Init 1 */

  /* USER CODE END USART2_Init 1 */
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 115200;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART2_Init 2 */

  /* USER CODE END USART2_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(MCP_2515_CS_GPIO_Port, MCP_2515_CS_Pin, GPIO_PIN_SET);

  /*Configure GPIO pin : B1_Pin */
  GPIO_InitStruct.Pin = B1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(B1_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : MCP_2515_CS_Pin */
  GPIO_InitStruct.Pin = MCP_2515_CS_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(MCP_2515_CS_GPIO_Port, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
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
