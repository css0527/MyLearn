#include "gimbal.h"
#include "can.h"
//#include "report.h"
#include "pid_regulator.h"
#include "motor.h"
#include "remote_control.h"
//#include "BMI088.h"
#include "gyro.h"
#include "detect_task.h"
#include "st_version.h"
#include "usb_task.h"
#include "bsp_usart.h"

#define YAW_zhong 2090
#define PITCH_zhong 3075
PID_Regulator_t PITCH_SPD_PID,YAW_SPD_PID;
PID_Regulator_t PITCH_POS_PID,YAW_POS_PID;
PID_Regulator_t pitch_shoudong_pos,pitch_shoudong_spe,yaw_shoudong_pos,yaw_shoudong_spe;
PID_Regulator_t PITCH_SPD_VISION_PID,YAW_SPD_VISION_PID;
PID_Regulator_t PITCH_POS_VISION_PID,YAW_POS_VISION_PID;
PID_Regulator_t PITCH_shijue_POS,PITCH_shijue_SPD;
PID_Regulator_t YAW_shijue_POS,YAW_shijue_SPD;


extern volatile float GYRO_YAW_ANGLE_GET_X,GYRO_PITCH_ANGLE_GET_X,GYRO_G_Z_XHH,GYRO_G_X_XHH;
extern RC_ctrl_t rc_ctrl;


//                            _ooOoo_
//                           o8888888o
//                           88" . "88
//                           (| -_- |)
//                           O\  =  /O
//                        ____/`---'\____
//                      .'  \\|     |//  `.
//                     /  \\|||  :  |||//  \
//                    /  _||||| -:- |||||-  \
//                    |   | \\\  -  /// |   |
//                    | \_|  ''\---/''  |   |
//                    \  .-\__  `-`  ___/-. /
//                  ___`. .'  /--.--\  `. . __
//               ."" '<  `.___\_<|>_/___.'  >'"".
//              | | :  `- \`.;`\ _ /`;.`/ - ` : | |
//              \  \ `-.   \_ __\ /__ _/   .-` /  /
//         ======`-.____`-.___\_____/___.-`____.-'======
//                            `=---='

int zijian=0;
void Gimbal_pid_init(void)
{	
	
	PITCH_SPD_PID.kp=20.0f;								
	PITCH_SPD_PID.ki= 0.0f;							
	PITCH_SPD_PID.kd=0.0f;
	PITCH_SPD_PID.componentKpMax=25000.0f;
	PITCH_SPD_PID.componentKiMax=6000.0f;
	PITCH_SPD_PID.componentKdMax=6000.0f;
	PITCH_SPD_PID.outputMax=25000.0f;	
	PITCH_POS_PID.kp=30.0f;
	PITCH_POS_PID.ki=0.0f;
	PITCH_POS_PID.kd=0.0f;
	PITCH_POS_PID.componentKpMax=10000.0f;
	PITCH_POS_PID.componentKiMax=6000.0f;
	PITCH_POS_PID.componentKdMax=6000.0f;
	PITCH_POS_PID.outputMax=10000.0f;

	YAW_SPD_PID.kp=20.0f;                       //xhh		110
	YAW_SPD_PID.ki=0.001f;    //0.001
	YAW_SPD_PID.kd=0.0f;
	YAW_SPD_PID.componentKpMax=25000.0f;
	YAW_SPD_PID.componentKiMax=6000.0f;
	YAW_SPD_PID.componentKdMax=6000.0f;
	YAW_SPD_PID.outputMax=25000.0f;	
	YAW_POS_PID.kp=30.0f;
	YAW_POS_PID.ki=0.0f;
	YAW_POS_PID.kd=1.5f;
	YAW_POS_PID.componentKpMax=10000.0f;
	YAW_POS_PID.componentKiMax=6000.0f;
	YAW_POS_PID.componentKdMax=6000.0f;
	YAW_POS_PID.outputMax=10000.0f;
//---------------------------------------------	
	pitch_shoudong_spe.kp=70.0f;								
	pitch_shoudong_spe.ki= 0.0f;							
	pitch_shoudong_spe.kd=0.0f;
	pitch_shoudong_spe.componentKpMax=25000.0f;
	pitch_shoudong_spe.componentKiMax=6000.0f;
	pitch_shoudong_spe.componentKdMax=6000.0f;
	pitch_shoudong_spe.outputMax=25000.0f;	
	pitch_shoudong_pos.kp=40.0f;
	pitch_shoudong_pos.ki=0.0f;
	pitch_shoudong_pos.kd=0.0f;
	pitch_shoudong_pos.componentKpMax=10000.0f;
	pitch_shoudong_pos.componentKiMax=6000.0f;
	pitch_shoudong_pos.componentKdMax=6000.0f;
	pitch_shoudong_pos.outputMax=10000.0f;

	yaw_shoudong_spe.kp=80.0f;                       //xhh		110
	yaw_shoudong_spe.ki=0.00f;    //0.001
	yaw_shoudong_spe.kd=0.0f;
	yaw_shoudong_spe.componentKpMax=25000.0f;
	yaw_shoudong_spe.componentKiMax=6000.0f;
	yaw_shoudong_spe.componentKdMax=6000.0f;
	yaw_shoudong_spe.outputMax=25000.0f;	
	yaw_shoudong_pos.kp=30.0f;
	yaw_shoudong_pos.ki=0.0f;
	yaw_shoudong_pos.kd=0.0f;
	yaw_shoudong_pos.componentKpMax=10000.0f;
	yaw_shoudong_pos.componentKiMax=6000.0f;
	yaw_shoudong_pos.componentKdMax=6000.0f;
	yaw_shoudong_pos.outputMax=10000.0f;
//---------------------------------------	 
	PITCH_shijue_SPD.kp=70.0f;								
	PITCH_shijue_SPD.ki= 0.0f;							
	PITCH_shijue_SPD.kd=0.0f;
	PITCH_shijue_SPD.componentKpMax=25000.0f;
	PITCH_shijue_SPD.componentKiMax=6000.0f;
	PITCH_shijue_SPD.componentKdMax=6000.0f;
	PITCH_shijue_SPD.outputMax=25000.0f;	
	PITCH_shijue_POS.kp=40.0f;
	PITCH_shijue_POS.ki=0.0f;
	PITCH_shijue_POS.kd=0.0f;
	PITCH_shijue_POS.componentKpMax=10000.0f;
	PITCH_shijue_POS.componentKiMax=6000.0f;
	PITCH_shijue_POS.componentKdMax=6000.0f;
	PITCH_shijue_POS.outputMax=10000.0f;

	YAW_shijue_SPD.kp=80.0f;                       //xhh		110
	YAW_shijue_SPD.ki=0.00f;    //0.001
	YAW_shijue_SPD.kd=0.0f;
	YAW_shijue_SPD.componentKpMax=25000.0f;
	YAW_shijue_SPD.componentKiMax=6000.0f;
	YAW_shijue_SPD.componentKdMax=6000.0f;
	YAW_shijue_SPD.outputMax=25000.0f;	
	YAW_shijue_POS.kp=30.0f;
	YAW_shijue_POS.ki=0.0f;
	YAW_shijue_POS.kd=0.0f;
	YAW_shijue_POS.componentKpMax=10000.0f;
	YAW_shijue_POS.componentKiMax=6000.0f;
	YAW_shijue_POS.componentKdMax=6000.0f;
	YAW_shijue_POS.outputMax=10000.0f; 
	 
	 
}

/*以以下这种格式写PID计算

	PITCH_POS_PID.fdb=x;
	PITCH_POS_PID.ref=y;//旧步去负号 
	PID_Calc(&PITCH_POS_PID);
	pitch_temp=PITCH_POS_PID.output;

	PITCH_SPD_PID.fdb=x;
	PITCH_SPD_PID.ref=y;										
	PID_Calc(&PITCH_SPD_PID);

	pid_out[1]=PITCH_SPD_PID.output;
下面这个函数是发送函数
*/

int16_t rpm_rec;
void Get_Bodang(u32 motor_id, u8 *canbuf_receive)
{
	if( motor_id ==0x207)
	{
		rpm_rec=(signed short)(canbuf_receive[2] << 8 | canbuf_receive[3]);
	}
	
}
motor_back yuntai[2];
void Get_yuntai(u32 motor_id, u8 *canbuf_receive)
{
	if( motor_id ==0x205)
	{
		yuntai[0].real_angle 	= canbuf_receive[0] << 8 | canbuf_receive[1];
		yuntai[0].rpm 			= (signed short)(canbuf_receive[2] << 8 | canbuf_receive[3]);
		yuntai[0].real_current 	= (signed short)(canbuf_receive[4] << 8 | canbuf_receive[5]);
		yuntai[0].temperature 	= canbuf_receive[6];
		
	}
	if( motor_id == 0x206)
	{
		yuntai[1].real_angle 	= canbuf_receive[0] << 8 | canbuf_receive[1];
		yuntai[1].rpm 			= (signed short)(canbuf_receive[2] << 8 | canbuf_receive[3]);
		yuntai[1].real_current 	= (signed short)(canbuf_receive[4] << 8 | canbuf_receive[5]);
		yuntai[1].temperature 	= canbuf_receive[6];
		
	}
//	if(motor_id -0x205 >= 0 && motor_id - 0x205 < 2)
//	{
//		yuntai[motor_id -0x205].real_angle 	= canbuf_receive[0] << 8 | canbuf_receive[1];
//		yuntai[motor_id -0x205].rpm 			= (signed short)(canbuf_receive[2] << 8 | canbuf_receive[3]);
//		yuntai[motor_id -0x205].real_current 	= (signed short)(canbuf_receive[4] << 8 | canbuf_receive[5]);
//		yuntai[motor_id -0x205].temperature 	= canbuf_receive[6];
//	}
	
}
motor_back mocha[2];
void Get_Mocha(u32 motor_id, u8 *canbuf_receive)
{
	if( motor_id - 0x201 >= 0 && motor_id - 0x201 < 3)
	{
		mocha[motor_id - 0x201].last_real_angle = mocha[motor_id - 0x201].real_angle;			//保存上次角度
		
		//读取当前信息
		mocha[motor_id - 0x201].real_angle 	= canbuf_receive[0] << 8 | canbuf_receive[1];
		mocha[motor_id - 0x201].rpm 			= (signed short)(canbuf_receive[2] << 8 | canbuf_receive[3]);
		mocha[motor_id - 0x201].real_current 	= (signed short)(canbuf_receive[4] << 8 | canbuf_receive[5]);
		mocha[motor_id - 0x201].temperature 	= canbuf_receive[6];
		
	}
	
}
//__________________________________________________________________________________________________________________________________________________________--
short pid_out[2];
u8 zi_jian=0;
float yaw_first,pitch_first;
void get_first_angle(void)
{
	yaw_first=GYRO_YAW_ANGLE_GET_X;
	pitch_first=GYRO_PITCH_ANGLE_GET_X;
	
	
}
void jiaozhun_gryp(void)
{
	
	GYRO_YAW_ANGLE_GET_X=0;
	GYRO_PITCH_ANGLE_GET_X=0;
	zi_jian=2;
	
}
u8 yaw_ready=0,pitch_ready=0;
void zijian_pitch_and_yaw(void)
{
	
	if(yuntai[0].real_angle!=YAW_zhong)
	{
		if(yuntai[0].real_angle>YAW_zhong)
		{
			yaw_first=yaw_first-0.002;					
		}
		if(yuntai[0].real_angle<YAW_zhong)
		{		
			yaw_first=yaw_first+0.002;			
		}
	}
	if(yuntai[0].real_angle==YAW_zhong)
	{
		yaw_first=yaw_first;
		yaw_ready=1;
	}
	if(yuntai[1].real_angle!=PITCH_zhong)
	{
		if(yuntai[1].real_angle<PITCH_zhong)
		{
			pitch_first=pitch_first+0.004;
		}
		if(yuntai[1].real_angle>PITCH_zhong)
		{
			pitch_first=pitch_first-0.0045;		
		}
		
	}
	if(yuntai[1].real_angle==PITCH_zhong)
	{
		pitch_first=pitch_first;
		pitch_ready=1;
	}
	
	PITCH_POS_PID.fdb=GYRO_PITCH_ANGLE_GET_X;
	PITCH_POS_PID.ref=pitch_first;//旧步去负号 
	PID_Calc(&PITCH_POS_PID);
	PITCH_SPD_PID.fdb=GYRO_G_X_XHH;
	PITCH_SPD_PID.ref=PITCH_POS_PID.output;									
	PID_Calc(&PITCH_SPD_PID);

	pid_out[1]=-PITCH_SPD_PID.output;
	
	
	YAW_POS_PID.fdb=GYRO_YAW_ANGLE_GET_X;
	YAW_POS_PID.ref=yaw_first;
	PID_Calc(&YAW_POS_PID);
	YAW_SPD_PID.ref=YAW_POS_PID.output;	
  YAW_SPD_PID.fdb=GYRO_G_Z_XHH;
 	PID_Calc(&YAW_SPD_PID);
	pid_out[0]=YAW_SPD_PID.output;

	
}



float YAW_ref,YAW_change;
void yaw_run(void)
{
	 
		  YAW_change=-rc_ctrl.rc.ch[0]*(0.3/660.0f);
			YAW_ref+=YAW_change;
			yaw_shoudong_pos.ref=YAW_ref;
			yaw_shoudong_pos.fdb=GYRO_YAW_ANGLE_GET_X;
			PID_Calc(&yaw_shoudong_pos);
			yaw_shoudong_spe.ref=yaw_shoudong_pos.output;
			yaw_shoudong_spe.fdb=GYRO_G_Z_XHH;
			PID_Calc(&yaw_shoudong_spe);

			pid_out[0]=yaw_shoudong_spe.output;
	
}
float PITCH_ref,PITCH_change;
void pitch_run(void)
{
	
		PITCH_change=-rc_ctrl.rc.ch[1]*(0.3/660.0f);

			PITCH_ref+=PITCH_change;
			pitch_shoudong_pos.ref=PITCH_ref;
			pitch_shoudong_pos.fdb=GYRO_PITCH_ANGLE_GET_X;
			PID_Calc(&pitch_shoudong_pos);
			pitch_shoudong_spe.ref=pitch_shoudong_pos.output;
			pitch_shoudong_spe.fdb=GYRO_G_X_XHH;
			PID_Calc(&pitch_shoudong_spe);
			pid_out[1]=-pitch_shoudong_spe.output;
  
	
	
}
void shijue(void)
{
	YAW_shijue_POS.fdb=GYRO_YAW_ANGLE_GET_X;
	YAW_shijue_POS.ref=YAW_VISION;
	PID_Calc(&YAW_shijue_POS);
	YAW_shijue_SPD.ref=YAW_shijue_POS.output;	
  YAW_shijue_SPD.fdb=GYRO_G_Z_XHH;
 	PID_Calc(&YAW_shijue_SPD);
	pid_out[0]=YAW_shijue_SPD.output;
//-------------------------------------------
	PITCH_shijue_POS.fdb=GYRO_YAW_ANGLE_GET_X;
	PITCH_shijue_POS.ref=PITCH_VISION;
	PID_Calc(&PITCH_shijue_POS);
	PITCH_shijue_SPD.ref=PITCH_shijue_POS.output;	
  PITCH_shijue_SPD.fdb=GYRO_G_Z_XHH;
 	PID_Calc(&PITCH_shijue_SPD);
	pid_out[1]=-PITCH_shijue_SPD.output;
	
	
	
}
u8 CAN1_send[8];
void gimbal_CAN(void)
{
	CAN1_send[0]=pid_out[0] >>8;
	CAN1_send[1]=pid_out[0] ;
	CAN1_send[2]=pid_out[1] >>8;
	CAN1_send[3]=pid_out[1] ;
	CAN1_send[4]=0;
	CAN1_send[5]=0;
	CAN1_Send_Msg( 0x1ff, CAN1_send, 8);	
}