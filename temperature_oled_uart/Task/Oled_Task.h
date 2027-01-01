#ifndef __Oled_Task_H__
#define __Oled_Task_H__

#include "main.h"
/*
主菜单: 1.显示实时温度
        2.显示flash中存储的过去温度
        3.上传实时温度到电脑

        按键：1.选择 2.确定 3.返回

子菜单：模式1：实时显示温度：温度在屏幕上每1s左右刷新一次
                按键    1.退出菜单
                        2.停止
                        3.重启更新数据

        模式2：	1.录入数据：显示倒计时5s和每秒显示当前温度并向下STM32进行该数据发送，共计5个数据，直到倒计时归零。
                            倒计时归0后对两个单片机进行断电。

                            重新上电后，再进入模式二,再进入功能2读取数据

                2.读取数据：给下stm32发送名令让其按照时间顺序将之前发送的数据传回上stm32，上stm32需要把其按照时间的先后顺序将五个掉电前发送的数据在OLED上重新显示出来。

                按键：1.选择 2.确定 3.返回

        模式3：	显示倒计时：上传实时温度到电脑。并显示倒计时10秒，每秒上传一次数据到串口传输助手，倒计时结束后默认停止发送数据并自动回复上级菜单。


*/
void main_menu(uint8_t cursor);
void mode1_showtemp(float temp);
void mode1_showstop(float temp);
void mode2_menu(uint8_t cursor);
uint8_t mode2_write(float temp);
void mode2_read(uint8_t count); // 仅作为调试，成功后几乎直接读取完成
void mode2_show_savetemp(float recv_temp[]);
uint8_t mode3_TimeCountdown_uartTransmit(void);


typedef struct
{
    uint8_t page;       //页面   1.主菜单 2.模式一实时显示温度  3.模式二的子菜单  4.模式二选项一录入数据的倒计时和每秒当前温度  5.模式二选项二显示温度 6.模式三倒计时
    uint8_t cursor;     //光标
    uint8_t TimeCountdown;
    uint32_t lasttime;

}oledcmd;

extern oledcmd oled;
#endif 
