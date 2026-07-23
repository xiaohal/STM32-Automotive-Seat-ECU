#ifndef __SEATSPEED_H
#define __SEATSPEED_H

#include "stm32f10x.h"

extern int16_t Seat_Speed;
extern int16_t Seat_TargetSpeed;

void SeatSpeed_Init(void);

void Seat_SetTargetSpeed(int16_t speed);
extern int16_t Seat_PWM;
void SeatSpeed_Task(void);
#endif