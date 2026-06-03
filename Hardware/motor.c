#include "motor.h"

void Motor_Init(void)
{
    DL_TimerG_startCounter(PWM_CHASSIS_INST);

    Motor_Brake();
}

void Motor_SetLeftSpeed(int16_t speed)
{
    if(speed >MOTOR_MAX_PWM)speed = MOTOR_MAX_PWM;
    if(speed <-MOTOR_MAX_PWM)speed = -MOTOR_MAX_PWM;

    if(speed > 0)
    {
        DL_GPIO_setPins(GPIO_MOTOR_DIR_PORT,GPIO_MOTOR_DIR_AIN1_PIN);
        DL_GPIO_clearPins(GPIO_MOTOR_DIR_PORT,GPIO_MOTOR_DIR_AIN2_PIN);

        DL_Timer_setCaptureCompareValue(PWM_CHASSIS_INST,speed,DL_TIMER_CC_0_INDEX);
    }
    else if(speed < 0)
    {
        DL_GPIO_setPins(GPIO_MOTOR_DIR_PORT,GPIO_MOTOR_DIR_AIN2_PIN);
        DL_GPIO_clearPins(GPIO_MOTOR_DIR_PORT,GPIO_MOTOR_DIR_AIN1_PIN);

        DL_Timer_setCaptureCompareValue(PWM_CHASSIS_INST,-speed,DL_TIMER_CC_0_INDEX);
    }
    else
    {
        DL_GPIO_clearPins(GPIO_MOTOR_DIR_PORT,GPIO_MOTOR_DIR_AIN1_PIN|GPIO_MOTOR_DIR_AIN2_PIN);
        DL_Timer_setCaptureCompareValue(PWM_CHASSIS_INST,0,DL_TIMER_CC_0_INDEX);
    }
}

void Motor_SetRightSpeed(int16_t speed)
{
    if(speed >MOTOR_MAX_PWM)speed = MOTOR_MAX_PWM;
    if(speed <-MOTOR_MAX_PWM)speed = -MOTOR_MAX_PWM;

    if(speed > 0)
    {
        DL_GPIO_setPins(GPIO_MOTOR_DIR_PORT,GPIO_MOTOR_DIR_BIN1_PIN);
        DL_GPIO_clearPins(GPIO_MOTOR_DIR_PORT,GPIO_MOTOR_DIR_BIN2_PIN);

        DL_Timer_setCaptureCompareValue(PWM_CHASSIS_INST,speed,DL_TIMER_CC_1_INDEX);
    }
    else if(speed < 0)
    {
        DL_GPIO_setPins(GPIO_MOTOR_DIR_PORT,GPIO_MOTOR_DIR_BIN2_PIN);
        DL_GPIO_clearPins(GPIO_MOTOR_DIR_PORT,GPIO_MOTOR_DIR_BIN1_PIN);
        DL_Timer_setCaptureCompareValue(PWM_CHASSIS_INST,-speed,DL_TIMER_CC_1_INDEX);
    }
    else
    {
        DL_GPIO_clearPins(GPIO_MOTOR_DIR_PORT,GPIO_MOTOR_DIR_BIN1_PIN|GPIO_MOTOR_DIR_BIN2_PIN);
        DL_Timer_setCaptureCompareValue(PWM_CHASSIS_INST,0,DL_TIMER_CC_1_INDEX);
    }
}

void Motor_Brake(void)
{
    DL_GPIO_setPins(GPIO_MOTOR_DIR_PORT,GPIO_MOTOR_DIR_AIN1_PIN|GPIO_MOTOR_DIR_AIN2_PIN|GPIO_MOTOR_DIR_BIN1_PIN|GPIO_MOTOR_DIR_BIN2_PIN);
    DL_Timer_setCaptureCompareValue(PWM_CHASSIS_INST,0,DL_TIMER_CC_0_INDEX);
    DL_Timer_setCaptureCompareValue(PWM_CHASSIS_INST,0,DL_TIMER_CC_1_INDEX);
}
