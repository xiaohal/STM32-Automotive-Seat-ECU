#include "PID.h"

/**
 * @brief PID初始化
 */
void PID_Init(PID_TypeDef *pid,
              float kp,
              float ki,
              float kd)
{
    pid->Kp = kp;
    pid->Ki = ki;
    pid->Kd = kd;

    pid->Integral = 0;

    pid->LastError = 0;

    pid->Output = 0;
}

/**
 * @brief 位置式PID
 */
float PID_Position(PID_TypeDef *pid,
                   float Target,
                   float Current)
{
    pid->Error = Target - Current;

    pid->Integral += pid->Error;

    /*积分限幅*/
    if(pid->Integral > 3000)
        pid->Integral = 3000;

    if(pid->Integral < -3000)
        pid->Integral = -3000;

    pid->Output =
        pid->Kp * pid->Error +
        pid->Ki * pid->Integral +
        pid->Kd * (pid->Error - pid->LastError);

    pid->LastError = pid->Error;

    return pid->Output;
}

void PID_Clear(PID_TypeDef *pid)
{
    pid->Integral = 0;
    pid->LastError = 0;
    pid->Error = 0;
    pid->Output = 0;
}