#include <Key_Task.h>
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"
#include "can.h"
#include "dma.h"
#include "i2c.h"
#include "usart.h"
#include "gpio.h"


extern osThreadId_t Key_TaskHandle;
extern osMessageQueueId_t KeyQueueHandle;
uint8_t key=0;
void key_Task(void *argument)
{
    
    while(1)
    {
        if (HAL_GPIO_ReadPin(KEY1_GPIO_Port, KEY1_Pin) == GPIO_PIN_RESET)
        {
            osDelay(20);
            if (HAL_GPIO_ReadPin(KEY1_GPIO_Port, KEY1_Pin) == GPIO_PIN_RESET)
            {
                key=1;
                osMessageQueuePut(KeyQueueHandle,&key,0,osWaitForever);
                while (HAL_GPIO_ReadPin(KEY1_GPIO_Port, KEY1_Pin) == GPIO_PIN_RESET)
                {
                    osDelay(10);
                }
            }
        }
        else if (HAL_GPIO_ReadPin(KEY2_GPIO_Port, KEY2_Pin) == GPIO_PIN_RESET)
        {
            osDelay(20);
            if (HAL_GPIO_ReadPin(KEY2_GPIO_Port, KEY2_Pin) == GPIO_PIN_RESET)
            {
                key=2;
                osMessageQueuePut(KeyQueueHandle, &key, 0, osWaitForever);
                while (HAL_GPIO_ReadPin(KEY2_GPIO_Port, KEY2_Pin) == GPIO_PIN_RESET)
                {
                    osDelay(10);
                }
            }
        }
        else if (HAL_GPIO_ReadPin(KEY3_GPIO_Port, KEY3_Pin) == GPIO_PIN_RESET)
        {
            osDelay(20);
            if (HAL_GPIO_ReadPin(KEY3_GPIO_Port, KEY3_Pin) == GPIO_PIN_RESET)
            {
                key=3;
                osMessageQueuePut(KeyQueueHandle, &key, 0, osWaitForever);
                while (HAL_GPIO_ReadPin(KEY3_GPIO_Port, KEY3_Pin) == GPIO_PIN_RESET)
                {
                    osDelay(10);
                }
            }
        }
        
        osDelay(20);
    }

}
