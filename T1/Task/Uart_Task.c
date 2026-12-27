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

uint8_t tx_buf[1];
extern uint16_t angle;
extern uint8_t rx_buf[3];
extern osThreadId_t UartTaskHandle;

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)//接收定长数据
{
	if(huart->Instance == USART1)
	{
		if(flag==3 && CRC08_Verify(rx_buf,3) && rx_buf[0]==0xA5)
		{
			angle = rx_buf[1];	
			
			tx_buf[0]=rx_buf[1];
					
			HAL_UART_Transmit(&huart1,tx_buf,1,HAL_MAX_DELAY);
		}		
		HAL_UART_Receive_DMA(&huart1,rx_buf,sizeof(rx_buf));
	}
}

void uart_task(void *argument)
{
	while(1)
	{
		osDelay(1000);
	}
}
