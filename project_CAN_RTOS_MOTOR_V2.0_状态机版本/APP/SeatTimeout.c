#include "SeatTimeout.h"
#include "SeatControl.h"
#include "SeatProtect.h"

#define CAN_TIMEOUT_CNT    50      //10ms×50=500ms

static uint16_t TimeoutCnt=0;

static uint8_t TimeoutFlag=0;

void SeatTimeout_Init(void)
{
    TimeoutCnt=0;
    TimeoutFlag=0;
}

void SeatTimeout_Feed(void)
{
    TimeoutCnt=0;

    TimeoutFlag=0;

    if(SeatFault==SEAT_FAULT_CAN_TIMEOUT)
        SeatFault=SEAT_FAULT_NONE;
}

void SeatTimeout_Task(void)
{
    if(TimeoutFlag)
        return;

    TimeoutCnt++;

    if(TimeoutCnt>=CAN_TIMEOUT_CNT)
    {
        TimeoutFlag=1;

        Seat_SetState(SEAT_IDLE);

        SeatFault=SEAT_FAULT_CAN_TIMEOUT;
    }
}

uint8_t SeatTimeout_IsTimeout(void)
{
    return TimeoutFlag;
}