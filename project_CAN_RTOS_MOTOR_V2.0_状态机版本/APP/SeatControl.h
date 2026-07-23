#ifndef __SEATCONTROL_H 
#define __SEATCONTROL_H

#include "stm32f10x.h"


#define STOP_ZONE 30
#define MAX_SPEED 25
#define MIN_SPEED 5

typedef enum
{
    SEAT_IDLE = 0,
    SEAT_POSITION,
    SEAT_HOMING,
    SEAT_REVERSE,
}SeatState_t;
extern uint8_t SystemEnable;

void Seat_SystemEnable(void);
void Seat_SystemDisable(void);
void SeatControl_Init(void);
void SeatControl_Task(void);
void Seat_SetTargetPosition(int16_t target);
void Seat_ResetState(void);
void Seat_SetState(SeatState_t NewState);
extern SeatState_t SeatState;
extern SeatState_t LastSeatState;
void Seat_Update(void);

/* 调试变量 */
extern int16_t Seat_Position;
extern int16_t Seat_Target;
extern int16_t Seat_Error;
extern int16_t Seat_Speed;
extern int16_t Seat_TargetSpeed;
extern int16_t Seat_PWM;
#endif