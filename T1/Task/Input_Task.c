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

//按键处理使用定时器中断消抖，在main.c中
//触发中断进入中断回调函数时可以进入到main.c中
void input_task(void *argument)
{
	while(1)
	{
		switch(flag)
		{
			case 2:
				HAL_ADC_Start(&hadc1);
				HAL_ADC_PollForConversion (&hadc1,10);
				HAL_ADC_Stop(&hadc1);
				value = HAL_ADC_GetValue(&hadc1);
				break;
		}
		osDelay(20);	
		
	}

}
