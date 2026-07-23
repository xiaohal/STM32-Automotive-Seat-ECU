#include "SeatProtect.h"
#include "Encoder.h"
#include "SeatControl.h"
#include "Motor.h"
#include <stdlib.h>

/**********************
全局故障
**********************/
SeatFault_t SeatFault = SEAT_FAULT_NONE;

/**********************
堵转计数
**********************/
static uint16_t StallCnt = 0;

/**********************
参数
**********************/
#define STALL_PWM        2500

#define STALL_SPEED      2

#define STALL_TIME       50

void SeatProtect_Init(void)
{
    SeatFault = SEAT_FAULT_NONE;

    StallCnt = 0;
}
void SeatProtect_Clear(void)
{
    SeatFault = SEAT_FAULT_NONE;
		Seat_SetState(SEAT_IDLE);
    StallCnt = 0;
    ReverseStartPos = Encoder_GetCounter();
}

uint8_t SeatProtect_IsFault(void)
{
    return (SeatFault != SEAT_FAULT_NONE);
}


void SeatProtect_Task(void)
{
    switch(SeatState)
    {
    case SEAT_HOMING:
						if(abs(Seat_PWM) > 1500 &&
							 abs(Seat_Speed) < 2)
						{
								StallCnt++;
								if(StallCnt >= 50)
								{
										Encoder_Clear();
										Seat_SetState(SEAT_IDLE);
										SeatFault = SEAT_FAULT_NONE;     // 确保没有故障
										Seat_ResetState();
										StallCnt = 0;
								}
						}
						else
						{
								StallCnt = 0;
						}

						break;
		case SEAT_IDLE:
						StallCnt=0;
						break;
		case SEAT_POSITION:
        if(abs(Seat_PWM)>2500 &&abs(Seat_Speed)<2)
				{
						StallCnt++;

						if(StallCnt>=50)
						{
							  ReverseStartPos = Seat_Position;
								Seat_SetState(SEAT_REVERSE);
						}
				}
				else
				{
						StallCnt=0;
				}
        break;

    case SEAT_REVERSE:
        Seat_Position = Encoder_GetCounter();
				//Motor_SetPWM(PINCH_PWM);
				if(abs(Seat_Position-ReverseStartPos)>=200)
				{
						Motor_SetPWM(0);
						SeatFault = SEAT_FAULT_PINCH;
				}
        break;
		}
}