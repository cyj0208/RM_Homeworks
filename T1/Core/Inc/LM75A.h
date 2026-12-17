#ifndef __LM75A__
#define __LM75A__

#include "main.h"
#include "i2c.h"  //相当于引用了"stm32f1xx_hal.h"
void LM75A_Init(void);
void LM75A_read(double* temp);

#endif