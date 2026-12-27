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
uint16_t target_angle;
uint16_t current_angle=90;//初始上电为中位,作为全局变量就可以时刻记得上次的位置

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
				target_angle = 90;
				break;
			case 2:
				target_angle = servo_cmd.pot_angle;
				break;
			case 3:
				if(servo_cmd.warn==1)
					target_angle = 90;
				else
					target_angle = servo_cmd.uart_angle;
				break;
		}

		//每个周期20ms最多走step角度
		//防止突变，需要记住上一次的角度值
		if(current_angle<target_angle)
		{
			if (target_angle - current_angle > servo_cmd.step)
				current_angle += servo_cmd.step;
			else
				current_angle = target_angle;	
		}
		else if(current_angle>target_angle)
		{
			if (current_angle - target_angle > servo_cmd.step)
				current_angle -= servo_cmd.step;
			else
				current_angle = target_angle;
		}
		duty = 50+current_angle*200/180;
		__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_3,duty);
        vTaskDelayUntil(&LasttimeWakeup,20); 
	}

}
