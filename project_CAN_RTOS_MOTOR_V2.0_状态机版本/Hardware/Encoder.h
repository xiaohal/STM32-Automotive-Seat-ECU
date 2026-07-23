#ifndef __ENCODER_H
#define __ENCODER_H

#include "stm32f10x.h"

void Encoder_Init(void);

int16_t Encoder_GetCounter(void);

void Encoder_Clear(void);
void Encoder_SetCounter(int16_t value);
#endif