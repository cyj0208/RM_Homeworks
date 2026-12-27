#include <Led_Task.h>
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"
#include "adc.h"
#include "dma.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"
extern osThreadId_t LEDTASKHandle;

void SlowLight(void)
{	
	HAL_GPIO_TogglePin(LED_GPIO_Port,LED_Pin);
	osDelay(500);
}

void AlwaysLight(void)
{
	HAL_GPIO_WritePin(LED_GPIO_Port,LED_Pin,GPIO_PIN_RESET);
	osDelay(1000);
}

void FastLight(void)
{
	HAL_GPIO_TogglePin(LED_GPIO_Port,LED_Pin);
	osDelay(100);
}

void AlarmLight(void)
{
	HAL_GPIO_TogglePin(LED_GPIO_Port, LED_Pin);
	osDelay(50);
}

void led_task(void *argument)
{
	while(1)
	{
		osMutexAcquire(cmdMutexHandle,osWaitForever);
		cmd led_cmd = g_cmd;
		osMutexRelease(cmdMutexHandle);
		switch(led_cmd.flag)
		{
			case 1:
				SlowLight();
				break;
			case 2:
				AlwaysLight();
				break;
			case 3:
				if(led_cmd.warn==1)
					AlarmLight();
				else
					FastLight();
				break;
		}
	}

}
