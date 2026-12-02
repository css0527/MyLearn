#ifndef __MOTOR_H
#define __MOTOR_H
#include "struct_typedef.h"

//向上云台云台C板发来的控制数据    
typedef struct
{
	int16_t pitch;						//遥控器摇杆-660~660
	int16_t yaw;					     	//遥控器摇杆-660~660
	int8_t s[2];						//遥控器拨杆1 3 2
	fp32 muzzle_heat1;				    //枪口热量
	int8_t muzzle_heat2;				//枪口热量
	
}can_chassis_transmit_t;

typedef struct
{
	int16_t muzzle_heat1;			//枪管1剩余热量
	int16_t muzzle_heat2;			//枪管2剩余热量
	float ins_yaw;					//底盘的yaw陀螺仪值
	
}can_chassis_transmit_rx;

union INS_union//共用体
{
	float a;
	char b[4];
};
typedef enum
{
	  CAN_C_ID = 0x100,
    CAN_CHASSIS_ALL_ID = 0x200,
    CAN_3508_M1_ID = 0x201,
    CAN_3508_M2_ID = 0x202,
    CAN_3508_M3_ID = 0x203,
    CAN_3508_M4_ID = 0x204,

	  CAN_DAMIAO4310_YAW_ID = 0x301,
    CAN_YAW_MOTOR_ID = 0x205,
    CAN_PIT_MOTOR_ID = 0x206,
    CAN_TRIGGER_MOTOR_ID = 0x207,
    CAN_GIMBAL_ALL_ID = 0x1FF,

} can_msg_id_e;

void CAN1_Send_Msg( uint32_t stdid, u8 *msg, u8 len);
void CAN2_Send_Msg( uint32_t stdid, u8 *msg, u8 len);
void CAN_cmd_chassis_C(can_chassis_transmit_t can_transmit_data);
void Get_C_Motor_Info( uint32_t motor_id, u8 *canbuf_receive);
#endif

