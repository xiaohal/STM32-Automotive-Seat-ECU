#ifndef __SEATTIMEOUT_H
#define __SEATTIMEOUT_H

#include "stm32f10x.h"

void SeatTimeout_Init(void);

void SeatTimeout_Task(void);

void SeatTimeout_Feed(void);

uint8_t SeatTimeout_IsTimeout(void);
#endif