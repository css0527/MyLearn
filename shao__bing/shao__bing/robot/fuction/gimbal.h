#ifndef GIMBAL_H_INCLUDED
#define GIMBAL_H_INCLUDED

#include "struct_typedef.h"
#include "pid_st.h"
#include "pid_regulator.h"

#define GIMBAL_YAW_OFFSET  	7923//零点
#define GIMBAL_PITCH_OFFSET	575		//零点

#define PATROL_GIMBAL_YAW_LIMIT_LEFT  	-1448             //巡航时，左侧限位                  angle
#define PATROL_GIMBAL_YAW_LIMIT_RIGHT	1448 	         //巡航时，右侧限位 

#define GIMBAL_YAW_MID                    0
#define GIMBAL_PITCH_MID                  0




#define PATROL_GIMBAL_PITCH_LIMIT_UP	-550                //巡航时，上侧限位
#define PATROL_GIMBAL_PITCH_LIMIT_DOWN 350                //巡航时，下侧限位

typedef struct
{
	//实际角度
	u16 real_angle;
	u16 last_real_angle;
							
	signed short real_current;		//实际转矩电流
	signed short set_current;		//给定转矩电流
	
	int angle;						//处理后角度，一圈8192
	int last_angle;	
	float raw_rate;					//转速（两次接收角度差）
		
	float angle_set;					//设定角度，一圈8192
	
} gimbal_motor_back;


void Gimbal_pid_init(void);


void Gimbal_no_navigation_ctrl();	//云台无导航控制
void Gimbal_navigation_ctrl(); //云台导航控制

//void Gimbal_Motor_remote_Speed_Set(float yaw_angle_set, float pitch_angle_set);		 //usb遥控器控制云台转速	
void init_gryo();

void Gimbal_Motor_Control();//云台总控制函数
void Get_Gimbal_6020_Motor_Info( u32 motor_id, u8 *canbuf_receive);
void Get_Gimbal_4310_Motor_Info(u32 motor_id, u8 *canbuf_receive);


extern PID_Regulator_t PITCH_SPD_PID,YAW_SPD_PID;
extern PID_Regulator_t PITCH_POS_PID,YAW_POS_PID;
extern PID_Regulator_t PITCH_POS_VISION_PID,YAW_POS_VISION_PID;

extern pid_t gimbal_pitch_spd_pid,gimbal_yaw_spd_pid;
extern pid_t gimbal_pitch_pos_pid,gimbal_yaw_pos_pid;
extern gimbal_motor_back gimbal_motor_info[2];
extern int mode_flag;
extern float pitch_test,yaw_test; 
extern float last_num,last_pos;
float change_angle_to_180(float angle);   
float change_angle_to_360(float angle);

void Gimbal_Motor_remote_Speed_Set();

float Normalize_Angle_Error_360(float target, float current);
float Normalize_Angle_Error_180(float target, float current);
#endif // GIMBAL_H_INCLUDED
