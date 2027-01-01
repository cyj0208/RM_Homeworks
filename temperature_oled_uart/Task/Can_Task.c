#include <Can_Task.h>
#include "cmsis_os.h"
#include "can.h"
#include "dma.h"
#include "i2c.h"
#include "usart.h"
#include "gpio.h"
#include "FreeRTOS.h"
#include "task.h"
#include "string.h"
#include <Temp_Task.h>
#include <Oled_Task.h>
extern osThreadId_t Can_TaskHandle;
extern osMutexId_t dataMutexHandle;
extern osMessageQueueId_t CanQueueHandle;
float tx_buf[5];
uint32_t can_mailbox;
_Bool send;
float temp;

// 对方要求接收的ID只要是0x1..都可以
// 0x101:录入数据
// 0x102:读取数据

void can_filter_init(void) // 规定本单片机接收的can的StdID为0x... ，根据掩码的规定比较掩码为1的地方对不对，对的就放行，其他的被滤掉
{
    // 标准帧StdId 11位：0x000 - 0x7FF
    CAN_FilterTypeDef can_filter_st;
    can_filter_st.FilterActivation = ENABLE;
    can_filter_st.FilterMode = CAN_FILTERMODE_IDMASK;  // 掩码模式
    can_filter_st.FilterScale = CAN_FILTERSCALE_32BIT; // 32位的滤波器
    can_filter_st.FilterIdHigh = (0x102 << 5);         // stdid_h 要放在最高位，即31-21，由于本身位于26-16(已经在高16位了)，因此要左移5位
    can_filter_st.FilterIdLow = 0x0000;                // 15-3：扩展ID EXID; 2:IDE 0标准帧 1扩展帧 ; 1:RTR 0数据帧 1遥控帧 ; 0:无
    can_filter_st.FilterMaskIdHigh = (0x7FF << 5);     // 0x7FF：stdid的11位全都要检查；0x700:只检查高3位。   由于被移到了31-21，那么掩码也要移动
    can_filter_st.FilterMaskIdLow = 0x0006;            // 只看标准IDE帧(第三位)、数据帧RTR(第二位) 0000 0000 0000 0110
    can_filter_st.FilterBank = 0;
    can_filter_st.FilterFIFOAssignment = CAN_RX_FIFO0;
    HAL_CAN_ConfigFilter(&hcan, &can_filter_st);
    HAL_CAN_Start(&hcan);
    HAL_CAN_ActivateNotification(&hcan, CAN_IT_RX_FIFO0_MSG_PENDING);
}

void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan)
{
    CAN_RxHeaderTypeDef rx_header;
    uint8_t rx_data[8];

    HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO0, &rx_header, rx_data);
    if (rx_header.StdId == 0x102)
    {
		memcpy(&temp,rx_data,4);

        osMessageQueuePut(CanQueueHandle, &rx_data, 0, 0);
    }
}

void CAN_send_CMD(uint32_t TX_ID, float *tx_buf, float t, uint8_t len)
{
    CAN_TxHeaderTypeDef TX;
    TX.StdId = TX_ID; // 发送的ID，由对方的滤波器决定能不能收
    TX.IDE = CAN_ID_STD;
    TX.RTR = CAN_RTR_DATA;
    TX.DLC = len; // 数据段的字节数
    memcpy(tx_buf, &t, len);
    HAL_CAN_AddTxMessage(&hcan, &TX, (uint8_t *)tx_buf, &can_mailbox);
}

void can_Task(void *argument)
{
    float rx_buf;

    while (1)
    {
        osMutexAcquire(dataMutexHandle, osWaitForever);
        send = g_data.can_send;
        temp = g_data.temp;
        osMutexRelease(dataMutexHandle);

        // 接收数据 对应page5的接收数据到save_temp里，然后在oled里面显示出来
        if (osMessageQueueGet(CanQueueHandle, &rx_buf, 0, 0) == osOK)
        {
            osMutexAcquire(dataMutexHandle, osWaitForever);
            if (g_data.count < 5) // 源头改动，就不用赋值去接收他，直接源头去判断，修改;需要读取他的地方要用一个变量接收
            {
                g_data.save_temp[g_data.count] = rx_buf;
                g_data.count++;
            }
            osMutexRelease(dataMutexHandle);
        }

        // 发送数据
        if (send == 1)
        {
            if (oled.page == 4) // 写
			{
				CAN_send_CMD(0x101, tx_buf, temp, 4);
			}
				
            else if (oled.page == 5)               // 读
            {
				HAL_GPIO_WritePin(LED_GPIO_Port,LED_Pin,GPIO_PIN_RESET);
				CAN_send_CMD(0x102, tx_buf, 0, 1); // 对方只要看到0x102这个id即可
			}    
			else
				HAL_GPIO_WritePin(LED_GPIO_Port,LED_Pin,GPIO_PIN_SET);
            osMutexAcquire(dataMutexHandle, osWaitForever);
            g_data.can_send = 0;
            osMutexRelease(dataMutexHandle);
        }
        osDelay(20);
    }
}
