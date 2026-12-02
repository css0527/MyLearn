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
#include "gimbal_ctrl.h"
#include "gimbal.h"
#include "remote_control.h"
// #include "judge_19_data.h"
#include "chassis_ctrl.h"
#include "usart.h"
// #include "report.h"
#include "motor.h"
#include "niming.h"
#include "st_version.h"

extern RC_ctrl_t rc_ctrl;
float pitch_changes, yaw_change;
float pitch_channel, yaw_channel;
extern gimbal_motor_back gimbal_motor_info[2];
void Gimbal_Init(void)
{
    remote_control_init();
    Gimbal_pid_init();
}

void Gimbal_Ctrl(void)
{
    Version_Data_Send(); // 串口发送给视觉 yaw，pitch
    if (rc_ctrl.rc.s[0] == 2 || rc_ctrl.rc.s[0] == 3 || rc_ctrl.rc.s[0] == 1) // 遥控器控制云台
    { 
        gimbal_remote_control_init();            
        gimbal_remote_control_limit();
//			if(GYRO_YAW_ANGLE_GET_X!=0)
        Gimbal_Motor_remote_Speed_Set();
    }
}

void gimbal_remote_control_init(void)
{
    rc_deadband_limit(rc_ctrl.rc.ch[0], yaw_channel, 15);
    rc_deadband_limit(rc_ctrl.rc.ch[1], pitch_channel, 15);
    
    pitch_changes = (pitch_channel) * (1.0f / 660.0f);
    yaw_change = -(yaw_channel) * (0.3f / 660.0f);
    
    if (yaw_change > YAW_CHANGEMAX) yaw_change = YAW_CHANGEMAX;
    if (yaw_change < -YAW_CHANGEMAX) yaw_change = -YAW_CHANGEMAX;
    if (pitch_changes > PITCH_CHANGEMAX) pitch_changes = PITCH_CHANGEMAX;
    if (pitch_changes < -PITCH_CHANGEMAX) pitch_changes = -PITCH_CHANGEMAX;
}

void gimbal_remote_control_limit(void)
{
    gimbal_motor_info[0].angle_set += yaw_change; // 让 yaw_motor_pos 累积 yaw_change
    
    if (gimbal_motor_info[1].real_angle > PITCH_LIMIT_DOWN && gimbal_motor_info[1].real_angle < PITCH_LIMIT_UP)
    {
        gimbal_motor_info[1].angle_set += pitch_changes;
    }
    else if (gimbal_motor_info[1].real_angle < PITCH_LIMIT_DOWN && pitch_changes > 0)
    {
        gimbal_motor_info[1].angle_set += pitch_changes;
    }
    else if (gimbal_motor_info[1].real_angle > PITCH_LIMIT_UP && pitch_changes < 0)
    {
        gimbal_motor_info[1].angle_set += pitch_changes;
    }
		if(gimbal_motor_info[1].angle_set>=1)gimbal_motor_info[1].angle_set=1;
		if(gimbal_motor_info[1].angle_set<=-17)gimbal_motor_info[1].angle_set=-17;
}