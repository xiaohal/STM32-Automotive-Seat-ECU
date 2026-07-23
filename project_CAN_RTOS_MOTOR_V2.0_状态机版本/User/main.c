#include "stm32f10x.h"                  // Device header
#include "OLED.h"
#include "Key.h"
#include "MyCAN.h"
#include "Motor.h"
#include "Encoder.h"
#include "TIM4.h"
#include "PID.h"
#include "SeatControl.h"
#include "SeatCAN.h"
#include "SeatProtect.h"
#include "SeatTimeout.h"
uint8_t KeyNum;
uint32_t TxID = 0x777;
uint8_t TxLength = 4;
uint8_t TxData[8] = {0x11, 0x22, 0x33, 0x44};

uint32_t RxID;
uint8_t RxLength;
uint8_t RxData[8];

int main(void)
{
    OLED_Init();
		SeatProtect_Init();
    MyCAN_Init();

    Motor_Init();
		SeatTimeout_Init();
    Encoder_Init();
    SeatControl_Init();
		//Seat_SetTargetPosition(3000);
    TIM4_Init();

		OLED_ShowString(1,1,"Pos");
		OLED_ShowSignedNum(1,5,Seat_Position,6);

		OLED_ShowString(2,1,"STA");
		OLED_ShowNum(2,5,SeatState,1);

		OLED_ShowString(3,1,"PWM");
		OLED_ShowSignedNum(3,5,Seat_PWM,4);

		OLED_ShowString(4,1,"FLT");
		OLED_ShowNum(4,5,SeatFault,1);

		while(1)
		{
				if(Control_Flag)
				{
						Control_Flag=0;
					
						Seat_Update();
						

						SeatProtect_Task();
						SeatTimeout_Task();
						SeatCAN_SendStatus();
					  SeatControl_Task();
					  OLED_ShowSignedNum(1,5,Seat_Position,6);
						OLED_ShowNum(2,5,SeatState,1);
						OLED_ShowSignedNum(3,5,Seat_PWM,4);
						OLED_ShowNum(4,5,SeatFault,1);
				}

				SeatCAN_Process();
		}
}