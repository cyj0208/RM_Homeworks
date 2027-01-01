#ifndef __Can_Task_H__
#define __Can_Task_H__
#include "main.h"

void can_filter_init(void);
void CAN_send_CMD(uint32_t TX_ID, float *tx_buf, float t, uint8_t len);
void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan);
#endif
