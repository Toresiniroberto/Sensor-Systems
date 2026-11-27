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

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "stm32f4xx_hal_tim.h"
#include "string.h"
#include <stdio.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define LIS2DE_ADDR   (0x28 << 1)   // 0101000
#define LIS2DW_ADDR   (0x18 << 1)   // 0011000
#define OUT_X_L       0x28          // primo registro di uscita
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
I2C_HandleTypeDef hi2c1;
DMA_HandleTypeDef hdma_i2c1_rx;
DMA_HandleTypeDef hdma_i2c1_tx;

TIM_HandleTypeDef htim2;

UART_HandleTypeDef huart2;
DMA_HandleTypeDef hdma_usart2_tx;

/* USER CODE BEGIN PV */
uint16_t ACC_ADD = 0;
uint8_t  is_lis2dw = 0;
uint8_t  sub_addr;            // globale: il DMA lo legge dopo il return
uint8_t  acc_raw[6];
char     uart_buf[64];
volatile uint8_t i2c_busy = 0;

// LIS2DE configuration: {register address, value}
uint8_t LIS2DE_CTRL_REG1[] = {[0]=0x20, [1]=0b00010111};  // ODR 1 hz, normal mode. X Y Z enabled
uint8_t LIS2DE_CTRL_REG2[] = {[0]=0x21, [1]=0b00000000};  // high pass filter bypassed
uint8_t LIS2DE_CTRL_REG4[] = {[0]=0x23, [1]=0b00000000};  // coninuous update, FS = +-2g

// LIS2DW configuration: {register address, value}
uint8_t LIS2DW_CTRL1[] = {[0]=0x20, [1]=0b00010001};      // ODR 1.6 hz, low power mode 2 (14 bit)
uint8_t LIS2DW_CTRL6[] = {[0]=0x25, [1]=0b00000000};      // FS = +-2g, lowpass path (no HPF)

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_DMA_Init(void);
static void MX_USART2_UART_Init(void);
static void MX_I2C1_Init(void);
static void MX_TIM2_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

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
  MX_DMA_Init();
  MX_USART2_UART_Init();
  MX_I2C1_Init();
  MX_TIM2_Init();
  /* USER CODE BEGIN 2 */

// Identificazione indirizzo 
if (HAL_I2C_Master_Transmit(&hi2c1, LIS2DE_ADDR, LIS2DE_CTRL_REG1, sizeof(LIS2DE_CTRL_REG1), 10) == HAL_OK) {
  ACC_ADD = LIS2DE_ADDR;  
  is_lis2dw = 0;
  HAL_I2C_Master_Transmit(&hi2c1, ACC_ADD, LIS2DE_CTRL_REG2, sizeof(LIS2DE_CTRL_REG2), 10);
  HAL_I2C_Master_Transmit(&hi2c1, ACC_ADD, LIS2DE_CTRL_REG4, sizeof(LIS2DE_CTRL_REG4), 10);
} 
else if (HAL_I2C_Master_Transmit(&hi2c1, LIS2DW_ADDR, LIS2DW_CTRL1, sizeof(LIS2DW_CTRL1), 10) == HAL_OK) {
  ACC_ADD = LIS2DW_ADDR;  
  is_lis2dw = 1;
  HAL_I2C_Master_Transmit(&hi2c1, ACC_ADD, LIS2DW_CTRL6, sizeof(LIS2DW_CTRL6), 10);
} 
else {
  Error_Handler();
}


HAL_TIM_Base_Start_IT(&htim2);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    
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
  * @brief I2C1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C1_Init(void)
{

  /* USER CODE BEGIN I2C1_Init 0 */

  /* USER CODE END I2C1_Init 0 */

  /* USER CODE BEGIN I2C1_Init 1 */

  /* USER CODE END I2C1_Init 1 */
  hi2c1.Instance = I2C1;
  hi2c1.Init.ClockSpeed = 100000;
  hi2c1.Init.DutyCycle = I2C_DUTYCYCLE_2;
  hi2c1.Init.OwnAddress1 = 0;
  hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c1.Init.OwnAddress2 = 0;
  hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C1_Init 2 */

  /* USER CODE END I2C1_Init 2 */

}

/**
  * @brief TIM2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM2_Init(void)
{

  /* USER CODE BEGIN TIM2_Init 0 */

  /* USER CODE END TIM2_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM2_Init 1 */

  /* USER CODE END TIM2_Init 1 */
  htim2.Instance = TIM2;
  htim2.Init.Prescaler = 8400-1;
  htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim2.Init.Period = 10000-1;
  htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim2) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim2, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim2, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM2_Init 2 */

  /* USER CODE END TIM2_Init 2 */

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
  * Enable DMA controller clock
  */
static void MX_DMA_Init(void)
{

  /* DMA controller clock enable */
  __HAL_RCC_DMA1_CLK_ENABLE();

  /* DMA interrupt init */
  /* DMA1_Stream0_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(DMA1_Stream0_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(DMA1_Stream0_IRQn);
  /* DMA1_Stream6_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(DMA1_Stream6_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(DMA1_Stream6_IRQn);
  /* DMA1_Stream7_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(DMA1_Stream7_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(DMA1_Stream7_IRQn);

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
  HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin : B1_Pin */
  GPIO_InitStruct.Pin = B1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(B1_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : LD2_Pin */
  GPIO_InitStruct.Pin = LD2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(LD2_GPIO_Port, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

/*.   utilizzando memread
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  if (htim->Instance == TIM2 && !i2c_busy) {
    i2c_busy = 1;
    uint16_t sub_addr = is_lis2dw ? OUT_X_L : (OUT_X_L | 0x80);   // 0x28 o 0xA8 (auto-increment)
   if( HAL_I2C_Mem_Read_DMA(&hi2c1, ACC_ADD, sub_addr, I2C_MEMADD_SIZE_8BIT, acc_raw, 6) != HAL_OK) {
      i2c_busy = 0;   // errore, sblocca il ciclo successivo
    }
  }

}

void HAL_I2C_MemRxCpltCallback(I2C_HandleTypeDef *hi2c)
{
  if (hi2c->Instance == I2C1) {
    float x, y, z;
    if (!is_lis2dw) {
      // LIS2DE: 0x28 riservato, 0x29 X, 0x2A ris., 0x2B Y, 0x2C ris., 0x2D Z
      // 8 bit in complemento a 2, ±2 g -> 2/128 g per LSB
      x = (int8_t)acc_raw[1] * (2.0f / 128.0f);
      y = (int8_t)acc_raw[3] * (2.0f / 128.0f);
      z = (int8_t)acc_raw[5] * (2.0f / 128.0f);
    } else {
      // LIS2DW: L e H per asse, 16 bit allineati a sinistra, ±2 g -> 2/32768 g per LSB
      x = (int16_t)(acc_raw[1] << 8 | acc_raw[0]) * (2.0f / 32768.0f);
      y = (int16_t)(acc_raw[3] << 8 | acc_raw[2]) * (2.0f / 32768.0f);
      z = (int16_t)(acc_raw[5] << 8 | acc_raw[4]) * (2.0f / 32768.0f);
    }
    int len = snprintf(uart_buf, sizeof(uart_buf),
                       "X: %+.2f g\r\nY: %+.2f g\r\nZ: %+.2f g\r\n\r\n", x, y, z);
    HAL_UART_Transmit_DMA(&huart2, (uint8_t*)uart_buf, len);   // un solo transmit DMA
    i2c_busy = 0;
  }
}

*/
//utilizzando transfer e receive
// 1: ogni secondo scrivo via DMA il subaddress da cui partire
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  if (htim->Instance == TIM2 && !i2c_busy) {
    i2c_busy = 1;
    // LIS2DE: auto-increment con MSB del subaddress = 1 -> 0xA8
    // LIS2DW: auto-increment già attivo di default (IF_ADD_INC in CTRL2) -> 0x28
    sub_addr = is_lis2dw ? OUT_X_L : (OUT_X_L | 0x80);    //or fisico bit per bit
    HAL_I2C_Master_Transmit_DMA(&hi2c1, ACC_ADD, &sub_addr, 1);
  }
}

// 2: scrittura finita, avvio lettura dei 6 byte
void HAL_I2C_MasterTxCpltCallback(I2C_HandleTypeDef *hi2c)
{
  if (hi2c->Instance == I2C1)
    HAL_I2C_Master_Receive_DMA(&hi2c1, ACC_ADD, acc_raw, 6);
}

// 3: lettura finita, conversione e invio UART via DMA
void HAL_I2C_MasterRxCpltCallback(I2C_HandleTypeDef *hi2c)
{
  if (hi2c->Instance == I2C1) {
    float x, y, z;
    if (!is_lis2dw) {
      // LIS2DE: 0x28 riservato, 0x29 X, 0x2A ris., 0x2B Y, 0x2C ris., 0x2D Z
      // 8 bit in complemento a 2, ±2 g -> 4/256 g per LSB
      x = (int8_t)acc_raw[1] * (4.0f / 256.0f);
      y = (int8_t)acc_raw[3] * (4.0f / 256.0f);
      z = (int8_t)acc_raw[5] * (4.0f / 256.0f);
    } else {
      // H and L bytes form a 16 bit word; 14 bit data left justified --> shift by 2
      // LSB = 0.244 mg at +-2 g
      int16_t rx = (int16_t)(acc_raw[1] << 8 | acc_raw[0]);
      int16_t ry = (int16_t)(acc_raw[3] << 8 | acc_raw[2]);
      int16_t rz = (int16_t)(acc_raw[5] << 8 | acc_raw[4]);
      x = (rx >> 2) * (4.0f / 16384.0f);
      y = (ry >> 2) * (4.0f / 16384.0f);
      z = (rz >> 2) * (4.0f / 16384.0f);
    }

    int len = snprintf(uart_buf, sizeof(uart_buf),
                       "X: %+.2f g\tY: %+.2f g\tZ: %+.2f g\r\n", x, y, z);
    HAL_UART_Transmit_DMA(&huart2, (uint8_t*)uart_buf, len);
    i2c_busy = 0;
  }
}

void HAL_I2C_ErrorCallback(I2C_HandleTypeDef *hi2c)
{
  if (hi2c->Instance == I2C1) i2c_busy = 0;   // sblocca il ciclo successivo
}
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
