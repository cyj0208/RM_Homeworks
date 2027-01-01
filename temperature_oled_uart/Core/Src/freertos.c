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
#include "cmsis_os.h"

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
/* USER CODE BEGIN Variables */

/* USER CODE END Variables */
/* Definitions for Key_Task */
osThreadId_t Key_TaskHandle;
const osThreadAttr_t Key_Task_attributes = {
  .name = "Key_Task",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityAboveNormal,
};
/* Definitions for Oled_Task */
osThreadId_t Oled_TaskHandle;
const osThreadAttr_t Oled_Task_attributes = {
  .name = "Oled_Task",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityBelowNormal,
};
/* Definitions for Can_Task */
osThreadId_t Can_TaskHandle;
const osThreadAttr_t Can_Task_attributes = {
  .name = "Can_Task",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityRealtime,
};
/* Definitions for Temp_Task */
osThreadId_t Temp_TaskHandle;
const osThreadAttr_t Temp_Task_attributes = {
  .name = "Temp_Task",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal1,
};
/* Definitions for Uart_Task */
osThreadId_t Uart_TaskHandle;
const osThreadAttr_t Uart_Task_attributes = {
  .name = "Uart_Task",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for UartQueue */
osMessageQueueId_t UartQueueHandle;
const osMessageQueueAttr_t UartQueue_attributes = {
  .name = "UartQueue"
};
/* Definitions for KeyQueue */
osMessageQueueId_t KeyQueueHandle;
const osMessageQueueAttr_t KeyQueue_attributes = {
  .name = "KeyQueue"
};
/* Definitions for CanQueue */
osMessageQueueId_t CanQueueHandle;
const osMessageQueueAttr_t CanQueue_attributes = {
  .name = "CanQueue"
};
/* Definitions for dataMutex */
osMutexId_t dataMutexHandle;
const osMutexAttr_t dataMutex_attributes = {
  .name = "dataMutex"
};
/* Definitions for i2cMutex */
osMutexId_t i2cMutexHandle;
const osMutexAttr_t i2cMutex_attributes = {
  .name = "i2cMutex"
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void key_Task(void *argument);
void oled_Task(void *argument);
void can_Task(void *argument);
void temp_Task(void *argument);
void uart_Task(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */
  /* Create the mutex(es) */
  /* creation of dataMutex */
  dataMutexHandle = osMutexNew(&dataMutex_attributes);

  /* creation of i2cMutex */
  i2cMutexHandle = osMutexNew(&i2cMutex_attributes);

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
  /* creation of UartQueue */
  UartQueueHandle = osMessageQueueNew (10, 4, &UartQueue_attributes);

  /* creation of KeyQueue */
  KeyQueueHandle = osMessageQueueNew (4, sizeof(uint8_t), &KeyQueue_attributes);

  /* creation of CanQueue */
  CanQueueHandle = osMessageQueueNew (10, sizeof(float), &CanQueue_attributes);

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of Key_Task */
  Key_TaskHandle = osThreadNew(key_Task, NULL, &Key_Task_attributes);

  /* creation of Oled_Task */
  Oled_TaskHandle = osThreadNew(oled_Task, NULL, &Oled_Task_attributes);

  /* creation of Can_Task */
  Can_TaskHandle = osThreadNew(can_Task, NULL, &Can_Task_attributes);

  /* creation of Temp_Task */
  Temp_TaskHandle = osThreadNew(temp_Task, NULL, &Temp_Task_attributes);

  /* creation of Uart_Task */
  Uart_TaskHandle = osThreadNew(uart_Task, NULL, &Uart_Task_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_key_Task */
/**
  * @brief  Function implementing the Key_Task thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_key_Task */
__weak void key_Task(void *argument)
{
  /* USER CODE BEGIN key_Task */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END key_Task */
}

/* USER CODE BEGIN Header_oled_Task */
/**
* @brief Function implementing the Oled_Task02 thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_oled_Task */
__weak void oled_Task(void *argument)
{
  /* USER CODE BEGIN oled_Task */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END oled_Task */
}

/* USER CODE BEGIN Header_can_Task */
/**
* @brief Function implementing the Can_Task thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_can_Task */
__weak void can_Task(void *argument)
{
  /* USER CODE BEGIN can_Task */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END can_Task */
}

/* USER CODE BEGIN Header_temp_Task */
/**
* @brief Function implementing the Temp_Task thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_temp_Task */
__weak void temp_Task(void *argument)
{
  /* USER CODE BEGIN temp_Task */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END temp_Task */
}

/* USER CODE BEGIN Header_uart_Task */
/**
* @brief Function implementing the Uart_Task thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_uart_Task */
__weak void uart_Task(void *argument)
{
  /* USER CODE BEGIN uart_Task */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END uart_Task */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */

