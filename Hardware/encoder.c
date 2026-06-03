#include "encoder.h"
#include "pid.h"
#include "motor.h"

static volatile int32_t pulse_left = 0;
static volatile int32_t pulse_right = 0;

volatile int16_t g_speed_left = 0;
volatile int16_t g_speed_right = 0;

volatile int16_t g_target_speed_left = 0;
volatile int16_t g_target_speed_right = 0;

PID_TypeDef pid_left;
PID_TypeDef pid_right;

void Encoder_Init(void)
{

    PID_Init(&pid_left,15.0f,1.5f,0.0f,MOTOR_MAX_PWM,-MOTOR_MAX_PWM,200);
    PID_Init(&pid_right,15.0f,1.5f,0.0f,MOTOR_MAX_PWM,-MOTOR_MAX_PWM,200);

    NVIC_ClearPendingIRQ(GPIO_ENCODER_INT_IRQN);
    NVIC_EnableIRQ(GPIO_ENCODER_INT_IRQN);

    NVIC_ClearPendingIRQ(TIMER_SPEED_INST_INT_IRQN);
    NVIC_EnableIRQ(TIMER_SPEED_INST_INT_IRQN);
    DL_TimerG_startCounter(TIMER_SPEED_INST);


}

void GROUP1_IRQHandler(void)
{
    uint32_t gpio_status=DL_GPIO_getEnabledInterruptStatus(GPIO_ENCODER_PORT,GPIO_ENCODER_ENCODER_L_A_PIN|GPIO_ENCODER_ENCODER_R_A_PIN);

    if((gpio_status & GPIO_ENCODER_ENCODER_L_A_PIN) == GPIO_ENCODER_ENCODER_L_A_PIN)
    {
        DL_GPIO_clearInterruptStatus(GPIO_ENCODER_PORT,GPIO_ENCODER_ENCODER_L_A_PIN);

        uint32_t a_state=DL_GPIO_readPins(GPIO_ENCODER_PORT,GPIO_ENCODER_ENCODER_L_A_PIN);
        uint32_t b_state=DL_GPIO_readPins(GPIO_ENCODER_PORT,GPIO_ENCODER_ENCODER_L_B_PIN);
        
        if((a_state?1:0) == (b_state?1:0))
        {
            pulse_left++;
        }
        else
        {
            pulse_left--;
        }
    }

    if((gpio_status & GPIO_ENCODER_ENCODER_R_A_PIN) == GPIO_ENCODER_ENCODER_R_A_PIN)
    {
        DL_GPIO_clearInterruptStatus(GPIO_ENCODER_PORT,GPIO_ENCODER_ENCODER_R_A_PIN);

        uint32_t a_state=DL_GPIO_readPins(GPIO_ENCODER_PORT,GPIO_ENCODER_ENCODER_R_A_PIN);
        uint32_t b_state=DL_GPIO_readPins(GPIO_ENCODER_PORT,GPIO_ENCODER_ENCODER_R_B_PIN);

        if((a_state?1:0) == (b_state?1:0))
        {
            pulse_right++;
            
        }
        else
        {
            pulse_right--;
        }
    }
}


void TIMER_SPEED_INST_IRQHandler(void)
{
    switch (DL_TimerG_getPendingInterrupt(TIMER_SPEED_INST))
    {
        case DL_TIMER_IIDX_ZERO:
            g_speed_left = pulse_left;
            pulse_left = 0;

            g_speed_right = pulse_right;    
            pulse_right = 0;

            int32_t pwm_l=PID_Calc(&pid_left,g_target_speed_left,g_speed_left);
            int32_t pwm_r=PID_Calc(&pid_right,g_target_speed_right,g_speed_right);

            Motor_SetLeftSpeed(pwm_l);
            Motor_SetRightSpeed(pwm_r);
            break;

        default:
            break;
    }
}