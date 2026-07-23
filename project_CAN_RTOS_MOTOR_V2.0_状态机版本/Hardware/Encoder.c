#include "Encoder.h"

void Encoder_Init(void)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);

    GPIO_InitTypeDef GPIO_InitStructure;

    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;

    TIM_TimeBaseInitStructure.TIM_Prescaler = 0;
    TIM_TimeBaseInitStructure.TIM_Period = 65535;
    TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;

    TIM_TimeBaseInit(TIM2, &TIM_TimeBaseInitStructure);

    TIM_EncoderInterfaceConfig(
            TIM2,
            TIM_EncoderMode_TI12,
            TIM_ICPolarity_Rising,
            TIM_ICPolarity_Rising);

    TIM_SetCounter(TIM2,32768);

    TIM_Cmd(TIM2,ENABLE);
}

int16_t Encoder_GetCounter(void)
{
    return (int16_t)(TIM_GetCounter(TIM2)-32768);
}

void Encoder_Clear(void)
{
    TIM_SetCounter(TIM2,32768);
}

void Encoder_SetCounter(int16_t value)
{
    TIM_SetCounter(TIM2, value);
}




