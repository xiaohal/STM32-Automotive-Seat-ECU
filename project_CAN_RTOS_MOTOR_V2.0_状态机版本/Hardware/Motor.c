#include "Motor.h"
#include "PWM.h"

#define MOTOR_PORT GPIOB

#define AIN1_PIN GPIO_Pin_10
#define AIN2_PIN GPIO_Pin_11

#define PWM_MAX 3599

void Motor_Init(void)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);

    GPIO_InitTypeDef GPIO_InitStructure;

    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Pin = AIN1_PIN | AIN2_PIN;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;

    GPIO_Init(GPIOB,&GPIO_InitStructure);

    PWM_Init();

    PWM_SetCompare(0);

    GPIO_ResetBits(GPIOB,AIN1_PIN);
    GPIO_ResetBits(GPIOB,AIN2_PIN);
}

/**
 * @brief 设置PWM
 */
void Motor_SetPWM(int16_t pwm)
{
    if(pwm>PWM_MAX)
        pwm=PWM_MAX;

    if(pwm<-PWM_MAX)
        pwm=-PWM_MAX;

    if(pwm>0)
    {
        GPIO_SetBits(GPIOB,AIN2_PIN);
        GPIO_ResetBits(GPIOB,AIN1_PIN);

        PWM_SetCompare(pwm);
    }
    else if(pwm<0)
    {
        GPIO_ResetBits(GPIOB,AIN2_PIN);
        GPIO_SetBits(GPIOB,AIN1_PIN);

        PWM_SetCompare(-pwm);
    }
    else
    {
        GPIO_ResetBits(GPIOB,AIN1_PIN);
        GPIO_ResetBits(GPIOB,AIN2_PIN);

        PWM_SetCompare(0);
    }
}