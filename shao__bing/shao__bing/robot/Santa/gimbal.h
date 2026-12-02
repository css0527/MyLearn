#ifndef GIMBAL_H_INCLUDED
#define GIMBAL_H_INCLUDED

#include "struct_typedef.h"
#include "pid_st.h"
#include "pid_regulator.h"
//步兵3
#define GIMBAL_YAW_OFFSET  	7923	//零点//定义的车的前面
#define GIMBAL_PITCH_OFFSET	5900		//零点


typedef struct
{
	u16 real_angle;						//实际角度，一圈8192
	signed short rpm;
	signed short real_current;
	u8 temperature;
	
	
	u16 last_real_angle;				//上次实际角度
	int angle;							//处理后角度值
	
	int last_angle;
	
	int angle_set;						//设定角度，一圈8192
	
} motor_back;
void yaw_zijian(void);

void Gimbal_pid_init(void);
void Gimbal_Motor_Speed_Set( float yaw_motor_pos, float pitch_motor_pos);			//设置两个云台电机的位置

void Get_Bodang(u32 motor_id, u8 *canbuf_receive);
void Get_yuntai(u32 motor_id, u8 *canbuf_receive);
void gimbal_CAN(void);
void zijian_pitch_and_yaw(void);
void get_first_angle(void);
void jiaozhun_gryp(void);
void pitch_run(void);
void yaw_run(void);
extern PID_Regulator_t PITCH_SPD_PID,YAW_SPD_PID;
extern PID_Regulator_t PITCH_POS_PID,YAW_POS_PID;
extern PID_Regulator_t PITCH_POS_VISION_PID,YAW_POS_VISION_PID;

extern pid_t gimbal_pitch_spd_pid,gimbal_yaw_spd_pid;
extern pid_t gimbal_pitch_pos_pid,gimbal_yaw_pos_pid;
void Get_Mocha(u32 motor_id, u8 *canbuf_receive);
extern int mode_flag;
extern float pitch_test,yaw_test; 
extern float last_num,last_pos;
#endif // GIMBAL_H_INCLUDED
