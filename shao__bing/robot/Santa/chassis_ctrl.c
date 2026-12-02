#include "chassis_ctrl.h"
#include "remote_control.h"
#include "chassis.h"
#include "usart.h"
#include "gimbal.h"
#include "gimbal_ctrl.h"
#include "ramp.h"
#include "chassis_power.h"
//#include "mpu6500.h"
#include "pid_regulator.h"
#include "motor.h"
#include "tim.h"
#include "referee_st.h"
#include <math.h>
#include "init.h"
extern volatile uint32_t judge_data_cnt;
extern RC_ctrl_t rc_ctrl;
extern float Power,Power_Buffer;
extern float powerdata[4];

ext_game_robot_state_t robo_level_DJ;
int biansu=0;

Ramp chassis_x_ramp;			//底盘x斜坡
Ramp chassis_y_ramp;			//底盘y斜坡
Ramp chassis_yaw_ramp;			//底盘yaw斜坡
Ramp chassis_Q_ramp;			//风车斜坡

PID_Regulator_t CHASSIS_FOLLOW_PID;

u8 s_yaw;

void Chassis_Ctrl_k();		//键盘控制底盘


//pid自己修改
void Chassis_Init(void)
{
	Chassis_pid_init();  
}
static float vx,vy,vyaw;

void Chassis_Ctrl(void)
{

	//遥控器数据映射到速度（底盘无头模式） 可以改CHASSIS_VX_MAX变量 控制缓冲功率不足时最大速度不同
	//前进后退
//	vx =  -(float)(rc_ctrl.rc.ch[3]) * ( CHASSIS_VX_MAX / 660.0f)* cos( (float)(gimbal_motor_info[0].angle/* -GIMBAL_OFFSET*/)/8192.0f * PI*2.0f) 
//		+(float)(rc_ctrl.rc.ch[2]) * ( CHASSIS_VX_MAX / 660.0f) * sin( -(float)(gimbal_motor_info[0].angle/* -GIMBAL_OFFSET*/)/8192.0f * PI*2.0f);
//	//左右平移		
//	vy =(float)(rc_ctrl.rc.ch[3]) * ( CHASSIS_VX_MAX / 660.0f) * sin( (float)(gimbal_motor_info[0].angle /*-GIMBAL_OFFSET*/)/8192.0f * PI*2.0f) 
//		- (float)(rc_ctrl.rc.ch[2]) * ( CHASSIS_VX_MAX / 660.0f) * cos( -(float)(gimbal_motor_info[0].angle/* -GIMBAL_OFFSET*/)/8192.0f * PI*2.0f);//全向轮步兵计算符号相反
			
	if(rc_ctrl.rc.s[1]==1)
	{
		if(vx>1)vx=1;
		if(vy>1)vy=1;
		if(vx<-1)vx=-1;
		if(vy<-1)vy=-1;
	}
	
	Chassis_Motor_Speed_Set(vx,vy,vyaw);
}




