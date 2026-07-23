#include "SeatCAN.h"
#include "SeatProtect.h"
#include "MyCAN.h"
#include "SeatControl.h"
#include "Encoder.h"
#include "SeatTimeout.h"
/**********************
CAN ID定义
**********************/
#define CAN_CMD_ID      0x200
#define CAN_STATUS_ID   0x280

static uint32_t RxID;
static uint8_t  RxLen;
static uint8_t  RxData[8];

static uint8_t  TxData[8];

void SeatCAN_Process(void)
{
    if(MyCAN_ReceiveFlag()==0)
        return;
		SeatTimeout_Feed();

    MyCAN_Receive(&RxID,
                  &RxLen,
                  RxData);

    if(RxID!=CAN_CMD_ID)
        return;

    switch(RxData[0])
    {
        case 0:         //停止
				{
						Seat_SetState(SEAT_IDLE);
						break;
				}

				case 1:         //位置控制
				{
						int16_t target;
						target=((int16_t)RxData[1]<<8)
									|RxData[2];
						Seat_SetTargetPosition(target);
						Seat_SetState(SEAT_POSITION);
						break;
				}

				case 2:
				{
						Seat_SetState(SEAT_HOMING);
						break;
				}
				
				case 4:
				{
						SeatProtect_Clear();
						Seat_SetState(SEAT_IDLE);
						break;
				}
				case 5:			//开启总使能
				{
						Seat_SystemEnable();
						break;
				}
				case 6:			//关闭总使能
				{
						Seat_SystemDisable();
						break;
				}
        default:
            break;
    }
}

void SeatCAN_SendStatus(void)
{
    TxData[0] = (Seat_Position >> 8) & 0xFF;
		TxData[1] = Seat_Position & 0xFF;

		TxData[2] = (Seat_Speed >> 8) & 0xFF;
		TxData[3] = Seat_Speed & 0xFF;

		TxData[4] = (Seat_PWM >> 8) & 0xFF;
		TxData[5] = Seat_PWM & 0xFF;

		TxData[6] = (uint8_t)Seat_TargetSpeed;
		TxData[7]=SeatFault;

    MyCAN_Transmit(CAN_STATUS_ID,
                   8,
                   TxData);
}