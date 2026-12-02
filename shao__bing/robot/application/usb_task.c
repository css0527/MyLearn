/**
  ****************************(C) COPYRIGHT 2019 DJI****************************
  * @file       usb_task.c/h
  * @brief      usb outputs the error message.usb输出错误信息
  * @note       
  * @history
  *  Version    Date            Author          Modification
  *  V1.0.0     Nov-11-2019     RM              1. done
  *
  @verbatim
  ==============================================================================

  ==============================================================================
  @endverbatim
  ****************************(C) COPYRIGHT 2019 DJI****************************
  */
#include "usb_task.h"

#include "cmsis_os.h"

#include "usb_device.h"
#include "usbd_cdc_if.h"
#include <stdio.h>
#include <stdarg.h>
#include "string.h"
#include "chassis.h"
#include "detect_task.h"
#include "voltage_task.h"
#include "report.h"
#include "gimbal.h"
#include "pid_regulator.h"
#include "chassis_ctrl.h"
#include "referee_st.h"
#include "remote_control.h"
#include "bsp_usart.h"
#include "st_version.h"
//#include "niming.h"
#include "send_float.h"
//#include "vofa.h"
#include "Usart_printf.h"
#include "pid.h"
void usb_printf(const char *fmt,...);
extern fp32 angles_in_radians[3];
static uint8_t usb_buf[256];
static const char status[2][7] = {"OK", "ERROR!"};
const error_t *error_list_usb_local;

extern PID_Regulator_t PITCH_SPD_VISION_PID,YAW_SPD_VISION_PID;
extern PID_Regulator_t PITCH_POS_VISION_PID,YAW_POS_VISION_PID;
extern PID_Regulator_t PITCH_SPD_PID,YAW_SPD_PID;
extern PID_Regulator_t PITCH_POS_PID,YAW_POS_PID;

extern Game_info game_info;	
extern RC_ctrl_t rc_ctrl;
extern PID_Regulator_t CHASSIS_SPD_PID[4];
//extern int gimbal_direction[2];

extern volatile float GYRO_YAW_ANGLE_GET_X,GYRO_G_Z_XHH;          //C板板载陀螺仪
extern volatile float GYRO_PITCH_ANGLE_GET_X,GYRO_G_X_XHH;       //C板板载陀螺仪
extern volatile float PITCH_VISION,YAW_VISION;

extern float PITCH_VISION_PATROL;
extern uint8_t myUsbRxData[ ] ;
extern uint16_t myUsbRxNum ;
extern PID_Regulator_t CHASSIS_FOLLOW_PID;
extern PID_Regulator_t ammunition_spd_pid;

extern float angles_in_radians[3];
extern pid_type_def pid_pos,pid_spd;
extern fp32 ycl[3];
char*sb={"这是一个测试"};
extern int distinguish;
extern PID_Regulator_t SHOOT_SPD_PID[2];

extern float yaw_vision_set_gimbal,yaw_vision_fdb_gimbal;
void usb_task(void const * argument)
{
    MX_USB_DEVICE_Init();
    error_list_usb_local = get_error_list_point();


    while(1)
    {
//    
//			usart_printf("测试：%s",sb);
			
		/*
        usb_printf(
"******************************\r\n\
voltage percentage:%d%% \r\n\
DBUS:%s\r\n\
chassis motor1:%s\r\n\
chassis motor2:%s\r\n\
chassis motor3:%s\r\n\
chassis motor4:%s\r\n\
yaw motor:%s\r\n\
pitch motor:%s\r\n\
trigger motor:%s\r\n\
gyro sensor:%s\r\n\
accel sensor:%s\r\n\
mag sensor:%s\r\n\
referee usart:%s\r\n\
******************************\r\n",
            get_battery_percentage(), 
            status[error_list_usb_local[DBUS_TOE].error_exist],
            status[error_list_usb_local[CHASSIS_MOTOR1_TOE].error_exist],
            status[error_list_usb_local[CHASSIS_MOTOR2_TOE].error_exist],
            status[error_list_usb_local[CHASSIS_MOTOR3_TOE].error_exist],
            status[error_list_usb_local[CHASSIS_MOTOR4_TOE].error_exist],
            status[error_list_usb_local[YAW_GIMBAL_MOTOR_TOE].error_exist],
            status[error_list_usb_local[PITCH_GIMBAL_MOTOR_TOE].error_exist],
            status[error_list_usb_local[TRIGGER_MOTOR_TOE].error_exist],
            status[error_list_usb_local[BOARD_GYRO_TOE].error_exist],
            status[error_list_usb_local[BOARD_ACCEL_TOE].error_exist],
            status[error_list_usb_local[BOARD_MAG_TOE].error_exist],
            status[error_list_usb_local[REFEREE_TOE].error_exist]);			fdb反馈  ref期望
			*/
			
//			usb_report(4,PITCH_POS_VISION_PID.ref ,PITCH_POS_VISION_PID.fdb,PITCH_SPD_VISION_PID.ref,PITCH_SPD_VISION_PID.fdb);
//			usb_report(4,CHASSIS_SPD_PID.ref ,CHASSIS_SPD_PID.fdb,CHASSIS_SPD_PID.ref,CHASSIS_SPD_PID.fdb);
//		usb_printf("%d\r\n",rc_ctrl.key.v);

//           ANO_DT_Send_F1(YAW_POS_PID.fdb,YAW_POS_PID.output);
//					 Version_Data_Send();
//    float data1 = 100.0f;
//    float data2 = -200.0f;

////	// 发送10次数据
//    for (float i = 0; i < 10; i++)
//    {
//        SendCurve(0,data1, data2,0);
//        data1++;
//        data2++;
//    }

//vofa_send();
//                   send_txt(PITCH_POS_VISION_PID.fdb, PITCH_POS_VISION_PID.ref,0,0);
//						SendCurve(PITCH_POS_PID.fdb, PITCH_POS_PID.ref,0,0);		
//printf("%f,%f,%f,%f\n",PITCH_SPD_VISION_PID.fdb, PITCH_SPD_VISION_PID.ref,PITCH_POS_VISION_PID.fdb,PITCH_POS_VISION_PID.ref);
//            SendCurve(0, 0,YAW_POS_VISION_PID.fdb,YAW_POS_VISION_PID.ref);
// send_txt(0, 0,pid_pos.fdb,pid_pos.set);
//send_txt(pid_spd.fdb,pid_spd.set,pid_pos.fdb,pid_pos.set);
//printf("%f,%f,%f,%f\n",PITCH_POS_VISION_PID.fdb, PITCH_POS_VISION_PID.ref,PITCH_SPD_VISION_PID.fdb,PITCH_SPD_VISION_PID.ref);
//  SendCurve(pid_pos.fdb, pid_pos.set,pid_spd.set,pid_spd.set);
//							send_txt(GYRO_YAW_ANGLE_GET_X, CHASSIS_FOLLOW_PID.ref,0,0);
//           		SendCurve(PITCH_POS_VISION_PID.fdb, PITCH_POS_VISION_PID.ref,PITCH_SPD_VISION_PID.fdb,PITCH_SPD_VISION_PID.ref);

//send_txt(angles_in_radians[1], PITCH_VISION,0,0);
//send_txt(game_info.game_robot_state.chassis_power_limit,0,0,0);
//printf("%f,%f,%f,%f",YAW_POS_PID.fdb,YAW_POS_PID.ref,YAW_SPD_PID.fdb,YAW_SPD_PID.ref);
		//					SendCurve(SHOOT_SPD_PID[0].fdb, SHOOT_SPD_PID[1].fdb,0,0);
 							SendCurve( yaw_vision_set_gimbal,yaw_vision_fdb_gimbal,PITCH_POS_VISION_PID.ref,PITCH_POS_VISION_PID.fdb);		

//						SendCurve(game_info.shoot_data.bullet_speed,game_info.power_heat_data.shooter_id1_17mm_cooling_heat,0,0);
	//						SendCurve(angles_in_radians[0],angles_in_radians[1],angles_in_radians[2],GYRO_PITCH_ANGLE_GET_X);		
							
//										CDC_Transmit_FS((uint8_t*)"abcdef\r",6);

//if(myUsbRxNum){
//static char mystr[200]={0 };
//sprintf(mystr,"\r\r收到 %d 个字节:\r内容是:%s\r\r",myUsbRxNum,(char *)myUsbRxData);
//CDC_Transmit_FS((uint8_t *)mystr,strlen(mystr));
//myUsbRxNum =0;

//}

										 osDelay(1);
//										 SendCurve(PITCH_POS_PID.fdb, PITCH_POS_PID.ref,YAW_POS_PID.fdb,YAW_POS_PID.ref);
   //            SendCurve(YAW_POS_PID.fdb, YAW_POS_PID.ref,0,0);

    }

}

void usb_printf(const char *fmt,...)
{
    static va_list ap;
    uint16_t len = 0;

    va_start(ap, fmt);

    len = vsprintf((char *)usb_buf, fmt, ap);

    va_end(ap);


    CDC_Transmit_FS(usb_buf, len);
}
