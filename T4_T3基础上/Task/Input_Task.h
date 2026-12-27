#ifndef __Input_Task_H__
#define __Input_Task_H__
#include "main.h"       //uint
#include "cmsis_os.h"   //各种os的函数
/*     flag                                   舵机                        LED
1：无力/归中模式   上电默认安全状态     保持 90°中位不动         慢闪(1Hz，周期1000ms)
2：手控模式        模拟遥控器手动控制   电位器ADC映射0°-180°     常亮
3：上位机模式      模拟视觉自瞄控制     串口帧解析得到的0°-180°  快闪(5Hz，周期200ms)
*/

typedef struct
{
    uint8_t flag;
    uint8_t uart_angle;  //串口的角度
    uint8_t pot_angle;   //电位器的角度
    uint32_t lasttime;
    uint16_t step;       //串口传输的限速步长/角度
    _Bool warn;
}cmd;

extern cmd g_cmd;
extern osMutexId_t cmdMutexHandle;
#endif 
