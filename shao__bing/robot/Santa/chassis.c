#include "chassis.h"
#include "chassis.h"
#include "can.h"
#include "usart.h"
#include "chassis_power.h"
#include "pid_regulator.h"
#include "referee_st.h"
#include "bsp_buzzer.h"
#include "remote_control.h"
#include "motor.h"
#include "detect_task.h"
#include "chassis_ctrl.h"

PID_Regulator_t CHASSIS_SPD_PID[4];
chassis_motor_back chassis_motor_info[4];
float powerdata[4];

void Chassis_pid_init(void)
{
	u8 t;
	for( t = 0; t < 4; ++t)
	{	
		CHASSIS_SPD_PID[t].kp=4.0f;
		CHASSIS_SPD_PID[t].ki=0.0f;
		CHASSIS_SPD_PID[t].kd=0.0f;
		CHASSIS_SPD_PID[t].componentKpMax=10000;
		CHASSIS_SPD_PID[t].componentKiMax=3000;
		CHASSIS_SPD_PID[t].componentKdMax=0;
		CHASSIS_SPD_PID[t].outputMax=13000;
		
		chassis_motor_info[t].angle 	= 0;
		chassis_motor_info[t].angle_set = 0;
	}	
}

float chassis_spd[4];

void Chassis_Motor_Speed_Set(float vx,float vy,float vyaw)
{
	short pid_out[4];
	u8 t;
	u8 tt;
	u8 canbuf[8];
	
	chassis_spd[3] =   vy - vx + vyaw * ( CHASSIS_A + CHASSIS_B);			//右前
	chassis_spd[2] =   vy + vx + vyaw * ( CHASSIS_A + CHASSIS_B);			//左前
	chassis_spd[1] = -(vy - vx - vyaw * ( CHASSIS_A + CHASSIS_B));			//左后
	chassis_spd[0] = -(vy + vx - vyaw * ( CHASSIS_A + CHASSIS_B));			//右后

		
	//控制信息
	for( t = 0; t < 4; ++t)
	{
		chassis_spd[t] = chassis_spd[t] * 2 * 19 * 60;			//速度转化为转速
	}
			for( t = 0; t < 4; ++t){
					CHASSIS_SPD_PID[t].fdb=chassis_motor_info[t].rpm;
					CHASSIS_SPD_PID[t].ref=chassis_spd[t];
					PID_Calc(&CHASSIS_SPD_PID[t]);

					pid_out[t] = CHASSIS_SPD_PID[t].output;		
					chassis_motor_info[t].angle_set = chassis_motor_info[t].angle;
		}
			
	
	canbuf[0] = pid_out[0] >> 8;
	canbuf[1] = pid_out[0];
	canbuf[2] = pid_out[1] >> 8;
	canbuf[3] = pid_out[1];
	canbuf[4] = pid_out[2] >> 8;
	canbuf[5] = pid_out[2];
	canbuf[6] = pid_out[3] >> 8;
	canbuf[7] = pid_out[3];

	CAN1_Send_Msg( 0x200, canbuf, 8);		//发送数据

}

void Get_Chassis_Motor_Info( uint32_t motor_id, u8 *canbuf_receive)
{
	static u32 cnt = 0;
	short diff;
	
	if( (motor_id - 0x201 >= 0) && (motor_id - 0x201 < 4))
	{
//		chassis_offline_cnt[motor_id - 0x201] = 0;		//电机掉线检测计数清零
		
		chassis_motor_info[motor_id - 0x201].last_real_angle = chassis_motor_info[motor_id - 0x201].real_angle;			//保存上次角度
		
		//读取当前信息
		chassis_motor_info[motor_id - 0x201].real_angle 	= canbuf_receive[0] << 8 | canbuf_receive[1];
		chassis_motor_info[motor_id - 0x201].rpm 			= (signed short)(canbuf_receive[2] << 8 | canbuf_receive[3]);
		chassis_motor_info[motor_id - 0x201].real_current 	= (signed short)(canbuf_receive[4] << 8 | canbuf_receive[5]);
		chassis_motor_info[motor_id - 0x201].temperature 	= canbuf_receive[6];
		
		chassis_motor_info[motor_id - 0x201].current 		= (float)chassis_motor_info[motor_id - 0x201].real_current / 819.2f;
		
		
		//过零点处理
		diff = chassis_motor_info[motor_id - 0x201].real_angle - chassis_motor_info[motor_id - 0x201].last_real_angle;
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

		
		//角度积分
		chassis_motor_info[motor_id - 0x201].angle += diff;
		detect_hook(CHASSIS_MOTOR1_TOE + motor_id-0x201);
	}
	
}
