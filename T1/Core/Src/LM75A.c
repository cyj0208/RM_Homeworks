#include "LM75A.h"
//老大，数据手册好难看
#define LM75A_Address 0x90   //原7位为0x48 100 1000,左移一位，最后一位W：0，R：1

uint8_t i2c_check(uint8_t addr)//检查设备是否存在
{
if(HAL_I2C_IsDeviceReady(&hi2c1,(uint16_t)addr,3,100)==HAL_OK)//Trial:试验，最多可以3次；Timeout：每次最多等待时间
	return 1;
else return 0;
}

void LM75A_Init(void)
{
	HAL_Delay(100);
}

void LM75A_read(double* temp)//可以不需要传指针数据  P13 figure8  不过设置成只读不写就传0x00
{
	uint8_t send_buf =0x00;  //用于传输指针，说明只读温度寄存器 P8 table2
	uint8_t read_buf[2];//P9 温度寄存器只读两个字节；P14 figure11 先给MS高位传数据，再给LS低位传数据
	
	HAL_I2C_Master_Transmit(&hi2c1,LM75A_Address,&send_buf,1,HAL_MAX_DELAY);
	HAL_I2C_Master_Receive(&hi2c1,LM75A_Address,read_buf,2,HAL_MAX_DELAY);//当要读取时，HAL库自动会给地址+1
	
	uint16_t data = (((uint16_t)read_buf[0]<<8)+((uint16_t)read_buf[1]))>>5;//只取高11位，要丢掉低5位  P9 table6
	
	//P9：最高位代表正负
	//负数时 计算要使用补码：2ⁿ − |该负数|
	if(data>>10==1)data=data-2048;   //n为11，最高位为1为负数
	*temp=data*0.125;
	
}