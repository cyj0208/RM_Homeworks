#include <Flash_Task.h>
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"
#include "can.h"
#include "spi.h"
#include "gpio.h"
extern osThreadId_t Flash_TaskHandle;
extern osMessageQueueId_t canQueueHandle;
uint8_t save_count =0 ;//记录存储的第几个数据0-4

float rx_buf;	// 获得从上板接收到的放入队列中的温度
uint8_t savedata(uint8_t pageProg[], uint8_t count) // 将数据放入闪存中，即write        //由于函数中有等待，不能放在中断里！！！！！
{								  // 因为串口优先级大于systick，HAL_GetTick的返回值一直不会改变，HAL_Delay就一直在死循环，所以会直接卡住，导致写不进去值
	uint8_t writeEnableCmd[] = {0x06};

	if(count==0)
	{
		// 1.写使能 P26

		HAL_GPIO_WritePin(CS_GPIO_Port, CS_Pin, GPIO_PIN_RESET); // 将片选拉低，选择

		HAL_SPI_Transmit(&hspi1, writeEnableCmd, 1, HAL_MAX_DELAY);

		HAL_GPIO_WritePin(CS_GPIO_Port, CS_Pin, GPIO_PIN_SET); // 将片选拉高，结束

		// 2.扇区擦除 P48
		uint8_t sectorEraseCmd[] = {0x20, 0x00, 0x00, 0x00}; // P12 一个64KB块里共有16个扇区 0x00 0x00 0x00 代表第一扇区地址0x000000，每个扇区相隔 0x001000
																 // 总共有8MB,共2048个扇区
		HAL_GPIO_WritePin(CS_GPIO_Port, CS_Pin, GPIO_PIN_RESET);

		HAL_SPI_Transmit(&hspi1, sectorEraseCmd, 4, HAL_MAX_DELAY);

		HAL_GPIO_WritePin(CS_GPIO_Port, CS_Pin, GPIO_PIN_SET);
		// 等待
		osDelay(500);
	}
	
	// 3.写使能
	HAL_GPIO_WritePin(CS_GPIO_Port, CS_Pin, GPIO_PIN_RESET); // 将片选拉低，选择

	HAL_SPI_Transmit(&hspi1, writeEnableCmd, 1, HAL_MAX_DELAY);

	HAL_GPIO_WritePin(CS_GPIO_Port, CS_Pin, GPIO_PIN_SET); // 将片选拉高，结束

	// 4.页编程 P45                  
	uint8_t pageProgCmd[4];
	// 起始地址是开头那格,1格1字节,不够就顺着编号+1接着写,一个float 4字节占4格
	uint32_t address = 4*count;          
	pageProgCmd[0] = 0x02;			 						 // 指令码
	// 24位要存入数据的地址
	pageProgCmd[1] = (address>>16)&0xFF;   //高八位       
	pageProgCmd[2] = (address>>8)&0xFF;	   //中八位
	pageProgCmd[3] = address&0xFF;		   //低八位
	HAL_GPIO_WritePin(CS_GPIO_Port, CS_Pin, GPIO_PIN_RESET); // 将片选拉低，选择

	HAL_SPI_Transmit(&hspi1, pageProgCmd, 4, HAL_MAX_DELAY);
	HAL_SPI_Transmit(&hspi1, pageProg, 4, HAL_MAX_DELAY);
	HAL_GPIO_WritePin(CS_GPIO_Port, CS_Pin, GPIO_PIN_SET); // 将片选拉高，结束

	// 等待
	osDelay(10);
	return 1;
}

void readdata(float read[],uint8_t count) // 从闪存中读取数据，即read
{
	uint8_t readDataCmd[4];		
	uint32_t address = 4 * count;
	readDataCmd[0] = 0x03; // 指令码 // P30
	// 24位要存入数据的地址
	readDataCmd[1] = (address >> 16) & 0xFF;				 // 高八位
	readDataCmd[2] = (address >> 8) & 0xFF;					 // 中八位
	readDataCmd[3] = address & 0xFF;						 // 低八位

	HAL_GPIO_WritePin(CS_GPIO_Port, CS_Pin, GPIO_PIN_RESET); // 将片选拉低，选择

	HAL_SPI_Transmit(&hspi1, readDataCmd, 4, HAL_MAX_DELAY);
	HAL_SPI_Receive(&hspi1, (uint8_t*)read, 4, HAL_MAX_DELAY); // 从flash里读取数据到read里

	HAL_GPIO_WritePin(CS_GPIO_Port, CS_Pin, GPIO_PIN_SET); // 将片选拉高，结束

}

void flash_Task(void *argument)
{
	
	while(1)
	{
		if(osMessageQueueGet(canQueueHandle,&rx_buf,0,20)==osOK) //存储
		{						
			if(savedata((uint8_t *)&rx_buf, save_count))
				save_count++;
			if (save_count == 5)
				save_count = 0;
		}		
		
	}
}
