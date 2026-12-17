#include "W25Q64.h"
#include "string.h"
#include "stdio.h"
#include "usart.h"
void savedata(uint8_t pageProg[])//将数据放入闪存中，即write        //由于函数中有等待，不能放在中断里！！！！！
	{								 //因为串口优先级大于systick，HAL_GetTick的返回值一直不会改变，HAL_Delay就一直在死循环，所以会直接卡住，导致写不进去值
	//1.写使能 P26
	uint8_t writeEnableCmd[]={0x06};
	HAL_GPIO_WritePin (CS_GPIO_Port,CS_Pin,GPIO_PIN_RESET);//将片选拉低，选择
	
	HAL_SPI_Transmit(&hspi1,writeEnableCmd,1,HAL_MAX_DELAY);
	
	HAL_GPIO_WritePin (CS_GPIO_Port,CS_Pin,GPIO_PIN_SET);//将片选拉高，结束
	
	//2.扇区擦除 P48
	uint8_t sectorEraseCmd[]={0x20,0x00,0x00,0x00};//P12 一个64KB块里共有16个扇区 0x00 0x00 0x00 代表第一扇区地址0x000000，每个扇区相隔 0x001000
													   //总共有8MB,共2048个扇区
	HAL_GPIO_WritePin (CS_GPIO_Port,CS_Pin,GPIO_PIN_RESET);
	
	HAL_SPI_Transmit(&hspi1,sectorEraseCmd,4,HAL_MAX_DELAY);
	
	HAL_GPIO_WritePin (CS_GPIO_Port,CS_Pin,GPIO_PIN_SET);
	//等待
	HAL_Delay(100);
	//3.写使能
	HAL_GPIO_WritePin (CS_GPIO_Port,CS_Pin,GPIO_PIN_RESET);//将片选拉低，选择
	
	HAL_SPI_Transmit(&hspi1,writeEnableCmd,1,HAL_MAX_DELAY);
	
	HAL_GPIO_WritePin (CS_GPIO_Port,CS_Pin,GPIO_PIN_SET);//将片选拉高，结束
	
	//4.页编程 P45
	uint8_t pageProgCmd [5];
	pageProgCmd[0] = 0x02;//指令码
	pageProgCmd[1] =pageProgCmd[2]=pageProgCmd[3]=0x00;//24位要存入数据的地址

	HAL_GPIO_WritePin (CS_GPIO_Port,CS_Pin,GPIO_PIN_RESET);//将片选拉低，选择
	
	HAL_SPI_Transmit(&hspi1,pageProgCmd,4,HAL_MAX_DELAY);
	HAL_SPI_Transmit(&hspi1,pageProg,1,HAL_MAX_DELAY);
	HAL_GPIO_WritePin (CS_GPIO_Port,CS_Pin,GPIO_PIN_SET);//将片选拉高，结束
	
	//等待
	HAL_Delay (10);
}

void readdata(void) //从闪存中读取数据，即read
{
	uint8_t read[1]={0xAA};
	uint8_t readDataCmd[]={0x03,0x00,0x00,0x00};//P30
	HAL_GPIO_WritePin (CS_GPIO_Port,CS_Pin,GPIO_PIN_RESET);//将片选拉低，选择
	
	HAL_SPI_Transmit(&hspi1,readDataCmd,4,HAL_MAX_DELAY);
	HAL_SPI_Receive(&hspi1,read,1,HAL_MAX_DELAY);//从flash里读取数据到read里
	
	HAL_GPIO_WritePin (CS_GPIO_Port,CS_Pin,GPIO_PIN_SET);//将片选拉高，结束

	HAL_UART_Transmit(&huart1,read,1,HAL_MAX_DELAY);
}

