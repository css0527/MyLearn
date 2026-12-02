#include "shoot_fric.h"
#include "ammunition_feed.h"
#include "can.h"
#include "pid_regulator.h"
#include "remote_control.h"
#include "motor.h"
#include "referee_st.h"
ammunition_motor_back shoot_motor_info[2];
PID_Regulator_t SHOOT_SPD_PID[2];
extern Game_info game_info;
extern RC_ctrl_t rc_ctrl;
extern Game_info game_info;						//裁判系统数据
void Shoot_fric_pid_init(void)
{
	u8 t;
	for( t = 0; t < 2; ++t)
	{	
		SHOOT_SPD_PID[t].kp=3.0f;
		SHOOT_SPD_PID[t].ki=0.0f;
		SHOOT_SPD_PID[t].kd=0.2f;
		SHOOT_SPD_PID[t].componentKpMax=10000;
		SHOOT_SPD_PID[t].componentKiMax=3000;
		SHOOT_SPD_PID[t].componentKdMax=0;
		SHOOT_SPD_PID[t].outputMax=13000;
		
		shoot_motor_info[t].angle 	= 0;
		shoot_motor_info[t].angle_set = 0;
	}
}
int shoot_spd;
u8 shoot_cnt;
void Shoot_fric_Ctrl(void)
{
	// 	if(rc_ctrl.rc.s[0] == 3||rc_ctrl.rc.s[0] == 1)
	// 	{		//	升级弹速
	// 		if(game_info.game_robot_state.shooter_id1_17mm_speed_limit == 15)
	// 			{
	// 						shoot_spd=4230;
	// 			}
	// 		if(game_info.game_robot_state.shooter_id1_17mm_speed_limit == 18)
	// 			{
	// 						shoot_spd=4765;
	// 			}
	// 		if(game_info.game_robot_state.shooter_id1_17mm_speed_limit == 22)
	// 			{
	// 						shoot_spd=5300;
	// 			}
	// 		if(game_info.game_robot_state.shooter_id1_17mm_speed_limit == 30)
	// 			{
	// 						shoot_spd=6850;
	// 			}	
	// 	}
	// else
	// 	shoot_spd=0;
	if(rc_ctrl.rc.s[0] == 3||rc_ctrl.rc.s[0] == 1)
		{
			
			shoot_spd=6900;
			if(game_info.shoot_data.bullet_speed>24.5)shoot_cnt++;
			if(shoot_cnt>=10)shoot_spd=6300;
		}
	else
		shoot_spd=0;
	Shoot_Speed_Set(shoot_spd);
}

	u8 shoot_canbuf[8];
void Shoot_Speed_Set(int shoot_spd)
{
	short pid_out[2];

	
	SHOOT_SPD_PID[0].fdb=shoot_motor_info[0].rpm;
	SHOOT_SPD_PID[0].ref=shoot_spd;
	PID_Calc(&SHOOT_SPD_PID[0]);
	pid_out[0]=SHOOT_SPD_PID[0].output;
	SHOOT_SPD_PID[1].fdb=shoot_motor_info[1].rpm;
	SHOOT_SPD_PID[1].ref=-shoot_spd;
	PID_Calc(&SHOOT_SPD_PID[1]);
	pid_out[1]=SHOOT_SPD_PID[1].output;
	shoot_canbuf[0]=pid_out[0]>>8;
	shoot_canbuf[1]=pid_out[0];
	shoot_canbuf[2]=pid_out[1]>>8;
	shoot_canbuf[3]=pid_out[1];
	shoot_canbuf[4]=0;
	shoot_canbuf[5]=0;
	shoot_canbuf[6]=0;
	shoot_canbuf[7]=0;
	

	
//	CAN2_Send_Msg(0x1ff,canbuf,8);
	
}



void Get_Shoot_Motor_Info( uint32_t motor_id, u8 *canbuf_receive)
{
	static u32 cnt = 0;
	short diff;
	
	if( motor_id-0x200>4&& motor_id-0x200<7)

	{
		shoot_motor_info[motor_id - 0x205].last_real_angle = shoot_motor_info[motor_id - 0x201].real_angle;			//保存上次角度
		
		//读取当前信息
		shoot_motor_info[motor_id - 0x205].real_angle 	= canbuf_receive[0] << 8 | canbuf_receive[1];
		shoot_motor_info[motor_id - 0x205].rpm 			= (signed short)(canbuf_receive[2] << 8 | canbuf_receive[3]);
		shoot_motor_info[motor_id - 0x205].real_current 	= (signed short)(canbuf_receive[4] << 8 | canbuf_receive[5]);
		shoot_motor_info[motor_id - 0x205].temperature 	= canbuf_receive[6];
				
		//过零点处理
		diff = shoot_motor_info[motor_id - 0x201-2].real_angle - shoot_motor_info[motor_id - 0x201-2].last_real_angle;
		if( diff > 7500)
		{
			diff = -(8192 - diff);
		}
		else if( diff < -7500)
		{
			diff = (8192 + diff);
		}
		
		
		//排除第一次的数据	
		if( cnt == 0)
			diff = 0;				
		++cnt;	
		
		ammunition_motor_info.last_angle = ammunition_motor_info.angle;
		
		ammunition_motor_info.angle += diff;
   
		
		
	}
	
}
