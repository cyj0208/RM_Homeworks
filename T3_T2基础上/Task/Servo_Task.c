#include <Servo_Task.h>
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"
#include "adc.h"
#include "dma.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"
extern osThreadId_t ServoTaskHandle;
uint16_t duty =0;

void servo_task(void *argument)
{
	//  循环外面的代码只会执行一次，除非任务delete后又调用了create
	TickType_t LasttimeWakeup = osKernelGetTickCount();   //记下起始时刻
	while(1)
	{
		osMutexAcquire(cmdMutexHandle,osWaitForever);
		cmd servo_cmd = g_cmd;
		osMutexRelease(cmdMutexHandle);
				
		switch(servo_cmd.flag)
		{
			case 1:
				__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_3,150); 
				break;
			case 2:
				duty = 50+200*servo_cmd.pot_angle/180.0;
				__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_3,duty); 
				break;
			case 3:
				if(servo_cmd.warn==1)
					__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_3,150);
				else
				{
					duty = 50 + servo_cmd.uart_angle * 200 / 180.0;
					__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, duty);
				}
				break;
		}
        vTaskDelayUntil(&LasttimeWakeup,20); 
	}

}
