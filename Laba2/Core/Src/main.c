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
#include "simple_math.h"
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
static void MX_GPIO_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
int timeSample = 10; 		 			// ms timeSample = delay(10);
int ledBlinkingPeriod = 300; 			// ms
int periodBetweenOperations = 1000;		// ms

int constCountLedBlinkingPeriod = 0;         // ledBlinkingPeriod / timeSample
int countLedBlinkingPeriod = 0;     	     // ledBlinkingPeriod / timeSample
int constCountPeriodBetweenOperations = 0;   // periodBetweenOperations / timeSample
int countPeriodBetweenOperations = 0;        // periodBetweenOperations / timeSample

int coutLedBlinkingADD = 2;
int coutLedBlinkingSUB = 4;
int coutLedBlinkingMUL = 6;
int coutLedBlinkingDIV = 8;

uint16_t ledBlinkingStops = 0;

typedef enum {
ADD,
SUB,
MUL,
DIV
} MATH_OP;
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* USER CODE BEGIN 1 */
	constCountLedBlinkingPeriod = ledBlinkingPeriod / timeSample;
	constCountPeriodBetweenOperations = periodBetweenOperations / timeSample;

	countLedBlinkingPeriod = constCountLedBlinkingPeriod;
	countPeriodBetweenOperations = constCountPeriodBetweenOperations;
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
  /* USER CODE BEGIN 2 */
  MATH_OP math_op = ADD;
  int result = 0;
  int isExit = 0;
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
	  //HAL_Delay(timeSample);
	  HAL_Delay(10);
	  //<>
	  switch(math_op) {
	  case ADD:
	  result = add(30, 70);
	  if(ledBlinkingStops == 0){
		  ledBlinkingStops = LedBlinking(GPIOA, GPIO_PIN_6, &countLedBlinkingPeriod, constCountLedBlinkingPeriod, &coutLedBlinkingADD);
	  }else{
		  countPeriodBetweenOperations--;
		  if(countPeriodBetweenOperations == 0){
			  math_op = SUB;
			  countPeriodBetweenOperations = constCountPeriodBetweenOperations;
			  countLedBlinkingPeriod = constCountLedBlinkingPeriod;
			  ledBlinkingStops = 0;
			  coutLedBlinkingADD = 2;
		  }
	  }
	  break;
	  case SUB:
	  result = sub(4000, 260);
	  if(ledBlinkingStops == 0){
		  ledBlinkingStops = LedBlinking(GPIOA, GPIO_PIN_6, &countLedBlinkingPeriod, constCountLedBlinkingPeriod, &coutLedBlinkingSUB);
	  }else{
		  countPeriodBetweenOperations--;
		  if(countPeriodBetweenOperations == 0){
			  math_op = MUL;
			  countPeriodBetweenOperations = constCountPeriodBetweenOperations;
			  countLedBlinkingPeriod = constCountLedBlinkingPeriod;
			  ledBlinkingStops = 0;
			  coutLedBlinkingSUB = 4;
		  }
	  }
	  break;
	  case MUL:
	  result = mul(81, 9);
	  if(ledBlinkingStops == 0){
		  ledBlinkingStops = LedBlinking(GPIOA, GPIO_PIN_6, &countLedBlinkingPeriod, constCountLedBlinkingPeriod, &coutLedBlinkingMUL);
	  }else{
		  countPeriodBetweenOperations--;
		  if(countPeriodBetweenOperations == 0){
			  math_op = DIV;
			  countPeriodBetweenOperations = constCountPeriodBetweenOperations;
			  countLedBlinkingPeriod = constCountLedBlinkingPeriod;
			  ledBlinkingStops = 0;
			  coutLedBlinkingMUL = 6;
		  }
	  }
	  break;
	  case DIV:
	  result = div(10000, 25);
	  if(ledBlinkingStops == 0){
		  ledBlinkingStops = LedBlinking(GPIOA, GPIO_PIN_6, &countLedBlinkingPeriod, constCountLedBlinkingPeriod, &coutLedBlinkingDIV);
	  }else{
		  countPeriodBetweenOperations--;
		  if(countPeriodBetweenOperations == 0){
			  math_op = ADD;
			  countPeriodBetweenOperations = constCountPeriodBetweenOperations;
			  countLedBlinkingPeriod = constCountLedBlinkingPeriod;
			  ledBlinkingStops = 0;
			  coutLedBlinkingDIV = 8;
			  break;
		  	  }
	  	  }
	  }//
	  //<>
	  if (isExit) {
	  break;
	  }//
	  //<>
	  if(HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0)){
		  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_RESET);
	  }else{
		  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_SET);
	  }//
	  //<>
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
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOA_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6|GPIO_PIN_7, GPIO_PIN_RESET);

  /*Configure GPIO pin : PA0 */
  GPIO_InitStruct.Pin = GPIO_PIN_0;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : PA6 PA7 */
  GPIO_InitStruct.Pin = GPIO_PIN_6|GPIO_PIN_7;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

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

#ifdef  USE_FULL_ASSERT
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
