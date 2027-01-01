#include <Temp_Task.h>
#include "main.h"
#include "cmsis_os.h"
#include "can.h"
#include "dma.h"
#include "i2c.h"
#include "usart.h"
#include "gpio.h"
#include "FreeRTOS.h"
#include "task.h"
#include <Key_Task.h>
#include <Oled_Task.h>

extern osThreadId_t Temp_TaskHandle;
extern osMutexId_t dataMutexHandle;
extern osMessageQueueId_t UartQueueHandle;
extern osMutexId_t i2cMutexHandle;
_Bool run;

data g_data={0,0,0,0,1,0};
#define LM75A_Address 0x90   //原7位为0x48 100 1000,左移一位，最后一位W：0，R：1

uint8_t i2c_check(uint8_t addr)//检查设备是否存在
{
	if(HAL_I2C_IsDeviceReady(&hi2c1,(uint16_t)addr,3,100)==HAL_OK)//Trial:试验，最多可以3次；Timeout：每次最多等待时间
	return 1;
else return 0;
}

void LM75A_read(float* temp)//可以不需要传指针数据  P13 figure8  不过设置成只读不写就传0x00
{
	uint8_t send_buf =0x00;  //用于传输指针，说明只读温度寄存器 P8 table2
	uint8_t read_buf[2];//P9 温度寄存器只读两个字节；P14 figure11 先给MS高位传数据buf[1]，再给LS低位传数据buf[2]

	osMutexAcquire(i2cMutexHandle,osWaitForever);
	HAL_I2C_Master_Transmit(&hi2c1,LM75A_Address,&send_buf,1,HAL_MAX_DELAY);
	HAL_I2C_Master_Receive(&hi2c1,LM75A_Address,read_buf,2,HAL_MAX_DELAY);//当要读取时，HAL库自动会给地址+1
	osMutexRelease(i2cMutexHandle);
	
	uint16_t data = (((uint16_t)read_buf[0]<<8)+((uint16_t)read_buf[1]))>>5;//只取高11位，要丢掉低5位  P9 table6
	
	//P9：最高位代表正负
	//负数时 计算要使用补码：2ⁿ − |该负数|
	if(data>>10==1)data=data-2048;   //n为11，最高位为1为负数
	*temp=data*0.125;
	
}

void temp_Task(void *argument)
{
	
	while(1)
	{
		osMutexAcquire(dataMutexHandle, osWaitForever);
		run = g_data.run;
		osMutexRelease(dataMutexHandle);
		if(run)
		{
			osMutexAcquire(dataMutexHandle, osWaitForever);
			LM75A_read(&g_data.temp);
			g_data.i++;
			if(g_data.i>1000)g_data.i=1;
			osMutexRelease(dataMutexHandle);
			
		}
		osDelay(1000);
	}
	
}
