/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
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
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "FreeRTOS.h"
#include "cmsis_os2.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "tim.h"
#include "queue.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
typedef StaticTask_t osStaticThreadDef_t;
typedef StaticQueue_t osStaticMessageQDef_t;
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */
uint8_t Flag_ChangeColorHandle_u8 = 0;
uint32_t free_runcounter =0;
/* USER CODE END Variables */
/* Definitions for defaultTask */
osThreadId_t defaultTaskHandle;
const osThreadAttr_t defaultTask_attributes = {
  .name = "defaultTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for Tsk_Enable_LED */
osThreadId_t Tsk_Enable_LEDHandle;
uint32_t Tsk_Enable_LEDBuffer[ 128 ];
osStaticThreadDef_t Tsk_Enable_LEDControlBlock;
const osThreadAttr_t Tsk_Enable_LED_attributes = {
  .name = "Tsk_Enable_LED",
  .cb_mem = &Tsk_Enable_LEDControlBlock,
  .cb_size = sizeof(Tsk_Enable_LEDControlBlock),
  .stack_mem = &Tsk_Enable_LEDBuffer[0],
  .stack_size = sizeof(Tsk_Enable_LEDBuffer),
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for Flag_ChangeColor */
osMessageQueueId_t Flag_ChangeColorHandle;
uint8_t Flag_ChangeColorBuffer[ 1 * sizeof( uint16_t ) ];
osStaticMessageQDef_t Flag_ChangeColorControlBlock;
const osMessageQueueAttr_t Flag_ChangeColor_attributes = {
  .name = "Flag_ChangeColor",
  .cb_mem = &Flag_ChangeColorControlBlock,
  .cb_size = sizeof(Flag_ChangeColorControlBlock),
  .mq_mem = &Flag_ChangeColorBuffer,
  .mq_size = sizeof(Flag_ChangeColorBuffer)
};
/* Definitions for Flag_EnableLed */
osMessageQueueId_t Flag_EnableLedHandle;
uint8_t Flag_EnableLedBuffer[ 1 * sizeof( uint16_t ) ];
osStaticMessageQDef_t Flag_EnableLedControlBlock;
const osMessageQueueAttr_t Flag_EnableLed_attributes = {
  .name = "Flag_EnableLed",
  .cb_mem = &Flag_EnableLedControlBlock,
  .cb_size = sizeof(Flag_EnableLedControlBlock),
  .mq_mem = &Flag_EnableLedBuffer,
  .mq_size = sizeof(Flag_EnableLedBuffer)
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void StartDefaultTask(void *argument);
void StartTsk_Enable_LED(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* Create the queue(s) */
  /* creation of Flag_ChangeColor */
  Flag_ChangeColorHandle = osMessageQueueNew (1, sizeof(uint16_t), &Flag_ChangeColor_attributes);

  /* creation of Flag_EnableLed */
  Flag_EnableLedHandle = osMessageQueueNew (1, sizeof(uint16_t), &Flag_EnableLed_attributes);

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of defaultTask */
  defaultTaskHandle = osThreadNew(StartDefaultTask, NULL, &defaultTask_attributes);

  /* creation of Tsk_Enable_LED */
  Tsk_Enable_LEDHandle = osThreadNew(StartTsk_Enable_LED, NULL, &Tsk_Enable_LED_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_StartDefaultTask */
/**
  * @brief  Function implementing the defaultTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void *argument)
{
  /* USER CODE BEGIN StartDefaultTask */
 // uint32_t free_runcounter =0;
  /* Infinite loop */
  for(;;)
  {
    free_runcounter++;
    osDelay(1);
  }
  /* USER CODE END StartDefaultTask */
}

/* USER CODE BEGIN Header_StartTsk_Enable_LED */
/**
* @brief Function implementing the Tsk_Enable_LED thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartTsk_Enable_LED */
void StartTsk_Enable_LED(void *argument)
{
  /* USER CODE BEGIN StartTsk_Enable_LED */
  TickType_t last_wakeup_time = xTaskGetTickCount();
  const TickType_t frequency = pdMS_TO_TICKS(10);
  static  uint8_t Flag_Enable_Led_u8 = 0;
  static  uint32_t color_led = 0;
  UBaseType_t uxHighWaterMark;
  /* Inspect our own high water mark on entering the task. */
  uxHighWaterMark = uxTaskGetStackHighWaterMark( NULL );
  /* Infinite loop */
  for(;;)
  {
	  xQueueReceive(Flag_EnableLedHandle, &Flag_Enable_Led_u8, 5);
	  xQueueReceive(Flag_ChangeColorHandle, &Flag_ChangeColorHandle_u8, 5);

      if ( 0 == Flag_Enable_Led_u8)
      {
    	  color_led = 0;
      }
      else
      {
    	  color_led = WS2812_Colors[Flag_ChangeColorHandle_u8];
      }


    WS2812_SetColor(color_led);
    WS2812_Send(&htim4, TIM_CHANNEL_2);
	vTaskDelayUntil(&last_wakeup_time,frequency);
    uxHighWaterMark = uxTaskGetStackHighWaterMark( NULL );

  }
  /* USER CODE END StartTsk_Enable_LED */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */
void HAL_GPIO_EXTI_Rising_Callback(uint16_t GPIO_Pin)
{
  static uint8_t Flag_EnableLed_u8 = 0;
  static uint8_t Flag_ChangeColor_u8 = 0;
  switch (GPIO_Pin)
  {
    case BT_ENABLE_LED_Pin:
        Flag_EnableLed_u8 = Flag_EnableLed_u8 ^ 0x01;
        xQueueSendFromISR(Flag_EnableLedHandle, &Flag_EnableLed_u8, pdFALSE);
    break;
    case BT_CHANGECOLOR_LED_Pin:
        Flag_ChangeColor_u8 ++;
        if(Flag_ChangeColor_u8 >99)
        {
        	Flag_ChangeColor_u8 = 0;
        }
        xQueueSendFromISR(Flag_ChangeColorHandle, &Flag_ChangeColor_u8, pdFALSE);
    break;
    default:
    break;
  }
}
/* USER CODE END Application */

