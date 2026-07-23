#include "SeatSpeed.h"

#include "PID.h"
#include "Motor.h"
#include "Encoder.h"

static PID_TypeDef SpeedPID;

int16_t Seat_Speed=0;

int16_t Seat_TargetSpeed=0;
extern int16_t Seat_PWM;
static int16_t LastPosition=0;

void SeatSpeed_Init(void)
{
    PID_Init(&SpeedPID,
             50.0f,
             1.0f,
             0.0f);
}

void Seat_SetTargetSpeed(int16_t speed)
{
    Seat_TargetSpeed=speed;
}

void SeatSpeed_Task(void)
{
    int16_t Position;

    Position=Encoder_GetCounter();

    Seat_Speed=Position-LastPosition;

    LastPosition=Position;

    Seat_PWM=
    PID_Position(&SpeedPID,
                 Seat_TargetSpeed,
                 Seat_Speed);

    if(Seat_PWM>3599)
        Seat_PWM=3599;

    if(Seat_PWM<-3599)
        Seat_PWM=-3599;

    Motor_SetPWM(Seat_PWM);
}