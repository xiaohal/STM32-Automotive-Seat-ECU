#include "SeatControl.h"
#include "SeatProtect.h"
#include "PID.h"
#include "Motor.h"
#include "Encoder.h"
#include <stdlib.h>
/*速度滤波*/
#define SPEED_FILTER_SIZE    4

static int16_t SpeedBuffer[SPEED_FILTER_SIZE];
static uint8_t SpeedIndex = 0;


/* 外环：位置PID */
static PID_TypeDef PositionPID;

/* 内环：速度PID */
static PID_TypeDef SpeedPID;

/* 调试变量 */
int16_t Seat_Position = 0;
int16_t Seat_Target = 0;
int16_t Seat_Error = 0;
int16_t Seat_Speed = 0;
int16_t Seat_TargetSpeed = 0;
int16_t Seat_PWM = 0;
static int16_t TargetPosition = 0;
static int16_t LastPosition = 0;

SeatState_t SeatState = SEAT_IDLE;
SeatState_t LastSeatState = SEAT_IDLE;




/**
 * 初始化
 */
void SeatControl_Init(void)
{
    /*==========================
      外环：位置PID
      输出：目标速度
    ==========================*/
    /*==========================
      内环：速度PID
      输出：PWM
    ==========================*/
    PID_Init(&SpeedPID,
             40.0f,
             1.0f,
             0.0f);
}

/**
 * 设置目标位置
 */
void Seat_SetTargetPosition(int16_t target)
{
    TargetPosition=target;
}

/**
 * 每10ms执行一次
 */
void SeatControl_Task(void)
{
		if(SystemEnable==0)return;
		if(SeatFault!=SEAT_FAULT_NONE)return;
    float Output;

    switch(SeatState)
    {
    case SEAT_IDLE:
        
        break;

    case SEAT_HOMING:
        Seat_TargetSpeed=-20;
				/*==========================================
					6、速度PID
					输出PWM
				==========================================*/
				Output = PID_Position(&SpeedPID,
															Seat_TargetSpeed,
															Seat_Speed);
				/* PWM限幅 */
				if(Output > 3000)
						Output = 3000;
				if(Output < -3000)
						Output = -3000;
				/* 最小启动PWM */
				if(Output > 0 && Output < 600)
						Output = 600;
				if(Output < 0 && Output > -600)
						Output = -600;
				/* 最大PWM */
				if(Output > 3599)
						Output = 3599;
				if(Output < -3599)
						Output = -3599;
				Seat_PWM = (int16_t)Output;
				Motor_SetPWM(Seat_PWM);
        break;
		
    case SEAT_POSITION:
        Seat_Target=TargetPosition;
        Seat_Error=Seat_Target-Seat_Position;
        if(abs(Seat_Error)<=STOP_ZONE)
        {
            Seat_TargetSpeed=0;
            PID_Clear(&SpeedPID);
        }
        else
        {
            int16_t Speed;
            Speed=abs(Seat_Error)/10;
            if(Speed>MAX_SPEED)
                Speed=MAX_SPEED;
            if(Speed<MIN_SPEED)
                Speed=MIN_SPEED;
            if(Seat_Error>0)
                Seat_TargetSpeed=Speed;
            else
                Seat_TargetSpeed=-Speed;
        }
				
				/*==========================================
					6、速度PID
					输出PWM
				==========================================*/
				Output = PID_Position(&SpeedPID,
															Seat_TargetSpeed,
															Seat_Speed);
				/* PWM限幅 */
				if(Output > 3000)
						Output = 3000;
				if(Output < -3000)
						Output = -3000;
				/* 最小启动PWM */
				if(Output > 0 && Output < 600)
						Output = 600;
				if(Output < 0 && Output > -600)
						Output = -600;
				/* 最大PWM */
				if(Output > 3599)
						Output = 3599;
				if(Output < -3599)
						Output = -3599;
				Seat_PWM = (int16_t)Output;
				Motor_SetPWM(Seat_PWM);
        break;

    case SEAT_REVERSE:
        Seat_TargetSpeed=-10;
				float Output=0;
				/*==========================================
					6、速度PID
					输出PWM
				==========================================*/
				Output = PID_Position(&SpeedPID,
															Seat_TargetSpeed,
															Seat_Speed);
				/* PWM限幅 */
				if(Output > 3000)
						Output = 3000;
				if(Output < -3000)
						Output = -3000;
				/* 最小启动PWM */
				if(Output > 0 && Output < 600)
						Output = 600;
				if(Output < 0 && Output > -600)
						Output = -600;
				/* 最大PWM */
				if(Output > 3599)
						Output = 3599;
				if(Output < -3599)
						Output = -3599;
				Seat_PWM = (int16_t)Output;
				Motor_SetPWM(Seat_PWM);
        break;
    }

    /*
       统一速度环
    */
    Output=PID_Position(&SpeedPID,
                        Seat_TargetSpeed,
                        Seat_Speed);
    if(Output>3000)
        Output=3000;

    if(Output<-3000)
        Output=-3000;
    Seat_PWM=(int16_t)Output;
    Motor_SetPWM(Seat_PWM);
}


void Seat_Update(void)
{
    Seat_Position = Encoder_GetCounter();
    int16_t RawSpeed;
		RawSpeed = Seat_Position - LastPosition;
		LastPosition = Seat_Position;
		/* 放入FIFO */
		SpeedBuffer[SpeedIndex] = RawSpeed;
		SpeedIndex++;
		if(SpeedIndex >= SPEED_FILTER_SIZE)
				SpeedIndex = 0;
		/* 求平均 */
		int32_t Sum = 0;
		for(uint8_t i=0;i<SPEED_FILTER_SIZE;i++)
		{
				Sum += SpeedBuffer[i];
		}
		Seat_Speed = Sum / SPEED_FILTER_SIZE;
}

void Seat_ResetState(void)
{
    LastPosition = 0;
    PID_Clear(&PositionPID);
    PID_Clear(&SpeedPID);
}

void Seat_SetState(SeatState_t NewState)
{
    if(NewState == SeatState)
        return;

    LastSeatState = SeatState;
    SeatState = NewState;

    switch(NewState)
    {

    case SEAT_IDLE:
        Seat_TargetSpeed=0;
        Seat_PWM=0;
        Motor_SetPWM(0);
        PID_Clear(&SpeedPID);
        break;

    case SEAT_HOMING:
        PID_Clear(&SpeedPID);
        break;

    case SEAT_POSITION:
        PID_Clear(&SpeedPID);
        break;

    case SEAT_REVERSE:
        PID_Clear(&SpeedPID);
        break;
    }
}
uint8_t SystemEnable=0;
void Seat_SystemEnable(void)
{
		if(SystemEnable==1)return;
    SystemEnable=1;

    Seat_SetState(SEAT_IDLE);

    PID_Clear(&SpeedPID);
}
void Seat_SystemDisable(void)
{
		if(SystemEnable==0)return;
    SystemEnable=0;

    Seat_TargetSpeed=0;
    Seat_PWM=0;

    Motor_SetPWM(0);

    Seat_SetState(SEAT_IDLE);

    PID_Clear(&SpeedPID);
}
