#ifndef __SEATPROTECT_H
#define __SEATPROTECT_H

#include "stm32f10x.h"

/**********************
故障码
**********************/
typedef enum
{
    SEAT_FAULT_NONE = 0,

    SEAT_FAULT_PINCH,          //防夹

    SEAT_FAULT_CAN_TIMEOUT     //CAN超时
}SeatFault_t;

static int16_t ReverseStartPos = 0;

#define PINCH_RELEASE_DISTANCE    200
#define PINCH_PWM                (-1500)

/**********************
全局变量
**********************/
extern SeatFault_t SeatFault;

/**********************
接口
**********************/
void SeatProtect_Init(void);

void SeatProtect_Task(void);

uint8_t SeatProtect_IsFault(void);

void SeatProtect_Clear(void);
#endif