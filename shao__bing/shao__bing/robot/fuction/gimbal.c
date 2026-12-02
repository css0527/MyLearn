#include "gimbal.h"
#include "can.h"
// #include "report.h"
#include "pid_regulator.h"
#include "motor.h"
#include "remote_control.h"
// #include "BMI088.h"
#include "gyro.h"
#include "detect_task.h"
#include "st_version.h"
#include "usb_task.h"
#include "bsp_usart.h"
#include "math.h"
#include "cmsis_os.h"
#include "pid.h"
extern u8 ammunition_canbuf[8];
extern u8 shoot_canbuf[8];

extern volatile float PITCH_VISION_LAST, YAW_VISION_LAST;

//int buff_auto_status = 0; // 自瞄模式 风车1，装甲0	static
//extern int buff_fire;	  // 开火标志
float pitch_temp, yaw_temp;
/******************************************pid结构体定义******************************************************/
PID_Regulator_t PITCH_SPD_PID, YAW_SPD_PID;
PID_Regulator_t PITCH_POS_PID, YAW_POS_PID;
PID_Regulator_t PITCH_SPD_VISION_PID, YAW_SPD_VISION_PID,YAW_SPD_PATROL_PID,PITCH_SPD_PATROL_PID;
PID_Regulator_t PITCH_POS_VISION_PID, YAW_POS_VISION_PID,YAW_POS_PATROL_PID,PITCH_POS_PATROL_PID;

PID_Regulator_t  YAW_SPD_VISION_NEAR_PID;
PID_Regulator_t  YAW_POS_VISION_NEAR_PID;

PID_Regulator_t  PITCH_SPD_VISION_NEAR_PID;
PID_Regulator_t  PITCH_POS_VISION_NEAR_PID;

PID_Regulator_t PITCH_SPD_NAVAGATION_PID,YAW_SPD_NAVAGATION_PID;
PID_Regulator_t PITCH_POS_NAVAGATION_PID,YAW_POS_NAVAGATION_PID;
/****************************************未识别到巡逻模式变量*************************************************** */
//u8 gimbal_zero;

float patrol_yaw_set = 0;	// yaw轴巡逻目标
float patrol_pitch_set = 0; // pitch轴巡逻目标
//int patrol_yaw_cnt = 0;		// yaw轴巡逻计数
//int patrol_pitch_cnt = 0;	// pitch轴巡逻计数

/**********************************C板板载陀螺仪*******************************/
extern volatile float GYRO_YAW_ANGLE_GET_X, GYRO_G_Z_XHH;
extern volatile float GYRO_PITCH_ANGLE_GET_X, GYRO_G_X_XHH;

extern fp32 angles_in_radians[3];

int distinguish = 0; // 是否识别到装甲板
gimbal_motor_back gimbal_motor_info[2];
extern int VISION_CNT;
//short GIMBAL_CNT[2] = {0};
//short gimbal_direction[2] = {1, 1};
extern RC_ctrl_t rc_ctrl;
//extern volatile float mygetqval[9]; // 用于存放传感器转换结果的数组

extern volatile float PITCH_VISION, YAW_VISION,DISTENCE;

float time1 = 0;
float time2 = 0;
 
//pid_type_def pitch_pid_pos,pitch_pid_spd; //pitch的pid结构体
//pid_type_def yaw_pid_pos,yaw_pid_spd;

//const fp32 PITCH_PID_POS[3]={1,0.04,0};
//const fp32 PITCH_PID_SPD[3]={1,0,0};

//const fp32 YAW_PID_POS[3]={1,0.04,0};
//const fp32 YAW_PID_SPD[3]={1,0,0};

void Gimbal_pid_init(void)
{
		/************************************遥控器控制云台pid*******************************************************/
	// 遥控器模式云台yaw轴pid
	YAW_SPD_PID.kp = 0.10; // 速度环pid参数    15        //自己调pid还有正负号问题               //80.5
	YAW_SPD_PID.ki = 0.00f;
	YAW_SPD_PID.kd = 0.00f;
	YAW_SPD_PID.componentKpMax = 25000.0f;
	YAW_SPD_PID.componentKiMax = 6000.0f;
	YAW_SPD_PID.componentKdMax = 6000.0f;
	YAW_SPD_PID.outputMax = 12000.0f;

	YAW_POS_PID.kp = 38.00f; // 位置环pid参数                           //60.5
	YAW_POS_PID.ki = 0.02f;
	YAW_POS_PID.kd = 0.02f;
	YAW_POS_PID.componentKpMax = 10000.0f;
	YAW_POS_PID.componentKiMax = 10.0f;
	YAW_POS_PID.componentKdMax = 6000.0f;
	YAW_POS_PID.outputMax = 10000.0f;
	// 遥控器模式云台pitch轴pid
	PITCH_SPD_PID.kp = 40.0f; // 速度环pid参数
	PITCH_SPD_PID.ki = 0.01f;
	PITCH_SPD_PID.kd = 0.005f;
	PITCH_SPD_PID.componentKpMax = 25000.0f;
	PITCH_SPD_PID.componentKiMax = 6000.0f;
	PITCH_SPD_PID.componentKdMax = 6000.0f;
	PITCH_SPD_PID.outputMax = 12000.0f;

	PITCH_POS_PID.kp = 65.5f; // 位置环pid参数
	PITCH_POS_PID.ki = 0.2f;
	PITCH_POS_PID.kd = 0.1f;
	PITCH_POS_PID.componentKpMax = 10000.0f;
	PITCH_POS_PID.componentKiMax = 6000.0f;
	PITCH_POS_PID.componentKdMax = 6000.0f;
	PITCH_POS_PID.outputMax = 10000.0f;
	/************************************巡逻云台pid*******************************************************/
	// 巡逻模式云台yaw轴pid          //
	YAW_SPD_PATROL_PID.kp = 0.10f; 
	YAW_SPD_PATROL_PID.ki = 0.0025f;
	YAW_SPD_PATROL_PID.kd = 0.00f;
	YAW_SPD_PATROL_PID.componentKpMax = 25000.0f;
	YAW_SPD_PATROL_PID.componentKiMax = 6000.0f;
	YAW_SPD_PATROL_PID.componentKdMax = 6000.0f;
	YAW_SPD_PATROL_PID.outputMax = 12000.0f;

	YAW_POS_PATROL_PID.kp = 45.00f;
	YAW_POS_PATROL_PID.ki = 0.1f;
	YAW_POS_PATROL_PID.kd = 0.0f;
	YAW_POS_PATROL_PID.componentKpMax = 10000.0f;
	YAW_POS_PATROL_PID.componentKiMax = 6000.0f;
	YAW_POS_PATROL_PID.componentKdMax = 6000.0f;
	YAW_POS_PATROL_PID.outputMax = 10000.0f;
	// 巡逻模式视觉识别到云台pitch轴pid  //在巡逻
	PITCH_SPD_PATROL_PID.kp = 40.0f; 
	PITCH_SPD_PATROL_PID.ki = 0.01f;
	PITCH_SPD_PATROL_PID.kd = 0.005f;
	PITCH_SPD_PATROL_PID.componentKpMax = 25000.0f;
	PITCH_SPD_PATROL_PID.componentKiMax = 6000.0f;
	PITCH_SPD_PATROL_PID.componentKdMax = 6000.0f;
	PITCH_SPD_PATROL_PID.outputMax = 12000.0f;

	PITCH_POS_PATROL_PID.kp = 65.5f; 
	PITCH_POS_PATROL_PID.ki = 0.2f;
	PITCH_POS_PATROL_PID.kd = 0.1f;
	PITCH_POS_PATROL_PID.componentKpMax = 10000.0f;
	PITCH_POS_PATROL_PID.componentKiMax = 6000.0f;
	PITCH_POS_PATROL_PID.componentKdMax = 6000.0f;
	PITCH_POS_PATROL_PID.outputMax = 10000.0f;
	
		/*****************************	视觉pid  **************************************************************/
      
	YAW_SPD_VISION_PID.kp = 0.06f;   //0.0699999928
	YAW_SPD_VISION_PID.ki = 0.00f;  //0.00109999999
	YAW_SPD_VISION_PID.kd = 0.0f;
	YAW_SPD_VISION_PID.componentKpMax = 25000.0f;
	YAW_SPD_VISION_PID.componentKiMax = 6000.0f;
	YAW_SPD_VISION_PID.componentKdMax = 6000.0f;
	YAW_SPD_VISION_PID.outputMax = 12000.0f;

	YAW_POS_VISION_PID.kp = 28.0f;
	YAW_POS_VISION_PID.ki = 0.02f;
	YAW_POS_VISION_PID.kd = 0.02f;
	YAW_POS_VISION_PID.componentKpMax = 10000.0f;
	YAW_POS_VISION_PID.componentKiMax = 6000.0f;
	YAW_POS_VISION_PID.componentKdMax = 6000.0f;
	YAW_POS_VISION_PID.outputMax = 10000.0f;
	
	
	YAW_SPD_VISION_NEAR_PID.kp = 0.06f;   //0.0699999928
	YAW_SPD_VISION_NEAR_PID.ki = 0.00f;  //0.00109999999
	YAW_SPD_VISION_NEAR_PID.kd = 0.0f;
	YAW_SPD_VISION_NEAR_PID.componentKpMax = 25000.0f;
	YAW_SPD_VISION_NEAR_PID.componentKiMax = 6000.0f;
	YAW_SPD_VISION_NEAR_PID.componentKdMax = 6000.0f;
	YAW_SPD_VISION_NEAR_PID.outputMax = 12000.0f;

	YAW_POS_VISION_NEAR_PID.kp = 10.0f;
	YAW_POS_VISION_NEAR_PID.ki = 0.02f;
	YAW_POS_VISION_NEAR_PID.kd = 0.02f;
	YAW_POS_VISION_NEAR_PID.componentKpMax = 10000.0f;
	YAW_POS_VISION_NEAR_PID.componentKiMax = 6000.0f;
	YAW_POS_VISION_NEAR_PID.componentKdMax = 6000.0f;
	YAW_POS_VISION_NEAR_PID.outputMax = 10000.0f;
	
	
	// 自瞄云台pitch轴pid  
	PITCH_SPD_VISION_PID.kp = 30.0f;    //16.0
	PITCH_SPD_VISION_PID.ki = 0.8f;    //0.01
	PITCH_SPD_VISION_PID.kd = 0.00f;
	PITCH_SPD_VISION_PID.componentKpMax=2500.0f;
	PITCH_SPD_VISION_PID.componentKiMax=6000.0f;
	PITCH_SPD_VISION_PID.componentKdMax=8000.0f;
	PITCH_SPD_VISION_PID.outputMax=16000.0f;	

	PITCH_POS_VISION_PID.kp = 70.0f; //15.8
	PITCH_POS_VISION_PID.ki = 0.5f; // 0.3
	PITCH_POS_VISION_PID.kd = 0.0f;   // 10
	PITCH_POS_VISION_PID.componentKpMax=10000.0f;
	PITCH_POS_VISION_PID.componentKiMax=6000.0f;
	PITCH_POS_VISION_PID.componentKdMax=8000.0f;
	PITCH_POS_VISION_PID.outputMax=16000.0f;
	
	PITCH_SPD_VISION_NEAR_PID.kp = 30.0f;    //16.0
	PITCH_SPD_VISION_NEAR_PID.ki = 0.8f;    //0.01
	PITCH_SPD_VISION_NEAR_PID.kd = 0.00f;
	PITCH_SPD_VISION_NEAR_PID.componentKpMax=2500.0f;
	PITCH_SPD_VISION_NEAR_PID.componentKiMax=6000.0f;
	PITCH_SPD_VISION_NEAR_PID.componentKdMax=8000.0f;
	PITCH_SPD_VISION_NEAR_PID.outputMax=16000.0f;	

	PITCH_POS_VISION_NEAR_PID.kp = 70.0f; //15.8
	PITCH_POS_VISION_NEAR_PID.ki = 0.5f; // 0.3
	PITCH_POS_VISION_NEAR_PID.kd = 0.0f;   // 10
	PITCH_POS_VISION_NEAR_PID.componentKpMax=10000.0f;
	PITCH_POS_VISION_NEAR_PID.componentKiMax=6000.0f;
	PITCH_POS_VISION_NEAR_PID.componentKdMax=8000.0f;
	PITCH_POS_VISION_NEAR_PID.outputMax=16000.0f;
	
			/************************************导航pid*******************************************************/
	// 导航模式云台yaw轴pid
	YAW_SPD_NAVAGATION_PID.kp = 0.10; // 速度环pid参数    15        //自己调pid还有正负号问题               //80.5
	YAW_SPD_NAVAGATION_PID.ki = 0.00f;
	YAW_SPD_NAVAGATION_PID.kd = 0.00f;
	YAW_SPD_NAVAGATION_PID.componentKpMax = 25000.0f;
	YAW_SPD_NAVAGATION_PID.componentKiMax = 6000.0f;
	YAW_SPD_NAVAGATION_PID.componentKdMax = 6000.0f;
	YAW_SPD_NAVAGATION_PID.outputMax = 12000.0f;

	YAW_POS_NAVAGATION_PID.kp = 38.00f; // 位置环pid参数                           //60.5
	YAW_POS_NAVAGATION_PID.ki = 0.02f;
	YAW_POS_NAVAGATION_PID.kd = 0.02f;
	YAW_POS_NAVAGATION_PID.componentKpMax = 10000.0f;
	YAW_POS_NAVAGATION_PID.componentKiMax = 10.0f;
	YAW_POS_NAVAGATION_PID.componentKdMax = 6000.0f;
	YAW_POS_NAVAGATION_PID.outputMax = 10000.0f;
	// 遥控器模式云台pitch轴pid
	PITCH_SPD_NAVAGATION_PID.kp = 40.0f; // 速度环pid参数
	PITCH_SPD_NAVAGATION_PID.ki = 0.01f;
	PITCH_SPD_NAVAGATION_PID.kd = 0.005f;
	PITCH_SPD_NAVAGATION_PID.componentKpMax = 25000.0f;
	PITCH_SPD_NAVAGATION_PID.componentKiMax = 6000.0f;
	PITCH_SPD_NAVAGATION_PID.componentKdMax = 6000.0f;
	PITCH_SPD_NAVAGATION_PID.outputMax = 12000.0f;

	PITCH_POS_NAVAGATION_PID.kp = 65.5f; // 位置环pid参数
	PITCH_POS_NAVAGATION_PID.ki = 0.2f;
	PITCH_POS_NAVAGATION_PID.kd = 0.1f;
	PITCH_POS_NAVAGATION_PID.componentKpMax = 10000.0f;
	PITCH_POS_NAVAGATION_PID.componentKiMax = 6000.0f;
	PITCH_POS_NAVAGATION_PID.componentKdMax = 6000.0f;
	PITCH_POS_NAVAGATION_PID.outputMax = 10000.0f;
	
//PID_init(&pitch_pid_pos,0,PITCH_PID_POS,30000,30000);
//PID_init(&pitch_pid_spd,0,PITCH_PID_SPD,30000,30000);

//PID_init(&yaw_pid_pos,0,YAW_PID_POS,30000,30000);
//PID_init(&yaw_pid_spd,0,YAW_PID_SPD,30000,30000);

	
	gimbal_motor_info[0].angle_set = 0;
	gimbal_motor_info[1].angle_set = 0;
}
void init_gryo()
{
	GYRO_YAW_ANGLE_GET_X = 0;
}

 u8 canbuf_yaw[8]; // 要在摩擦轮那边发送
float yaw_pos_ff = 0.0599999987; // yaw位置前馈控制  0.00615500007
float yaw_spd_ff = 0.0f; // yaw速度前馈控制

float pitch_pos_ff = 0.0f; // pitch位置前馈控制
float pitch_spd_ff = 0.0f; // pitch速度前馈控制

/*****************************遥控器控制云台，发送位置数据给YAW-4310和pitch6020和拨盘2006******************************* */
extern volatile u8 Self_aiming_flag;                   // 自瞄标志     0不识别  1识别
extern volatile u8 gimbal_patrol_flag;                 // 云台巡逻标志 0不巡逻  1巡逻

float patrol_yaw_change = 2*PI*0.1;	 // yaw轴巡逻量0.4
float patrol_pitch_change = 2*PI*0.1; // pitch轴巡逻量

extern volatile float VX_VISION, VY_VISION, VZ_VISION;
extern  u8 navigation_flag;                    // 导航标志     0不导航  1导航
extern 	short ammunition_pid_out;   //拨盘的pid输出
float last_yaw_set=0,last_pitch_set=0;


KFP KFPpitchfliter={0.02,0,0,0,0.001,0.543};
KFP KFPyawfliter={0.02,0,0,0,0.001,0.543};

float yaw_kfp,pitch_kfp;
//float gyro_yaw = GYRO_YAW_ANGLE_GET_X; 
//#include "dm4310_drv.h"

extern float pitch_changes, yaw_change;
float yaw_motor_pos_add;
float angle_yaw;
#define MODE_SWITCH_DELAY 50  // 模式切换防抖延时，单位毫秒
float yaw_vision_set_gimbal,yaw_vision_fdb_gimbal;
float yaw_vision_error;
float pitch_vision_set_gimbal,pitch_vision_fdb_gimbal;
float pitch_vision_error;
 void Gimbal_Motor_remote_Speed_Set()
{
    short pid_out[3];
	
    u8 canbuf_pitch_bopan[8];
    static float yaw_accumulated_angle = 0; // 记录累积角度
    static uint32_t last_mode_switch_time = 0;
    static uint8_t effective_mode = 0;
    static float yaw_offset = 0; // 遥控模式的 yaw 偏移量
    static float yaw_lock_angle = 0; // 导航模式下锁定的 yaw 角度
    uint32_t current_time = HAL_GetTick();
    
    uint8_t new_mode = 0;
//    if (rc_ctrl.rc.s[1] == 2) {
//        new_mode = 2;  // 遥控模式
//    } else if (rc_ctrl.rc.s[1] == 3) {
//        if (navigation_flag == 1)
//            new_mode = 31;  // 导航模式
//        else if (Self_aiming_flag == 1)
//            new_mode = 32;  // 自瞄模式
//        else
//            new_mode = 33;  // 头部巡逻模式33
//    }
    

if (rc_ctrl.rc.s[1] == 1) {
        if (navigation_flag == 1) new_mode = 31;  // 导航模式
         else if (Self_aiming_flag  == 1)new_mode = 32;  // 自瞄模式
        else new_mode = 33;  // 头部巡逻模式33
    }
     else   {
        new_mode = 2;  // 遥控模式
    } 
    if (new_mode != effective_mode) {
        if (current_time - last_mode_switch_time >= MODE_SWITCH_DELAY) {
            effective_mode = new_mode;
            last_mode_switch_time = current_time;
            
            if (effective_mode == 2) {
                gimbal_motor_info[0].angle_set = change_angle_to_360(GYRO_YAW_ANGLE_GET_X);
            }
            
            if (effective_mode == 31) {
							
                yaw_lock_angle = change_angle_to_360(GYRO_YAW_ANGLE_GET_X);
            }
						if(effective_mode==33){
//						temp_yaw=Normalize_Angle(GYRO_YAW_ANGLE_GET_X);
//						time1 = asin(temp_yaw / 180) / patrol_yaw_change;
 yaw_accumulated_angle = change_angle_to_360(GYRO_YAW_ANGLE_GET_X); // 重新初始化 yaw 累积角度
//							yaw_vision_error=0;
//							pitch_vision_error=0;
						}
						if(effective_mode==32){
							yaw_lock_angle = change_angle_to_360(GYRO_YAW_ANGLE_GET_X);
					YAW_VISION=change_angle_to_180(GYRO_YAW_ANGLE_GET_X);
						}
        }
			
    }
    
    switch (effective_mode) {
        case 2:  // 遥控模式
        {
            gimbal_motor_info[0].angle_set += yaw_change; // 让 yaw_motor_pos 进行累加
					
float yaw_patrol_error = Normalize_Angle_Error_360(gimbal_motor_info[0].angle_set, change_angle_to_360(GYRO_YAW_ANGLE_GET_X));
					
            YAW_POS_PID.fdb = 0;
            YAW_POS_PID.ref = yaw_patrol_error;
            PID_Calc(&YAW_POS_PID);
            float yaw_temp = YAW_POS_PID.output;

            PITCH_POS_PID.fdb = angles_in_radians[1];
            PITCH_POS_PID.ref = gimbal_motor_info[1].angle_set;
            PID_Calc(&PITCH_POS_PID);
            float pitch_temp = PITCH_POS_PID.output;

            YAW_SPD_PID.fdb = GYRO_G_Z_XHH;
            YAW_SPD_PID.ref = yaw_temp;
            PID_Calc(&YAW_SPD_PID);
            pid_out[0] = YAW_SPD_PID.output;

            PITCH_SPD_PID.fdb = GYRO_G_X_XHH;
            PITCH_SPD_PID.ref = pitch_temp;
            PID_Calc(&PITCH_SPD_PID);
            pid_out[1] = PITCH_SPD_PID.output;
        }
        break;

        case 31:  // 导航模式
        {
					float yaw_navagation_error = Normalize_Angle_Error_360(yaw_lock_angle, change_angle_to_360(GYRO_YAW_ANGLE_GET_X));
            YAW_POS_NAVAGATION_PID.fdb = 0;
            YAW_POS_NAVAGATION_PID.ref = yaw_navagation_error;
            PID_Calc(&YAW_POS_NAVAGATION_PID);
            float yaw_temp = YAW_POS_NAVAGATION_PID.output;

            PITCH_POS_NAVAGATION_PID.fdb = angles_in_radians[1];
            PITCH_POS_NAVAGATION_PID.ref = 0;
            PID_Calc(&PITCH_POS_NAVAGATION_PID);
            float pitch_temp = PITCH_POS_NAVAGATION_PID.output;

            YAW_SPD_NAVAGATION_PID.fdb = GYRO_G_Z_XHH;
            YAW_SPD_NAVAGATION_PID.ref = yaw_temp;
            PID_Calc(&YAW_SPD_NAVAGATION_PID);
            pid_out[0] = YAW_SPD_NAVAGATION_PID.output;

            PITCH_SPD_NAVAGATION_PID.fdb = GYRO_G_X_XHH;
            PITCH_SPD_NAVAGATION_PID.ref = pitch_temp;
            PID_Calc(&PITCH_SPD_NAVAGATION_PID);
            pid_out[1] = PITCH_SPD_NAVAGATION_PID.output;
        }
        break;
				case 32: { // 自瞄模式
	yaw_vision_set_gimbal=change_angle_to_180(YAW_VISION);
	yaw_vision_fdb_gimbal=change_angle_to_180(GYRO_YAW_ANGLE_GET_X);
	yaw_vision_error = Normalize_Angle_Error_180(yaw_vision_set_gimbal, yaw_vision_fdb_gimbal);
					
	pitch_vision_set_gimbal=change_angle_to_180(PITCH_VISION)	;
	pitch_vision_fdb_gimbal=change_angle_to_180(angles_in_radians[1]);
  pitch_vision_error = Normalize_Angle_Error_180(pitch_vision_set_gimbal, pitch_vision_fdb_gimbal);						
	
	if(yaw_vision_error>15)yaw_vision_error=15;
	if(yaw_vision_error<-15)yaw_vision_error=-15;
	if(pitch_vision_error>10)pitch_vision_error=10;
	if(pitch_vision_error<-10)pitch_vision_error=-10;					
					
if(DISTENCE<=1.0){
  YAW_POS_VISION_NEAR_PID.fdb = 0;
	YAW_POS_VISION_NEAR_PID.ref=yaw_vision_error;
  PID_Calc(&YAW_POS_VISION_NEAR_PID);
  yaw_temp = yaw_pos_ff*YAW_POS_VISION_NEAR_PID.output;
  YAW_SPD_VISION_NEAR_PID.fdb = GYRO_G_Z_XHH;
	YAW_SPD_VISION_NEAR_PID.ref = YAW_POS_VISION_NEAR_PID.output; 	
	PID_Calc(&YAW_SPD_VISION_NEAR_PID);
  pid_out[0] = YAW_SPD_VISION_NEAR_PID.output+yaw_temp;
	
  PITCH_POS_VISION_NEAR_PID.fdb = 0;
  PITCH_POS_VISION_NEAR_PID.ref=pitch_vision_error;
	PID_Calc(&PITCH_POS_VISION_NEAR_PID);
	pitch_temp=-pitch_pos_ff*PITCH_POS_VISION_NEAR_PID.output;
	PITCH_SPD_VISION_NEAR_PID.fdb = GYRO_G_X_XHH;//gimbal_motor_info[1].raw_rate
	PITCH_SPD_VISION_NEAR_PID.ref =PITCH_POS_VISION_NEAR_PID.output;
	PID_Calc(&PITCH_SPD_VISION_NEAR_PID);                                                                    
 	 pid_out[1] =PITCH_SPD_VISION_NEAR_PID.output+pitch_temp;   //模糊pid
}
		else{
  YAW_POS_VISION_PID.fdb = 0;
	YAW_POS_VISION_PID.ref=yaw_vision_error;
  PID_Calc(&YAW_POS_VISION_PID);
  yaw_temp = yaw_pos_ff*YAW_POS_VISION_PID.output;	
	YAW_SPD_VISION_PID.fdb = GYRO_G_Z_XHH;
	YAW_SPD_VISION_PID.ref = YAW_POS_VISION_PID.output; 	
  PID_Calc(&YAW_SPD_VISION_PID);
  pid_out[0] = YAW_SPD_VISION_PID.output+yaw_temp;
  PITCH_POS_VISION_PID.fdb = 0;
  PITCH_POS_VISION_PID.ref=pitch_vision_error;
	PID_Calc(&PITCH_POS_VISION_PID);
	pitch_temp=-pitch_pos_ff*PITCH_POS_VISION_PID.output;
	PITCH_SPD_VISION_PID.fdb = GYRO_G_X_XHH;//gimbal_motor_info[1].raw_rate
	PITCH_SPD_VISION_PID.ref =PITCH_POS_VISION_PID.output;
	PID_Calc(&PITCH_SPD_VISION_PID);                                                                  
 	pid_out[1] =PITCH_SPD_VISION_PID.output+pitch_temp;   //模糊pid
 }

				}
            break;
case 33:  // 头部巡逻模式
{
angle_yaw=change_angle_to_360(GYRO_YAW_ANGLE_GET_X);
	
	yaw_accumulated_angle = fmod(yaw_accumulated_angle + patrol_yaw_change * 0.5, 360); // yaw累加值限制在 0-360
  patrol_yaw_set = yaw_accumulated_angle;
       
float yaw_patrol_error = Normalize_Angle_Error_360(yaw_accumulated_angle, change_angle_to_360(GYRO_YAW_ANGLE_GET_X));

	if(yaw_patrol_error>15)yaw_patrol_error=15;
	if(yaw_patrol_error<-15)yaw_patrol_error=-15;
	
	
YAW_POS_PATROL_PID.fdb = 0;  // 误差已归一化
YAW_POS_PATROL_PID.ref = yaw_patrol_error;
		PID_Calc(&YAW_POS_PATROL_PID);
	  yaw_temp = YAW_POS_PATROL_PID.output;
		YAW_SPD_PATROL_PID.fdb = GYRO_G_Z_XHH;
		YAW_SPD_PATROL_PID.ref = yaw_temp;
		PID_Calc(&YAW_SPD_PATROL_PID);
		pid_out[0] = YAW_SPD_PATROL_PID.output;

		patrol_pitch_set = 11* sin(patrol_pitch_change * time2)-11;
		time2 += 0.07;
		time2 = fmod(time2, (2 * PI / patrol_pitch_change));
		

		PITCH_POS_PATROL_PID.fdb = angles_in_radians[1];
		PITCH_POS_PATROL_PID.ref = patrol_pitch_set; // 巡逻模式控制pitch轴
		PID_Calc(&PITCH_POS_PATROL_PID);
		pitch_temp = PITCH_POS_PATROL_PID.output;
		PITCH_SPD_PATROL_PID.fdb = GYRO_G_X_XHH;
		PITCH_SPD_PATROL_PID.ref = pitch_temp;
		PID_Calc(&PITCH_SPD_PATROL_PID);
		pid_out[1] = PITCH_SPD_PATROL_PID.output;
	}
            break;


    }
		

	
	pid_out[2] = ammunition_pid_out;
	
	canbuf_yaw[0] = pid_out[0]>> 8;
	canbuf_yaw[1] = pid_out[0];
	canbuf_yaw[2] = 0;
	canbuf_yaw[3] = 0;
	canbuf_yaw[4] = 0;
	canbuf_yaw[5] = 0;
	canbuf_yaw[6] = 0;
	canbuf_yaw[7] = 0;
	CAN1_Send_Msg(0x4FE, canbuf_yaw, 8); // 发送数据     达妙j4310_YAW
	
	canbuf_pitch_bopan[0] = shoot_canbuf[0]; 
	canbuf_pitch_bopan[1] = shoot_canbuf[1];
	canbuf_pitch_bopan[2] = shoot_canbuf[2];
	canbuf_pitch_bopan[3] = shoot_canbuf[3];
	canbuf_pitch_bopan[4] = pid_out[1] >> 8;
	canbuf_pitch_bopan[5] = pid_out[1];
	canbuf_pitch_bopan[6] =ammunition_canbuf[4];
	canbuf_pitch_bopan[7] =ammunition_canbuf[5];
	
CAN2_Send_Msg(0x1ff, canbuf_pitch_bopan, 8); // 发送数据     pitch6020_bopan20006
}

float change_angle_to_180(float angle)                        //把角度转换到-180到180
{
    while (angle > 180.0f)  
        angle -= 360.0f;
    while (angle <= -180.0f) 
        angle += 360.0f;
    return angle;
}

float change_angle_to_360(float angle){                //把角度转换到0到360
    while (angle >= 360.0f)  
        angle -= 360.0f;
    while (angle < 0.0f) 
        angle += 360.0f;
    return angle;
}

float Normalize_Angle_Error_360(float target, float current)    //云台保持最短路径转动，避免0点时抖动
{
    float error = target - current;

    while (error > 180.0f)  
        error -= 360.0f;
    while (error < -180.0f) 
        error += 360.0f;

    return error;
}

float Normalize_Angle_Error_180(float target, float current)    //-180到180云台保持最短路径转动，避免0点时抖动
{
    float error = target - current;

    while (error > 180.0f)  
        error -= 360.0f;
    while (error < -180.0f) 
        error += 360.0f;

    return error;
}



/******************************************获取电机数据*********************************************/
void Get_Gimbal_6020_Motor_Info(u32 motor_id, u8 *canbuf_receive)
{
	
	static u32 cnt[2] = {0};
	short round_cnt;
	short diff;
	if (motor_id ==0x207) // PITCH-6020GET
	{
		if (cnt[1] == 0)
		{
			gimbal_motor_info[1].last_real_angle = 0;
			gimbal_motor_info[1].angle = -831;
		}

		gimbal_motor_info[1].real_angle = canbuf_receive[0] << 8 | canbuf_receive[1];
		gimbal_motor_info[1].raw_rate = (signed short)(canbuf_receive[2] << 8 | canbuf_receive[3]);
		gimbal_motor_info[1].set_current = (signed short)(canbuf_receive[4] << 8 | canbuf_receive[5]);
		// 获取改变量
		diff = gimbal_motor_info[1].real_angle - gimbal_motor_info[1].last_real_angle;

		// 过零点处理
		if (diff > 7650)
		{
			--round_cnt; // 逆时针
			diff = -(8192 - diff);
		}
		else if (diff < -7650)
		{
			++round_cnt; // 顺时针
			diff = (8192 + diff);
		}

		++cnt[1];
		//		//第一次的数据

		// 记录角度
		gimbal_motor_info[1].last_angle = gimbal_motor_info[1].angle;
		gimbal_motor_info[1].last_real_angle = gimbal_motor_info[1].real_angle;
		gimbal_motor_info[1].angle += diff;

//		detect_hook(YAW_GIMBAL_MOTOR_TOE + motor_id - 0x201);
	}
}

//#include "send_float.h"
void Get_Gimbal_4310_Motor_Info(u32 motor_id, u8 *canbuf_receive)
{
	static u32 cnt[2] = {0};
	short round_cnt;
	short diff;
	if (motor_id - 0x300 == 5)
	{ // YAW-4310GET
		

		if (cnt[0] == 0)
		{
			gimbal_motor_info[0].last_real_angle = 0;
			gimbal_motor_info[0].angle = -0;
		}
		gimbal_motor_info[0].real_angle = canbuf_receive[0] << 8 | canbuf_receive[1];
		gimbal_motor_info[0].raw_rate = (signed short)(canbuf_receive[2] << 8 | canbuf_receive[3]);
		gimbal_motor_info[0].set_current = (signed short)(canbuf_receive[4] << 8 | canbuf_receive[5]);
		// 获取改变量
		diff = gimbal_motor_info[0].real_angle - gimbal_motor_info[0].last_real_angle;
		// 过零点处理
		if (diff > 7650)
		{
			--round_cnt; // 逆时针
			diff = -(8192 - diff);
		}
		else if (diff < -7650)
		{
			++round_cnt; // 顺时针
			diff = (8192 + diff);
		}
		++cnt[0];
		// 记录角度
		gimbal_motor_info[0].last_angle = gimbal_motor_info[0].angle;
		gimbal_motor_info[0].last_real_angle = gimbal_motor_info[0].real_angle;
		gimbal_motor_info[0].angle += diff;

//		detect_hook(YAW_GIMBAL_MOTOR_TOE + motor_id - 0x201);
	}

//	if (motor_id - 0x205 == 0)
//	{ // 6020
//		if (cnt[0] == 0)
//		{
//			gimbal_motor_info[0].last_real_angle = 0;
//			gimbal_motor_info[0].angle = -GIMBAL_YAW_OFFSET;
//		}
//		gimbal_motor_info[0].real_angle = canbuf_receive[0] << 8 | canbuf_receive[1];
//		gimbal_motor_info[0].raw_rate = (signed short)(canbuf_receive[2] << 8 | canbuf_receive[3]);
//		gimbal_motor_info[0].set_current = (signed short)(canbuf_receive[4] << 8 | canbuf_receive[5]);
//		// 获取改变量
//		diff = gimbal_motor_info[0].real_angle - gimbal_motor_info[0].last_real_angle;
//		// 过零点处理
//		if (diff > 7650)
//		{
//			--round_cnt; // 逆时针
//			diff = -(8192 - diff);
//		}
//		else if (diff < -7650)
//		{
//			++round_cnt; // 顺时针
//			diff = (8192 + diff);
//		}
//		++cnt[0];
//		// 记录角度
//		gimbal_motor_info[0].last_angle = gimbal_motor_info[0].angle;
//		gimbal_motor_info[0].last_real_angle = gimbal_motor_info[0].real_angle;
//		gimbal_motor_info[0].angle += diff;

////		detect_hook(YAW_GIMBAL_MOTOR_TOE + motor_id - 0x201);
//		
//	
//		
//	}


}

