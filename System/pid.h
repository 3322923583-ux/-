#ifndef PID_H
#define PID_H

#include <stdio.h>
#include "ti_msp_dl_config.h"

typedef struct 
{
    float Kp;
    float Ki;
    float Kd;

    float error;
    float last_error;
    float prev_error;

    int32_t out;
    int32_t out_max;
    int32_t out_min;

    int32_t delta_max;

}PID_TypeDef;

void PID_Init(PID_TypeDef*pid,float Kp,float Ki,float Kd,int32_t max,int32_t min,int32_t delta_max);
int32_t PID_Calc(PID_TypeDef *pid,int16_t current,int16_t target);

#endif 