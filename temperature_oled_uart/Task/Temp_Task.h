#ifndef __Temp_Task_H__
#define __Temp_Task_H__
#include "main.h"

typedef struct
{
    float temp;		//读取的温度
	int i;			//mode1读取温度的次数
    uint8_t count;//记录已经接收到多少个数据
    float save_temp[5]; //存储flash发来的5个数据
    _Bool run; //控制mode1的停止和重启，但是初始要设为1，否则有时候存入数据会存0
    _Bool can_send; //判断是否要发送数据
}data;

extern data g_data;
#endif 
