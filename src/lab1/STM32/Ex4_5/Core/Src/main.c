/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
typedef enum {
    ST_NS_RED_EW_GREEN = 0,
    ST_NS_RED_EW_YELLOW,
    ST_NS_GREEN_EW_RED,
    ST_NS_YELLOW_EW_RED
} TrafficState_t;
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define N_RED_Pin       GPIO_PIN_14 // D11 (terminal 11)
#define N_YELLOW_Pin    GPIO_PIN_15 // D12 (terminal 12)
#define N_GREEN_Pin     GPIO_PIN_4  // D1  (terminal 1)

#define S_RED_Pin       GPIO_PIN_10 // D7  (terminal 7)
#define S_YELLOW_Pin    GPIO_PIN_9  // D6  (terminal 6)
#define S_GREEN_Pin     GPIO_PIN_8  // D5  (terminal 5)

/* Truc Dong - Tay */
#define E_RED_Pin       GPIO_PIN_5  // D2  (terminal 2)
#define E_YELLOW_Pin    GPIO_PIN_6  // D3  (terminal 3)
#define E_GREEN_Pin     GPIO_PIN_7  // D4  (terminal 4)

#define W_RED_Pin       GPIO_PIN_13 // D10 (terminal 10)
#define W_YELLOW_Pin    GPIO_PIN_12 // D9  (terminal 9)
#define W_GREEN_Pin     GPIO_PIN_11 // D8  (terminal 8)

#define LED_ON          GPIO_PIN_SET
#define LED_OFF         GPIO_PIN_RESET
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
const uint8_t segment_code[10] = {
    0x40, // 0: a,b,c,d,e,f on (g off)
    0x79, // 1: b,c on
    0x24, // 2: a,b,d,e,g on
    0x30, // 3: a,b,c,d,g on
    0x19, // 4: b,c,f,g on
    0x12, // 5: a,c,d,f,g on
    0x02, // 6: a,c,d,e,f,g on
    0x78, // 7: a,b,c on
    0x00, // 8: a,b,c,d,e,f,g on
    0x10  // 9: a,b,c,d,f,g on
};

void display7SEG(int num) {
    if (num < 0 || num > 9) return;

    uint8_t code = segment_code[num];

    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0, (code & (1 << 0)) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, (code & (1 << 1)) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_2, (code & (1 << 2)) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_3, (code & (1 << 3)) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_4, (code & (1 << 4)) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_5, (code & (1 << 5)) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, (code & (1 << 6)) ? GPIO_PIN_SET : GPIO_PIN_RESET);
}
void setTrafficLight(uint8_t ns_r, uint8_t ns_y, uint8_t ns_g,uint8_t ew_r, uint8_t ew_y, uint8_t ew_g) {

    HAL_GPIO_WritePin(GPIOA, N_RED_Pin | S_RED_Pin,       ns_r ? LED_ON : LED_OFF);
    HAL_GPIO_WritePin(GPIOA, N_YELLOW_Pin | S_YELLOW_Pin, ns_y ? LED_ON : LED_OFF);
    HAL_GPIO_WritePin(GPIOA, N_GREEN_Pin | S_GREEN_Pin,   ns_g ? LED_ON : LED_OFF);

    HAL_GPIO_WritePin(GPIOA, E_RED_Pin | W_RED_Pin,       ew_r ? LED_ON : LED_OFF);
    HAL_GPIO_WritePin(GPIOA, E_YELLOW_Pin | W_YELLOW_Pin, ew_y ? LED_ON : LED_OFF);
    HAL_GPIO_WritePin(GPIOA, E_GREEN_Pin | W_GREEN_Pin,   ew_g ? LED_ON : LED_OFF);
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
  /* USER CODE BEGIN 2 */
  TrafficState_t state = ST_NS_RED_EW_GREEN;
  int ns_count = 5;
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
    while (1)
    {
        switch (state) {
            case ST_NS_RED_EW_GREEN:
                setTrafficLight(1, 0, 0,  0, 0, 1);
                break;
            case ST_NS_RED_EW_YELLOW:
                setTrafficLight(1, 0, 0,  0, 1, 0);
                break;
            case ST_NS_GREEN_EW_RED:
                setTrafficLight(0, 0, 1,  1, 0, 0);
                break;
            case ST_NS_YELLOW_EW_RED:
                setTrafficLight(0, 1, 0,  1, 0, 0);
                break;
        }

        display7SEG(ns_count);
        HAL_Delay(1000);

        ns_count--;
        switch (state) {
            case ST_NS_RED_EW_GREEN:
                if (ns_count == 2) {
                    state = ST_NS_RED_EW_YELLOW;
                }
                break;
            case ST_NS_RED_EW_YELLOW:
                if (ns_count == 0) {
                    state = ST_NS_GREEN_EW_RED;
                    ns_count = 3;
                }
                break;
            case ST_NS_GREEN_EW_RED:
                if (ns_count == 0) {
                    state = ST_NS_YELLOW_EW_RED;
                    ns_count = 2;
                }
                break;
            case ST_NS_YELLOW_EW_RED:
                if (ns_count == 0) {
                    state = ST_NS_RED_EW_GREEN;
                    ns_count = 5;
                }
                break;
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

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
