#include <Input_Task.h>
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"
#include "adc.h"
#include "dma.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

volatile uint16_t value = 0;

extern osThreadId_t InputTaskHandle;

cmd g_cmd = {1,90,90,0,10,0};//初始化

void input_task(void *argument)
{
	while(1)
	{
		if(HAL_GPIO_ReadPin(KEY_GPIO_Port,KEY_Pin)==GPIO_PIN_RESET)
		{
			osDelay(20);
			if(HAL_GPIO_ReadPin(KEY_GPIO_Port,KEY_Pin)==GPIO_PIN_RESET)
			{
				//锁 使得只有此处能够读、改共享数据flag，别处不行，别处想读时，发现上锁了，就先阻塞（睡），等到此处放锁后才醒来读
				osMutexAcquire(cmdMutexHandle,osWaitForever);//上锁
				g_cmd.flag++;
				if(g_cmd.flag>3)g_cmd.flag=1;
				g_cmd.warn=0;
				g_cmd.lasttime=osKernelGetTickCount();
				osMutexRelease(cmdMutexHandle);//释放锁
				
				while(HAL_GPIO_ReadPin(KEY_GPIO_Port,KEY_Pin)==GPIO_PIN_RESET)
				{
					osDelay(10);//防止长按
				}
			}
		}
		
		osMutexAcquire(cmdMutexHandle,osWaitForever);
		int flag = g_cmd.flag;
		osMutexRelease(cmdMutexHandle);

		switch(flag)
		{
			case 2:
				HAL_ADC_Start(&hadc1);
				HAL_ADC_PollForConversion (&hadc1,10);
				value = HAL_ADC_GetValue(&hadc1);
				HAL_ADC_Stop(&hadc1);
				osMutexAcquire(cmdMutexHandle,osWaitForever);
				g_cmd.pot_angle = value * 180 / 4095.0;
				osMutexRelease(cmdMutexHandle);
				break;
		}
		osDelay(20);	
		
	}

}
