#include <Oled_Task.h>
#include "main.h"
#include "cmsis_os.h"
#include "can.h"
#include "dma.h"
#include "i2c.h"
#include "usart.h"
#include "gpio.h"
#include "FreeRTOS.h"
#include "task.h"
#include <oled.h>
#include <font.h>
#include "string.h"
#include "stdio.h"
#include <Temp_Task.h>

extern osThreadId_t Oled_TaskHandle;
extern osMessageQueueId_t KeyQueueHandle;
extern osMutexId_t dataMutexHandle;
extern osMessageQueueId_t UartQueueHandle;

uint8_t count;
_Bool can_recv;
void main_menu(uint8_t cursor)
{
    OLED_NewFrame();
    OLED_PrintString(0, 0, cursor == 1 ? ">1.显示实时温度" : "1.显示实时温度", &font12x12, OLED_COLOR_NORMAL);
    OLED_PrintString(0, 20, cursor == 2 ? ">2.flash数据处理" : "2.flash数据处理", &font12x12, OLED_COLOR_NORMAL);
    OLED_PrintString(0, 40, cursor == 3 ? ">3.串口数据处理" : "3.串口数据处理", &font12x12, OLED_COLOR_NORMAL);
    OLED_ShowFrame();
}

void mode1_showtemp(float temp)
{
    char mes[30];
	char message[20];
	char tip1[30];
	char tip2[30];
    OLED_NewFrame();
	sprintf(message,"第 %d 次        ",g_data.i);
	OLED_PrintString (0,15,message,&font12x12,OLED_COLOR_NORMAL );
    sprintf(mes, "温度: %.1f ℃ ", temp);
    OLED_PrintString(0, 0, mes, &font12x12, OLED_COLOR_NORMAL);
	sprintf(tip1,"k1:退出 k2:停止");
	OLED_PrintString (0,30,tip1,&font12x12,OLED_COLOR_NORMAL );
	sprintf(tip2,"k3:重启");
	OLED_PrintString (0,45,tip2,&font12x12,OLED_COLOR_NORMAL );
    OLED_ShowFrame();
}

void mode1_showstop(float temp)
{
    char mes[30];
	char tip1[30];
	char tip2[30];
    OLED_NewFrame();
    sprintf(mes, "温度: %.1f ℃ ", temp);
    OLED_PrintString(0, 0, mes, &font12x12, OLED_COLOR_NORMAL);
    OLED_PrintString(0, 15, "已停止读取温度!", &font12x12, OLED_COLOR_NORMAL);
	sprintf(tip1,"k1:退出");
	OLED_PrintString (0,30,tip1,&font12x12,OLED_COLOR_NORMAL );
	sprintf(tip2,"k3:重启");
	OLED_PrintString (0,45,tip2,&font12x12,OLED_COLOR_NORMAL );
    OLED_ShowFrame();
    OLED_ShowFrame();
}

void mode2_menu(uint8_t cursor)
{
    OLED_NewFrame();
    OLED_PrintString(0, 0, cursor == 1 ? ">1.录入数据" : "1.录入数据", &font12x12, OLED_COLOR_NORMAL);
    OLED_PrintString(0, 20, cursor == 2 ? ">2.读取数据" : "2.读取数据", &font12x12, OLED_COLOR_NORMAL);
	OLED_PrintString(0, 40, "按KEY3返回主菜单。", &font12x12, OLED_COLOR_NORMAL);
    OLED_ShowFrame();
}

uint8_t mode2_write(float temp)
{
    uint32_t nowtime = osKernelGetTickCount();

    if (nowtime - oled.lasttime >= 1000 && oled.TimeCountdown != 0)
    {
        oled.TimeCountdown--;
        oled.lasttime = nowtime;
        osMutexAcquire(dataMutexHandle, osWaitForever);
        g_data.can_send = 1;  //告诉can要录入数据了
        osMutexRelease(dataMutexHandle);
    }
    char mes1[30];
    char mes2[30];
    OLED_NewFrame();
    sprintf(mes1, "倒计时: %d s ", oled.TimeCountdown);
    sprintf(mes2, "温度: %.1f ℃ ", temp);
    OLED_PrintString(0, 0, mes1, &font12x12, OLED_COLOR_NORMAL);
    OLED_PrintString(0, 20, mes2, &font12x12, OLED_COLOR_NORMAL);
    OLED_ShowFrame();
    return oled.TimeCountdown;
}

void mode2_read(uint8_t count)//仅作为调试，成功后几乎直接读取完成
{
    char mes2[30];
    OLED_NewFrame();
    sprintf(mes2, "已读取到 %d 条 ", count);
    OLED_PrintString(0, 0, "正在读取数据!", &font12x12, OLED_COLOR_NORMAL);
    OLED_PrintString(0, 20, mes2, &font12x12, OLED_COLOR_NORMAL);
    OLED_ShowFrame();
}

void mode2_show_savetemp(float recv_temp[])
{
    char mes1[30];
	char mes2[30];
    OLED_NewFrame();
    sprintf(mes1, "%.1f %.1f %.1f", recv_temp[0], recv_temp[1], recv_temp[2]);
	sprintf(mes2, "%.1f %.1f  ",  recv_temp[3], recv_temp[4]);
    OLED_PrintString(0, 0, "读取完成!从左到右排序", &font12x12, OLED_COLOR_NORMAL);
    OLED_PrintString(0, 15, mes1, &font12x12, OLED_COLOR_NORMAL);
	OLED_PrintString(0, 30, mes2, &font12x12, OLED_COLOR_NORMAL);
    OLED_PrintString(0, 45, "按KEY3返回主菜单。", &font12x12, OLED_COLOR_NORMAL);
    OLED_ShowFrame();
}

uint8_t mode3_TimeCountdown_uartTransmit(void)
{
    uint32_t nowtime=osKernelGetTickCount();
    if (nowtime - oled.lasttime >= 1000 && oled.TimeCountdown != 0)
    {
        oled.TimeCountdown--;
        oled.lasttime=nowtime;
        osMessageQueuePut(UartQueueHandle,&g_data.temp,0,0);//每1s就将数据通过串口传输，先将数据放入到队列中，传输操作在uart_task里面执行
    }
    char mes[30];
    OLED_NewFrame();
    sprintf(mes, "倒计时: %d s ", oled.TimeCountdown);
    OLED_PrintString(0, 0, mes, &font12x12, OLED_COLOR_NORMAL);
    OLED_ShowFrame();
    return oled.TimeCountdown;
}


oledcmd oled = {1, 1,0,0,0};

void oled_Task(void *argument)
{
    uint8_t key;
    uint8_t count;      //接收的数据个数
    float recv_temp[5]; //接收的温度数据

    while (1)
    {
        if (osMessageQueueGet(KeyQueueHandle, &key, 0, 20) != osOK)
            key = 0;        // 发现没接收到数据时就继续执行key=0的操作，且继续往下执行,充当osdelay的作用
        if (oled.page == 1) // 主菜单
        {
            if (key == 1)
            {
                oled.cursor++;
                if (oled.cursor == 4)
                    oled.cursor = 1;
            }

            else if (key == 2) // 确认
            {
                if (oled.cursor == 1)//进入模式1
                {
                    oled.page = 2;
					key=0; //防止残留的key直接让run等0停止 !!!
					osMutexAcquire(dataMutexHandle,osWaitForever);
					g_data.i=0; //计数
					g_data.run = 1;//开始显示数据
					osMutexRelease(dataMutexHandle);
                    oled.lasttime = osKernelGetTickCount();
                }
                else if (oled.cursor == 2)//进入模式2
					oled.page = 3;
                else if (oled.cursor == 3)//模式三
                {
                    oled.page = 6;
                    oled.TimeCountdown=10;
                    oled.lasttime = osKernelGetTickCount();
                }
                oled.cursor = 1;
            }
			main_menu(oled.cursor);

		}

        else if (oled.page == 2) // 模式一
        {
            if (key == 1)
                oled.page = 1; // 返回主菜单
            else if (key == 2)
            {
                osMutexAcquire(dataMutexHandle, osWaitForever);
                g_data.run = 0;
                osMutexRelease(dataMutexHandle);
                mode1_showstop(g_data.temp);
            } // 停止
            else if (key == 3)
            {
                osMutexAcquire(dataMutexHandle, osWaitForever);
                g_data.run = 1;
				g_data.i=0; //计数
                osMutexRelease(dataMutexHandle);
            } // 重启更新数据
            if (g_data.run == 1)
            {
                mode1_showtemp(g_data.temp);
            }
        }

        else if (oled.page == 3) // 模式二子菜单
        {
            if (key == 1) // 选择
            {
                oled.cursor++;
                if (oled.cursor == 3)
                    oled.cursor = 1;
            }

            else if (key == 2) // 确认
            {
                if (oled.cursor == 1) // 选项1：写入数据
                {
					osMutexAcquire(dataMutexHandle,osWaitForever);
					g_data.run=1;
					osMutexRelease(dataMutexHandle);
					oled.page = 4;
                    oled.TimeCountdown=5;
                    oled.lasttime=osKernelGetTickCount();
                }
                else if (oled.cursor == 2) // 选项2：读取数据
                {
                    oled.page = 5;
                    count=0; //复制的读取个数值
                    osMutexAcquire(dataMutexHandle,osWaitForever);
                    g_data.count =0;
                    g_data.can_send = 1; // 告诉can要发送读取数据的信号
                    osMutexRelease(dataMutexHandle);
                }
                oled.cursor = 1;
            }
            else if (key == 3) // 返回
            {
                oled.page = 1;
            }
            mode2_menu(oled.cursor);
        }

        else if (oled.page == 4) // 模式二选项1:录入数据的倒计时和每秒当前温度
        {
            uint8_t time=mode2_write(g_data.temp);//倒计时
            if(time==0)
            {
                osMutexAcquire(dataMutexHandle, osWaitForever);
                g_data.run = 0;//关掉读取温度，避免持续进行
                osMutexRelease(dataMutexHandle);
            }
        }

        else if (oled.page == 5) // 模式二选项2：从flash中读取并显示温度
        {
            osMutexAcquire(dataMutexHandle, osWaitForever);
            count = g_data.count;
            memcpy(recv_temp,g_data.save_temp,sizeof(recv_temp));
            osMutexRelease(dataMutexHandle);
            if(count<5)
                mode2_read(count);
            else 
                mode2_show_savetemp(recv_temp);
            if(key==3)
            {
                oled.page=1;
                osMutexAcquire(dataMutexHandle, osWaitForever);
                g_data.count = 0;
                osMutexRelease(dataMutexHandle);
                count = 0;
            }
        }

        else if (oled.page == 6) // 模式三倒计时
        {
            osMutexAcquire(dataMutexHandle,osWaitForever);
            g_data.run=1;
            osMutexRelease(dataMutexHandle);
            uint8_t time = mode3_TimeCountdown_uartTransmit();
            if(time==0)
            {
                osMutexAcquire(dataMutexHandle, osWaitForever);
                g_data.run = 0;
                osMutexRelease(dataMutexHandle);
                oled.page = 1;
                oled.cursor=1;
            }
        }
    }
}

