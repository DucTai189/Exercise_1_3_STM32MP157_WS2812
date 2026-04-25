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
#include "dma.h"
#include "ipcc.h"
#include "openamp.h"
#include "tim.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "math.h"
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
void PeriphCommonClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

uint32_t WS2812_Colors[100] = {
	    // 0-19: Your original colors
	    0xFF0000, // 0: Red
	    0xFF8000, // 1: Orange
	    0xFFFF00, // 2: Yellow
	    0x80FF00, // 3: Lime Green
	    0x00FF00, // 4: Pure Green
	    0x00FF80, // 5: Mint / Spring Green
	    0x00FFFF, // 6: Cyan
	    0x0080FF, // 7: Sky Blue
	    0x0000FF, // 8: Pure Blue
	    0x8000FF, // 9: Purple
	    0xFF00FF, // 10: Magenta
	    0xFF0080, // 11: Pink
	    0xFFFFFF, // 12: Pure White
	    0xFFC878, // 13: Warm White
	    0xFFD700, // 14: Gold
	    0x008080, // 15: Teal
	    0x000080, // 16: Navy Blue
	    0x800000, // 17: Maroon / Dim Red
	    0x808000, // 18: Olive
	    0x4B0082, // 19: Indigo

	    // 20-29: More Reds & Oranges
	    0xFF2000, // 20: Vermilion
	    0xFF4000, // 21: Orange-Red
	    0xFF6000, // 22: Bright Orange-Red
	    0xFF9000, // 23: Dark Orange
	    0xFFA000, // 24: Golden Orange
	    0xFFB000, // 25: Honey Orange
	    0xFFC800, // 26: Deep Yellow-Orange
	    0xFFE000, // 27: Golden Yellow
	    0xEFFF00, // 28: Lemon Yellow
	    0xDFFF00, // 29: Chartreuse

	    // 30-39: More Greens
	    0xCFFF00, // 30: Lime
	    0xBFFF00, // 31: Bright Lime
	    0xAFFF00, // 32: Green-Yellow
	    0x9FFF00, // 33: Olive Yellow
	    0x70FF00, // 34: Spring Green
	    0x60FF00, // 35: Bright Green
	    0x50FF00, // 36: Neon Green
	    0x40FF00, // 37: Pure Lime
	    0x30FF00, // 38: Light Green
	    0x20FF00, // 39: Soft Green

	    // 40-49: More Cyan & Blues
	    0x10FF00, // 40: Pale Green
	    0x00FF20, // 41: Emerald
	    0x00FF40, // 42: Mint
	    0x00FF60, // 43: Seafoam
	    0x00FFA0, // 44: Light Teal
	    0x00FFC0, // 45: Pale Cyan
	    0x00FFE0, // 46: Ice Blue
	    0x00E0FF, // 47: Light Sky Blue
	    0x00C0FF, // 48: Sky Blue
	    0x00A0FF, // 49: Deep Sky Blue

	    // 50-59: More Blues & Purples
	    0x0060FF, // 50: Bright Blue
	    0x0040FF, // 51: Royal Blue
	    0x0020FF, // 52: Medium Blue
	    0x1000FF, // 53: Ultramarine
	    0x2000FF, // 54: Deep Blue
	    0x3000FF, // 55: Dark Blue
	    0x4000FF, // 56: Blue-Purple
	    0x5000FF, // 57: Purple-Blue
	    0x6000FF, // 58: Deep Purple
	    0x7000FF, // 59: Purple

	    // 60-69: More Purples & Magentas
	    0x9000FF, // 60: Violet
	    0xA000FF, // 61: Bright Purple
	    0xB000FF, // 62: Magenta-Purple
	    0xC000FF, // 63: Light Purple
	    0xD000FF, // 64: Orchid
	    0xE000FF, // 65: Heliotrope
	    0xF000FF, // 66: Electric Purple
	    0xFF00E0, // 67: Deep Pink
	    0xFF00C0, // 68: Hot Pink
	    0xFF00A0, // 69: Bright Pink

	    // 70-79: More Pinks
	    0xFF0060, // 70: Light Pink
	    0xFF0040, // 71: Soft Pink
	    0xFF0020, // 72: Pale Pink
	    0xFF0010, // 73: Rose
	    0xFF2000, // 74: Red-Orange Pink
	    0xFF4080, // 75: Coral Pink
	    0xFF6090, // 76: Salmon Pink
	    0xFF80A0, // 77: Light Salmon
	    0xFFA0B0, // 78: Baby Pink
	    0xFFC0D0, // 79: Pastel Pink

	    // 80-89: Pastels & Soft Colors
	    0xFFE0C0, // 80: Warm White
	    0xFFD8B0, // 81: Soft Warm White
	    0xFFC8A0, // 82: Candle Light
	    0xFFF0D0, // 83: Cream
	    0xFFF5E0, // 84: Ivory
	    0xFFFAF0, // 85: Floral White
	    0xFFFFF0, // 86: Honeydew
	    0xF0FFF0, // 87: Mint Cream
	    0xF5FFFA, // 88: Mint White
	    0xE0FFFF, // 89: Light Cyan

	    // 90-99: Special / Muted Colors
	    0xF0FFFF, // 90: Azure
	    0xF0F8FF, // 91: Alice Blue
	    0xE6E6FA, // 92: Lavender
	    0xD8BFD8, // 93: Thistle
	    0x006060, // 94: Dark Teal
	    0x004040, // 95: Deep Teal
	    0x600000, // 96: Dark Red
	    0x606000, // 97: Dark Olive
	    0x000060, // 98: Deep Navy
	    0x2E0854  // 99: Deep Purple
};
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

  if(IS_ENGINEERING_BOOT_MODE())
  {
    /* Configure the system clock */
    SystemClock_Config();
  }

  if(IS_ENGINEERING_BOOT_MODE())
  {
    /* Configure the peripherals common clocks */
    PeriphCommonClock_Config();
  }
  else
  {
    /* IPCC initialisation */
    MX_IPCC_Init();
    /* OpenAmp initialisation ---------------------------------*/
    MX_OPENAMP_Init(RPMSG_REMOTE, NULL);
  }

  /* USER CODE BEGIN SysInit */
  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_TIM4_Init();
  /* USER CODE BEGIN 2 */

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */

  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
	  for(uint8_t index =0; index <100; index++)
	  {
		  WS2812_SetColor(WS2812_Colors[index]);
		  WS2812_Send(&htim4, TIM_CHANNEL_2);
		  HAL_Delay(1000);
	  }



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
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_CSI|RCC_OSCILLATORTYPE_HSI
                              |RCC_OSCILLATORTYPE_LSI|RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSIDivValue = RCC_HSI_DIV1;
  RCC_OscInitStruct.LSIState = RCC_LSI_ON;
  RCC_OscInitStruct.CSIState = RCC_CSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  RCC_OscInitStruct.PLL2.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL2.PLLSource = RCC_PLL12SOURCE_HSI;
  RCC_OscInitStruct.PLL2.PLLM = 4;
  RCC_OscInitStruct.PLL2.PLLN = 25;
  RCC_OscInitStruct.PLL2.PLLP = 2;
  RCC_OscInitStruct.PLL2.PLLQ = 1;
  RCC_OscInitStruct.PLL2.PLLR = 1;
  RCC_OscInitStruct.PLL2.PLLFRACV = 0;
  RCC_OscInitStruct.PLL2.PLLMODE = RCC_PLL_INTEGER;
  RCC_OscInitStruct.PLL3.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL3.PLLSource = RCC_PLL3SOURCE_HSE;
  RCC_OscInitStruct.PLL3.PLLM = 2;
  RCC_OscInitStruct.PLL3.PLLN = 40;
  RCC_OscInitStruct.PLL3.PLLP = 15;
  RCC_OscInitStruct.PLL3.PLLQ = 3;
  RCC_OscInitStruct.PLL3.PLLR = 37;
  RCC_OscInitStruct.PLL3.PLLRGE = RCC_PLL3IFRANGE_1;
  RCC_OscInitStruct.PLL3.PLLFRACV = 0;
  RCC_OscInitStruct.PLL3.PLLMODE = RCC_PLL_INTEGER;
  RCC_OscInitStruct.PLL4.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL4.PLLSource = RCC_PLL4SOURCE_HSI;
  RCC_OscInitStruct.PLL4.PLLM = 4;
  RCC_OscInitStruct.PLL4.PLLN = 26;
  RCC_OscInitStruct.PLL4.PLLP = 4;
  RCC_OscInitStruct.PLL4.PLLQ = 5;
  RCC_OscInitStruct.PLL4.PLLR = 16;
  RCC_OscInitStruct.PLL4.PLLRGE = RCC_PLL4IFRANGE_1;
  RCC_OscInitStruct.PLL4.PLLFRACV = 0;
  RCC_OscInitStruct.PLL4.PLLMODE = RCC_PLL_INTEGER;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** RCC Clock Config
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_ACLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2
                              |RCC_CLOCKTYPE_PCLK3|RCC_CLOCKTYPE_PCLK4
                              |RCC_CLOCKTYPE_PCLK5;
  RCC_ClkInitStruct.AXISSInit.AXI_Clock = RCC_AXISSOURCE_PLL2;
  RCC_ClkInitStruct.AXISSInit.AXI_Div = RCC_AXI_DIV1;
  RCC_ClkInitStruct.MCUInit.MCU_Clock = RCC_MCUSSOURCE_PLL3;
  RCC_ClkInitStruct.MCUInit.MCU_Div = RCC_MCU_DIV1;
  RCC_ClkInitStruct.APB4_Div = RCC_APB4_DIV2;
  RCC_ClkInitStruct.APB5_Div = RCC_APB5_DIV4;
  RCC_ClkInitStruct.APB1_Div = RCC_APB1_DIV1;
  RCC_ClkInitStruct.APB2_Div = RCC_APB2_DIV2;
  RCC_ClkInitStruct.APB3_Div = RCC_APB3_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Set the HSE division factor for RTC clock
  */
  __HAL_RCC_RTC_HSEDIV(24);
}

/**
  * @brief Peripherals Common Clock Configuration
  * @retval None
  */
void PeriphCommonClock_Config(void)
{
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};

  /** Initializes the common periph clock
  */
  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_CKPER;
  PeriphClkInit.CkperClockSelection = RCC_CKPERCLKSOURCE_HSI;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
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
