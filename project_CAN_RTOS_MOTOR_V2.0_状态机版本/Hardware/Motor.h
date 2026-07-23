#ifndef __MOTOR_H
#define __MOTOR_H

#include "stm32f10x.h"

void Motor_Init(void);

/**
 * @brief 设置电机PWM
 * @param pwm
 * >0 正转
 * <0 反转
 * =0 停止
 */
void Motor_SetPWM(int16_t pwm);
#endif