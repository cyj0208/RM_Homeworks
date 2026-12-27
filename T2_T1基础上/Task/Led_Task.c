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

//测试时注意是否切换时会卡，会卡的话就用计数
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

void led_task(void *argument)
{
	while(1)
	{
		osMutexAcquire(cmdMutexHandle,osWaitForever);
		uint8_t flag = g_cmd.flag;
		osMutexRelease(cmdMutexHandle);
		switch(flag)
		{
			case 1:
				SlowLight();
				break;
			case 2:
				AlwaysLight();
				break;
			case 3:
				FastLight();
				break;
		}
	}

}
