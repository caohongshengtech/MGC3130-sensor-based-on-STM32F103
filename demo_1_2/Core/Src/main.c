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
#include "i2c.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

extern void MCLR_set(void);
extern void DisableTouchDetection(void);
extern void DisableApproachDetection(void);
extern void DisableAirWheel(void);
extern void DisableGestures(void);
extern void EnableGestures(void);
extern void EnableDataOutput(void);
extern void LockDataOutput(void);
extern void EIO0_set(void);
extern int EIO0_output(void);
extern uint32_t ParseGestureInfo(const uint8_t* pbuf);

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
  MX_USART1_UART_Init();
  MX_I2C1_Init();
  /* USER CODE BEGIN 2 */
    EIO0_set();
    MCLR_set();
    DisableTouchDetection();
    DisableApproachDetection();
    DisableAirWheel();
    DisableGestures();
    EnableDataOutput();
    LockDataOutput();
    EnableGestures();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {



		 if (EIO0_output()==1)
		 {
			 uint8_t pbuf[26];
			 HAL_I2C_Master_Receive(&hi2c1, 0x85, pbuf, 26, HAL_MAX_DELAY);
			 //HAL_Delay(100);

			 switch (pbuf[10])
			 {
		     case 0x02:
		    	 //OLED_Clear();
		         HAL_UART_Transmit(&huart1, (uint8_t*)"Flick West->East\r\n", 19, 100);
		        // OLED_ShowString(6,3,"  West->East",16);

		         break;
		     case 0x03:
		    	 //OLED_Clear();
		         HAL_UART_Transmit(&huart1, (uint8_t*)"Flick East->West\r\n", 19, 100);
		        // OLED_ShowString(6,3,"  East->West",16);
		         break;
		     case 0x04:
		    	// OLED_Clear();
		         HAL_UART_Transmit(&huart1, (uint8_t*)"Flick South->North\r\n", 21, 100);
		        // OLED_ShowString(6,3,"  South->North",16);
		         break;
		     case 0x05:
		    	// OLED_Clear();
		         HAL_UART_Transmit(&huart1, (uint8_t*)"Flick North->South\r\n", 21, 100);
		        // OLED_ShowString(6,3,"  North->South",16);
		         break;
		     case 0x06:
		         HAL_UART_Transmit(&huart1, (uint8_t*)"Circle CW\r\n", 12, 100);
		         break;
		     case 0x07:
		         HAL_UART_Transmit(&huart1, (uint8_t*)"Circle CCW\r\n", 13, 100);
		         break;
		     case 0x40:
		         HAL_UART_Transmit(&huart1, (uint8_t*)"Hold\r\n", 7, 100);
		         break;
		     case 0x49:
		         HAL_UART_Transmit(&huart1, (uint8_t*)"Presence\r\n", 11, 100);
		         break;
		     default:
		    	 //OLED_Clear();

		         break;

			  }


			 HAL_GPIO_WritePin(GPIOA, GPIO_PIN_3, GPIO_PIN_SET);
			 //HAL_Delay(300);
			 EIO0_set();
		 }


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
