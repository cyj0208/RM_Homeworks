#include <Uart_Task.h>
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"
#include "adc.h"
#include "dma.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"
#include "CRCs.h"
#include "string.h"
#include <stdio.h>

uint8_t tx_buf[1];
uint8_t rx_buf[3];

extern osThreadId_t UartTaskHandle;
extern osMessageQueueId_t UartQueueHandle;
extern osTimerId_t monitorTimerHandle;


//中断、回调只做搬运或设标志，控制计算放任务里 
void MonitorCallback(void *argument)
{
	osMutexAcquire(cmdMutexHandle,osWaitForever);
	if(g_cmd.flag==3 && g_cmd.warn ==0 &&(osKernelGetTickCount()-g_cmd.lasttime)>1000)
	{
		g_cmd.warn=1;
	}
	osMutexRelease(cmdMutexHandle);
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart) // 接收定长数据
{
	if(huart->Instance == USART1)
	{
		osMessageQueuePut(UartQueueHandle,rx_buf,0,0);	 //超时时间必须为0，在中断中阻塞不能等待，否则会被卡死在中断中
		HAL_UART_Receive_DMA(&huart1,rx_buf,sizeof(rx_buf));
	}
}

void uart_task(void *argument)
{
	osTimerStart(monitorTimerHandle, 100);//开启定时器，每100ms触发一次中断

	while(1)
	{
		uint8_t message[3];
		if(osMessageQueueGet(UartQueueHandle,message,0,osWaitForever)==osOK)//有数据传过来才有意义，永久等待，没数据时就睡
		{
			osMutexAcquire(cmdMutexHandle,osWaitForever);
			uint8_t flag = g_cmd.flag;
			osMutexRelease(cmdMutexHandle);
			//任意时刻都要能够发送step帧 ,不要求flag
			//发送step帧  0xAA step CRC值
			if(CRC08_Verify(message,3)!=1)continue;
			if (message[0] == 0xAA && message[1] > 0)
			{
				osMutexAcquire(cmdMutexHandle,osWaitForever);
				g_cmd.step = message[1];
				tx_buf[0] = message[1];
				osMutexRelease(cmdMutexHandle);
				HAL_UART_Transmit(&huart1,tx_buf,1,HAL_MAX_DELAY);
			}
			// 发送角度帧  0xA5 角度 CRC值
			
			if (flag == 3 && message[0] == 0xA5)
			{
				osMutexAcquire(cmdMutexHandle,osWaitForever);
				g_cmd.uart_angle = message[1];
				tx_buf[0] = message[1];
				g_cmd.lasttime=osKernelGetTickCount();
				g_cmd.warn=0;
				osMutexRelease(cmdMutexHandle);
				HAL_UART_Transmit(&huart1, tx_buf, 1, HAL_MAX_DELAY);
			}

			

		}
		
	}
}
