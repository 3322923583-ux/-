#include "pid.h"

void PID_Init(PID_TypeDef*pid,float Kp,float Ki,float Kd,int32_t max,int32_t min,int32_t delta_max)
{
    pid->Kp=Kp;
    pid->Ki=Ki;
    pid->Kd=Kd;
    pid->error=0;
    pid->last_error=0;
    pid->prev_error=0;
    pid->out=0;
    pid->out_max=max;
    pid->out_min=min;
    pid->delta_max=delta_max;
}

int32_t PID_Calc(PID_TypeDef *pid,int16_t current,int16_t target)
{
    float p_out,i_out,d_out;
    int32_t delta_out;

    pid->error=target-current;

    i_out=pid->Ki*(pid->error+pid->prev_error);
    p_out=pid->Kp*pid->error;
    d_out=pid->Kd*(pid->error-2*pid->last_error+pid->prev_error);

    delta_out=(int32_t)(p_out+i_out+d_out);

    //这里的增量可能会导致增量无限增大，后期加上增量限幅，防止积分饱和，以免增量过大导致来回振荡
    if(delta_out>pid->delta_max)delta_out=pid->delta_max;
    if(delta_out<-pid->delta_max)delta_out=-pid->delta_max;

    pid->out=p_out+i_out+d_out;


    if(pid->out>pid->out_max)pid->out=pid->out_max;
    if(pid->out<pid->out_min)pid->out=pid->out_min;

    pid->prev_error=pid->last_error;
    pid->last_error=pid->error;

    return pid->out;
}

