#include<Can_Task.h>
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"
#include "can.h"
#include "spi.h"
#include "gpio.h"
#include "string.h"
#include "stdio.h"
#include <Flash_Task.h>
extern osThreadId_t Can_TaskHandle;
extern osMessageQueueId_t canQueueHandle;
uint32_t can_mailbox;
_Bool send = 0;
float tx_buf[1];

int led_run=0;

uint8_t rx_data[8];  // HAL 接收函数每次都会往我给的地址里写满8个字节，哪怕这帧只有4个有效字节(由上板发送的DLC长度决定)
					 // 用有8个格子各个1个字节的的数组来接收8个字节,若只用4个，那么剩下的4个字节会直接给到临近的save_count导致直接溢出
float temp;          // 保存从上板接收到的温度帧中的温度
float read_temp;     // 读取从flash中读取到的温度，用于发送给上板
CAN_RxHeaderTypeDef rx_header;
void can_filter_init(void)//规定本单片机接收的can的StdID为0x... ，根据掩码的规定比较掩码为1的地方对不对，对的就放行，其他的被滤掉
{
    //标准帧StdId 11位：0x000 - 0x7FF
    CAN_FilterTypeDef can_filter_st;
    can_filter_st.FilterActivation = ENABLE;
    can_filter_st.FilterMode = CAN_FILTERMODE_IDMASK; //掩码模式
    can_filter_st.FilterScale = CAN_FILTERSCALE_32BIT;//32位的滤波器
    can_filter_st.FilterIdHigh = (0x100 << 5);  //stdid_h 要放在最高位，即31-21，由于本身位于26-16(已经在高16位了)，因此要左移5位 
    can_filter_st.FilterIdLow = 0x0000;//15-3：扩展ID EXID; 2:IDE 0标准帧 1扩展帧 ; 1:RTR 0数据帧 1遥控帧 ; 0:无 
    can_filter_st.FilterMaskIdHigh = (0x700 << 5); // 0x7FF：stdid的11位全都要检查；0x700:只检查高3位。   由于被移到了31-21，那么掩码也要移动  
    can_filter_st.FilterMaskIdLow = 0x0006;        // 只看标准IDE帧(第三位)、数据帧RTR(第二位) 0000 0000 0000 0110
    can_filter_st.FilterBank = 0;
    can_filter_st.FilterFIFOAssignment = CAN_RX_FIFO0;
    HAL_CAN_ConfigFilter(&hcan, &can_filter_st);
    HAL_CAN_Start(&hcan);
    HAL_CAN_ActivateNotification (&hcan,CAN_IT_RX_FIFO0_MSG_PENDING);
}

void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan)
{
    
    HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO0, &rx_header,rx_data);
    led_run = 1;

    if(rx_header.StdId == 0x101)//写入数据，存
    {
		memcpy(&temp, rx_data, 4);
        osMessageQueuePut(canQueueHandle,&temp,0,0);
		
    }
    else if (rx_header.StdId == 0x102)//向上板发送数据
    {
        send=1;
    }
}

void CAN_send_CMD(uint32_t TX_ID,  float *tx_buf, float t,uint8_t len) 
{
    CAN_TxHeaderTypeDef TX;
    TX.StdId = TX_ID; // 发送的ID，由对方的滤波器决定能不能收
    TX.IDE = CAN_ID_STD;
    TX.RTR = CAN_RTR_DATA;
    TX.DLC = len; //数据段的字节数
    memcpy(tx_buf, &t, len);
    HAL_CAN_AddTxMessage(&hcan, &TX,(uint8_t*)tx_buf, &can_mailbox);
}
void can_Task(void *argument)
{

	while(1)
	{
        if(led_run)
            HAL_GPIO_WritePin(LED_GPIO_Port,LED_Pin,GPIO_PIN_RESET);
        if(send==1)
        {
            for(int i=0;i<5;i++) //连续发送5条数据
            {
                readdata(&read_temp,i);
                CAN_send_CMD(0x102, tx_buf, read_temp, 4);
                osDelay(20);
            }
            send=0;
        }
		osDelay(20);
	}
}
