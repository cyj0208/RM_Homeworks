#include <Uart_Task.h>
#include "main.h"
#include "cmsis_os.h"
#include "can.h"
#include "dma.h"
#include "i2c.h"
#include "usart.h"
#include "gpio.h"
#include "FreeRTOS.h"
#include "task.h"
#include <Temp_Task.h>
#include "stdio.h"
#include "string.h"
extern osThreadId_t Uart_TaskHandle;
extern osMessageQueueId_t UartQueueHandle;

char message[32];

void uart_Task(void *argument)//mode3/page6
{
    while(1)
    {
        int len;
        float temp;
        if (osMessageQueueGet(UartQueueHandle, &temp, 0, osWaitForever) == osOK) // 有数据传过来才有意义，永久等待，没数据时就睡
        {
            sprintf(message,"温度：%.1f ℃ \r\n",temp);//返回的是字符长度
            len = strlen(message);
            HAL_UART_Transmit(&huart1,(uint8_t*)message,len,50);
        }
        osDelay(0);//队列自己就在等待，且已经是1s发送一次数据
    }
    
}
