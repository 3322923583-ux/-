#ifndef __JY61P_H
#define __JY61P_H

#include "ti_msp_dl_config.h"
#include "delay.h"

void JY61P_Init(void);
void Serial_JY61P_Zero_Yaw(void);

extern float Roll;
extern float Pitch;
extern float Yaw;

#endif
