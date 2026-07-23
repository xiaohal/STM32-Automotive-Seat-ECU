#ifndef __PID_H
#define __PID_H

#include "stm32f10x.h"

typedef struct
{
    float Kp;
    float Ki;
    float Kd;

    float Target;

    float Error;
    float LastError;

    float Integral;

    float Output;

}PID_TypeDef;

void PID_Init(PID_TypeDef *pid,
              float kp,
              float ki,
              float kd);

float PID_Position(PID_TypeDef *pid,
                   float Target,
                   float Current);
void PID_Clear(PID_TypeDef *pid);
#endif