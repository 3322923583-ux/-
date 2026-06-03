#ifndef MOTOR_H_
#define MOTOR_H_

#include "ti_msp_dl_config.h"
#include <stdint.h>

/* 电机最大 PWM 占空比值 (与 SysConfig 中配置的 Period 一致) */
#define MOTOR_MAX_PWM   1000

/**
 * @brief  初始化电机模块
 */
void Motor_Init(void);

/**
 * @brief  设置左轮电机速度
 * @param  speed: 速度值，范围 -1000 到 1000 (正数为正转，负数为反转)
 */
void Motor_SetLeftSpeed(int16_t speed);

/**
 * @brief  设置右轮电机速度
 * @param  speed: 速度值，范围 -1000 到 1000 (正数为正转，负数为反转)
 */
void Motor_SetRightSpeed(int16_t speed);

/**
 * @brief  紧急刹车
 */
void Motor_Brake(void);

#endif /* MOTOR_H_ */