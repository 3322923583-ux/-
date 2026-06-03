#ifndef ENCODER_H_
#define ENCODER_H_

#include "ti_msp_dl_config.h"
#include <stdint.h>

/* 暴露给外部的全局速度变量 (单位：脉冲数/10ms) */
extern volatile int16_t g_speed_left;
extern volatile int16_t g_speed_right;

extern volatile int16_t g_target_speed_left;
extern volatile int16_t g_target_speed_right;
/**
 * @brief  初始化编码器与测速定时器
 */
void Encoder_Init(void);

#endif /* ENCODER_H_ */