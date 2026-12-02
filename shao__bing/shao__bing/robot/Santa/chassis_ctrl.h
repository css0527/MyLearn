#ifndef CHASSIS_CTRL_H_INCLUDED
#define CHASSIS_CTRL_H_INCLUDED

#include "struct_typedef.h"
#include "pid_regulator.h"

//以下宏定义跟底盘速度有关系，自己测试修改（盲调自己看感觉吧）

#define CHASSIS_VX_MAX 		4.5f				//x轴速度最大值
#define CHASSIS_VY_MAX 		4.5f				//y轴速度最大值
#define CHASSIS_VYAW_MAX	4.0f  				//旋转速度最大值
#define CHASSIS_A			0.3f				//底盘宽度
#define CHASSIS_B			0.3f				//底盘长度


void Chassis_Init(void);		//底盘初始化
void Chassis_Ctrl(void);		//底盘控制


extern PID_Regulator_t CHASSIS_FOLLOW_PID;

#endif // CHASSIS_H_INCLUDED
