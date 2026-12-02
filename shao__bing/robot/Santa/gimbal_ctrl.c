#include "gimbal_ctrl.h"
#include "gimbal.h"
#include "remote_control.h"
//#include "judge_19_data.h"
#include "chassis_ctrl.h"
#include "usart.h"
//#include "report.h"

int VISION_YAW=0,VISION_PITCH=0,VISION_YAW_LAST=0,VISION_PITCH_LAST=0;
int v_yaw_change,v_pitch_change;
extern RC_ctrl_t rc_ctrl;
extern float last_pos;
extern TIM_HandleTypeDef htim1;
//int gimbal_motor_info[1].angle_set =5900;
/**
  * @brief          遥控器的死区判断，因为遥控器的拨杆在中位的时候，不一定为0，
  * @param          输入的遥控器值
  * @param          输出的死区处理后遥控器值
  * @param          死区值
  */
#define rc_deadband_limit(input, output, dealine)        \
    {                                                    \
        if ((input) > (dealine) || (input) < -(dealine)) \
        {                                                \
            (output) = (input);                          \
        }                                                \
        else                                             \
        {                                                \
            (output) = 0;                                \
        }                                                \
    }

 extern u8 zi_jian;
void Gimbal_Init(void)
{
	Gimbal_pid_init();
	get_first_angle();
}
extern u8 yaw_ready,pitch_ready;
void Gimbal_ctrl(void)
{
	
//	 zijian_pitch_and_yaw();
//   jiaozhun_gryp();
	 yaw_run();
	 pitch_run();
		
		
	
//	
//	yaw_run();
//	pitch_run();
//	
	gimbal_CAN();
	
}



