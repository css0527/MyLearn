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


extern RC_ctrl_t rc_ctrl;

 
// extern float VYAW_VISION;
 
Ramp chassis_x_ramp;			//底盘x斜坡
Ramp chassis_y_ramp;			//底盘y斜坡
Ramp chassis_yaw_ramp;		//底盘yaw斜坡
Ramp chassis_Q_ramp;			//风车斜坡

PID_Regulator_t CHASSIS_FOLLOW_PID;

extern volatile float GYRO_YAW_ANGLE_GET_X;

extern volatile float VX_VISION,VY_VISION,VZ_VISION;

extern can_chassis_transmit_rx can_rx_data;


void Chassis_Ctrl_k();		//键盘控制底盘


//pid自己修改
void Chassis_Init(void)
{
	Chassis_pid_init();                        //底盘跟随pid
	CHASSIS_FOLLOW_PID.kp=0.002f;
	CHASSIS_FOLLOW_PID.ki=0.0f;
	CHASSIS_FOLLOW_PID.kd=0.001f;
	CHASSIS_FOLLOW_PID.componentKpMax=3.0f;
	CHASSIS_FOLLOW_PID.componentKiMax=0.5f;
	CHASSIS_FOLLOW_PID.componentKdMax=0.5f;
	CHASSIS_FOLLOW_PID.outputMax=4.0f;
	

}
extern volatile u8 gimbal_patrol_flag;                 // 云台巡逻标志 0不巡逻  1巡逻
extern volatile float v_omega_spin;   //小陀螺速度
//extern volatile u8 fire_flag;                          // 开火标志     0不开火  1开火
extern volatile u8 navigation_flag;                    // 导航标志     0不导航  1导航
extern volatile u8 Self_aiming_flag;                   // 自瞄标志     0不识别  1识别

 float vx,vy,vyaw;
 float vx_m,vy_m,vyaw_m;

//extern u8 gimbal_zero;
float omega_spin;  //   小陀螺
//int yyyyyyy;
	float kk=0.00013;  //-0.000166
extern gimbal_motor_back gimbal_motor_info[2];

void Chassis_Ctrl(void)
{ 
	
float gimbal_chassis_angle = (float)(gimbal_motor_info[0].angle)/8192.0f * PI*2.0f;
	vx = -(float)(rc_ctrl.rc.ch[3]) * ( CHASSIS_VX_MAX / 660.0f);
	vy =(float)(rc_ctrl.rc.ch[2]) * ( CHASSIS_VY_MAX / 660.0f) ;
  vyaw =(float)(rc_ctrl.rc.ch[0]) * ( CHASSIS_VYAW_MAX / 660.0f);
	
	
if (rc_ctrl.rc.s[1] == 1 && navigation_flag == 0)  //头部巡逻模式
{
	


//vx_m = -vx * cos((float)(gimbal_motor_info[0].angle)/8192.0f * PI*2.0f+kk*gimbal_motor_info[0].raw_rate	) +vy * sin( (float)(gimbal_motor_info[0].angle)/8192.0f * PI*2.0f+kk*gimbal_motor_info[0].raw_rate	);
//vy_m = vx * sin((float)(gimbal_motor_info[0].angle )/8192.0f * PI*2.0f+kk*gimbal_motor_info[0].raw_rate) +vy * cos( (float)(gimbal_motor_info[0].angle)/8192.0f * PI*2.0f+kk*gimbal_motor_info[0].raw_rate	);
vx_m=0;
vy_m=0;
if(v_omega_spin==0)v_omega_spin=3;
	vyaw_m =v_omega_spin;
//	vyaw_m=0;
if(Self_aiming_flag==1)vyaw_m=3.5;//3
//    //小陀螺速度
    

    Chassis_Motor_Speed_Set(vx_m, vy_m, vyaw_m);
}

else if (rc_ctrl.rc.s[1] ==1  && navigation_flag== 1){

  // 激光雷达导航速度    //速度是给反了，无所谓，后期调回来
    vx = -VX_VISION*4.0f; // 激光雷达提供的机器人 x 方向速度
    vy = -VY_VISION*4.0f; // 激光雷达提供的机器人y 方向速度
	
	
vx_m = -vx * cos((float)(gimbal_motor_info[0].angle)/8192.0f * PI*2.0f+kk*gimbal_motor_info[0].raw_rate	) +vy * sin( (float)(gimbal_motor_info[0].angle)/8192.0f * PI*2.0f+kk*gimbal_motor_info[0].raw_rate	);
vy_m = vx * sin((float)(gimbal_motor_info[0].angle )/8192.0f * PI*2.0f+kk*gimbal_motor_info[0].raw_rate) +vy * cos( (float)(gimbal_motor_info[0].angle)/8192.0f * PI*2.0f+kk*gimbal_motor_info[0].raw_rate	);

	vyaw_m=2;
//vyaw_m=0;
//   	vyaw_m=1;
//vyaw_m= Chassis_Follow();
	
Chassis_Motor_Speed_Set(vx_m,vy_m,vyaw_m);
//	
}
else {

vx_m = -vx * cos((float)(gimbal_motor_info[0].angle)/8192.0f * PI*2.0f+kk*gimbal_motor_info[0].raw_rate	) +vy * sin( (float)(gimbal_motor_info[0].angle)/8192.0f * PI*2.0f+kk*gimbal_motor_info[0].raw_rate	);
vy_m = vx * sin((float)(gimbal_motor_info[0].angle )/8192.0f * PI*2.0f+kk*gimbal_motor_info[0].raw_rate) +vy * cos( (float)(gimbal_motor_info[0].angle)/8192.0f * PI*2.0f+kk*gimbal_motor_info[0].raw_rate	);

//	vx_m = -vx * cos( (float)(gimbal_motor_info[0].angle)/8192.0f * PI*2.0f-PI) + vy * sin( -(float)(gimbal_motor_info[0].angle)/8192.0f * PI*2.0f-PI);
//	vy_m = vx * sin( (float)(gimbal_motor_info[0].angle )/8192.0f * PI*2.0f-PI) -vy * cos( -(float)(gimbal_motor_info[0].angle)/8192.0f * PI*2.0f-PI);
//	
//	  vx_m = -vy * cos(GYRO_YAW_ANGLE_GET_X * (PI / 180.0f))+vx * sin(GYRO_YAW_ANGLE_GET_X * (PI / 180.0f));
//    vy_m = vy * sin(GYRO_YAW_ANGLE_GET_X * (PI / 180.0f))- vx * cos(GYRO_YAW_ANGLE_GET_X * (PI / 180.0f));



	vyaw_m=0;
// vyaw_m= Chassis_Follow();

	if (rc_ctrl.rc.s[1] ==3) vyaw_m=3; 

//vx_m=vx;
//vy_m=vy;


Chassis_Motor_Speed_Set(vx_m,vy_m,vyaw_m);

}

}

//底盘跟随（云台）
float Chassis_Follow( void)
{
	if( gimbal_motor_info[0].angle > CHASSIS_FOLLOW_ANGLE_ALLOWANCE || gimbal_motor_info[0].angle < -CHASSIS_FOLLOW_ANGLE_ALLOWANCE)		
	{	
		while(ABS(gimbal_motor_info[0].angle)>8192)
		{
		if(gimbal_motor_info[0].angle<0)
				gimbal_motor_info[0].angle+=8192;
		if(gimbal_motor_info[0].angle>8192)
				gimbal_motor_info[0].angle-=8192;
		}
//		if(RC_Key_Read(RC_KEY_F)!=1)
//		{
//			CHASSIS_FOLLOW_PID.ref=0;
//			CHASSIS_FOLLOW_PID.fdb=gimbal_motor_info[0].angle;
//			PID_Calc(&CHASSIS_FOLLOW_PID);
//			return CHASSIS_FOLLOW_PID.output;
//		}
	}

	return 0.0f;
}
