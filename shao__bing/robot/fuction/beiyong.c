///******************************************未识别到巡逻模式下控制电机*************************************/
//#define BUFFER 5
//float Gimbal_Patrol_Yaw_Mid;  
//u8 gimbal_patrol_cnt = 0;
//void Gimbal_Motor_Set_patrol() // 云台巡逻模式下，发送数据给YAW-4310,PITCH6020电机,不控制拨盘2006
//{
//	short pid_out[2];
//	u8 canbuf_yaw[2]; // 定义can发送数据数组
//	u8 canbuf_pitch_bopan[6]; // 巡逻不打弹
//	
//	if(gimbal_patrol_cnt == 0){
//	Gimbal_Patrol_Yaw_Mid = GYRO_YAW_ANGLE_GET_X; // 记录当前云台的角度
//		gimbal_patrol_cnt = 1;
//	}
//patrol_yaw_set+=(gimbal_direction[0] * patrol_yaw_change+Gimbal_Patrol_Yaw_Mid);

//	// 4310pid计算
//	//  判断限位并切换方向
//	if (gimbal_motor_info[0].angle < PATROL_GIMBAL_YAW_LIMIT_LEFT + BUFFER)
//	{							 // 限位判断方式控制6020 --可能不太好
//		gimbal_direction[0] = 1; // 左转
//	}
//	else if (gimbal_motor_info[0].angle > PATROL_GIMBAL_YAW_LIMIT_RIGHT - BUFFER)
//	{
//		gimbal_direction[0] = -1; // 右转
//	}	
//	// 根据方向更新 patrol_yaw_set
//	patrol_yaw_set += (gimbal_direction[0] * patrol_yaw_change);
//	// 边界限制
//	if (patrol_yaw_set > PATROL_GIMBAL_YAW_LIMIT_RIGHT)
//	{
//		patrol_yaw_set = PATROL_GIMBAL_YAW_LIMIT_RIGHT;
//	}
//	else if (patrol_yaw_set < PATROL_GIMBAL_YAW_LIMIT_LEFT)
//	{
//		patrol_yaw_set = PATROL_GIMBAL_YAW_LIMIT_LEFT;
//	}

//	if (gimbal_motor_info[0].angle == GIMBAL_YAW_MID)
//		patrol_yaw_set = GYRO_YAW_ANGLE_GET_X; // 在中间的时候变成陀螺仪的值

//	YAW_POS_PID.fdb = GYRO_YAW_ANGLE_GET_X;
//	YAW_POS_PID.ref = patrol_yaw_set; // 巡逻模式控制yaw轴
//	PID_Calc(&YAW_POS_PID);
//	yaw_temp = YAW_POS_PID.output;
//	YAW_SPD_PID.fdb = GYRO_G_Z_XHH;
//	YAW_SPD_PID.ref = yaw_temp;
//	PID_Calc(&YAW_SPD_PID);
//	pid_out[0] = YAW_SPD_PID.output;
//	canbuf_yaw[0] = pid_out[0] >> 8;
//	canbuf_yaw[1] = pid_out[0];
//	CAN1_Send_Msg(0x3FE, canbuf_yaw, 2);//发送数据     达妙j4310_YAW       在摩擦轮里面发送

//	// pitch轴6020pid计算
//	//  判断限位并切换方向
//	if (gimbal_motor_info[1].angle < PATROL_GIMBAL_PITCH_LIMIT_UP + BUFFER)
//	{
//		gimbal_direction[1] = 1; // 上转
//	}
//	else if (gimbal_motor_info[1].angle > PATROL_GIMBAL_PITCH_LIMIT_DOWN - BUFFER)
//	{
//		gimbal_direction[1] = -1; // 下转
//	}
//	// 根据方向更新 patrol_yaw_set
//	patrol_pitch_set += (gimbal_direction[1] * patrol_pitch_change);

//	// 边界限制
//	if (patrol_pitch_set > PATROL_GIMBAL_PITCH_LIMIT_DOWN)
//	{
//		patrol_pitch_set = PATROL_GIMBAL_PITCH_LIMIT_DOWN;
//	}
//	else if (patrol_pitch_set < PATROL_GIMBAL_PITCH_LIMIT_UP)
//	{
//		patrol_pitch_set = PATROL_GIMBAL_PITCH_LIMIT_UP;
//	}

//	//	 patrol_pitch_set=10*sin(patrol_pitch_change*time2);   //位置式sin函数控制pitch  --可能不太好
//	//	time2 += 0.021;
//	//	patrol_pitch_set = 0;  //

//	PITCH_POS_PID.fdb = -GYRO_PITCH_ANGLE_GET_X;
//	PITCH_POS_PID.ref = -patrol_pitch_set; // 巡逻模式控制pitch轴
//	PID_Calc(&PITCH_POS_PID);
//	pitch_temp = PITCH_POS_PID.output;
//	PITCH_SPD_PID.fdb = -GYRO_G_X_XHH;
//	PITCH_SPD_PID.ref = pitch_temp;
//	PID_Calc(&PITCH_SPD_PID);
//	pid_out[1] = PITCH_SPD_PID.output;

//	canbuf_pitch_bopan[0] = 0;
//	canbuf_pitch_bopan[1] = 0;
//	canbuf_pitch_bopan[2] = pid_out[1] >> 8;
//	canbuf_pitch_bopan[3] = pid_out[1];
//	// 拨弹电机数据，在此发送避免控制错误（分开发送会有0和数据间隔发送，影响控制）巡逻的时候不发送

//	canbuf_pitch_bopan[4] = 0;
//	canbuf_pitch_bopan[5] = 0;

//	CAN1_Send_Msg(0x1FF, canbuf_pitch_bopan, 6); // 发送数据     GM6020_pitch  拨盘不控制
//}

//float yaw_pos_ff = 6.0f; // yaw位置前馈控制
//float yaw_spd_ff = 0.5f; // yaw速度前馈控制

//float pitch_pos_ff = 0.0f; // pitch位置前馈控制
//float pitch_spd_ff = 0.0f; // pitch速度前馈控制
///*//////////////////////////////////////////测试巡逻模式//////////////////////////////////////////////////*/
//void Gimbal_Motor_pitch_Speed_Set_patrol() // 云台巡逻模式下，发送数据给PITCH-6020
//{
//	short pid_out[2];
//	u8 canbuf[8];

//	//	         // 判断限位并切换方向
//	//         if (gimbal_motor_info[0].angle < PATROL_GIMBAL_YAW_LIMIT_LEFT){
//	//             gimbal_direction[0] = 1;  // 左转
//	//         } else if (gimbal_motor_info[0].angle> PATROL_GIMBAL_YAW_LIMIT_RIGHT) {
//	//             gimbal_direction[0] = -1;   // 右转
//	//         }
//	//         // 根据方向更新 patrol_yaw_set
//	//         patrol_yaw_set += (gimbal_direction[0] * patrol_yaw_change);
//	//

//	patrol_yaw_set = 60 * sin(patrol_yaw_change * time1);
//	time1 += 0.005;
//	patrol_yaw_set = 0;

//	YAW_POS_PID.fdb = GYRO_YAW_ANGLE_GET_X;
//	YAW_POS_PID.ref = patrol_yaw_set; // 巡逻模式控制yaw轴
//	PID_Calc(&YAW_POS_PID);
//	// yaw_temp = YAW_POS_PID.output;

//	yaw_temp = YAW_POS_PID.output + yaw_pos_ff * patrol_yaw_set + yaw_spd_ff * GYRO_G_Z_XHH; // yaw的速度位置前馈控制

//	YAW_SPD_PID.fdb = GYRO_G_Z_XHH;
//	YAW_SPD_PID.ref = yaw_temp;
//	PID_Calc(&YAW_SPD_PID);
//	pid_out[0] = YAW_SPD_PID.output;

//	//         // 判断限位并切换方向
//	//         if (gimbal_motor_info[1].angle < PATROL_GIMBAL_PITCH_LIMIT_UP){
//	//             gimbal_direction[1] = 1;  // 上转
//	//         } else if (gimbal_motor_info[1].angle> PATROL_GIMBAL_PITCH_LIMIT_DOWN) {
//	//             gimbal_direction[1] = -1;   // 下转
//	//         }
//	//         // 根据方向更新 patrol_yaw_set
//	//         patrol_pitch_set += (gimbal_direction[1] * patrol_pitch_change);

//	// patrol_pitch_set=10*sin(patrol_pitch_change*time2);

//	patrol_pitch_set = 10 * sin(patrol_pitch_change * time2);
//	time2 += 0.021;
//	patrol_pitch_set = 0;

//	PITCH_POS_PID.fdb = -GYRO_PITCH_ANGLE_GET_X;
//	PITCH_POS_PID.ref = -patrol_pitch_set; // 巡逻模式控制pitch轴
//	PID_Calc(&PITCH_POS_PID);
//	pitch_temp = PITCH_POS_PID.output;
//	PITCH_SPD_PID.fdb = -GYRO_G_X_XHH;
//	PITCH_SPD_PID.ref = pitch_temp;
//	PID_Calc(&PITCH_SPD_PID);
//	pid_out[1] = PITCH_SPD_PID.output;

//	canbuf[0] = pid_out[0] >> 8;
//	canbuf[1] = pid_out[0];
//	canbuf[2] = pid_out[1] >> 8;
//	canbuf[3] = pid_out[1];
//	// 拨弹电机数据，在此发送避免控制错误（分开发送会有0和数据间隔发送，影响控制）
//	canbuf[4] = 0;
//	canbuf[5] = 0;
//	//
//	//	canbuf[4] = ammunition_canbuf[4];
//	//	canbuf[5] = ammunition_canbuf[5];
//	canbuf[6] = 0;
//	canbuf[7] = 0;
//	CAN1_Send_Msg(0x1ff, canbuf, 8); // 发送数据     gm_6020_PITCH      和摩擦轮一起发送
//}

///**********************************视觉发送过来云台相关的数据*******************************/
//extern volatile float YAW_VISION;
//extern volatile float PITCH_VISION;

///******************************************识别到后控制电机**********************************/
//void Gimbal_Motor_Set_identify() // 视觉那边识别到后，发送数据给YAW-4310和6020  拨盘需判断
//{
//	short pid_out[2];
//	 u8 canbuf_yaw[2];
//	u8 canbuf_pitch_bodan[8];
//	// yaw 4310pid计算
//	YAW_POS_VISION_PID.fdb = GYRO_YAW_ANGLE_GET_X;
//	YAW_POS_VISION_PID.ref = YAW_VISION; // 视觉传过来的数据
//	PID_Calc(&YAW_POS_VISION_PID);
//	yaw_temp = YAW_POS_VISION_PID.output;
//	YAW_SPD_VISION_PID.fdb = -GYRO_G_Z_XHH;
//	YAW_SPD_VISION_PID.ref = -yaw_temp;
//	PID_Calc(&YAW_POS_VISION_PID);
//	pid_out[0] = YAW_POS_VISION_PID.output;
//	canbuf_yaw[0] = pid_out[0] >> 8;
//	canbuf_yaw[1] = pid_out[0];
//	CAN1_Send_Msg(0x3FE, canbuf_yaw, 2); // 发送数据     达妙j4310_YAW

//	// pitch 6020pid计算
//	PITCH_POS_VISION_PID.fdb = -GYRO_PITCH_ANGLE_GET_X;
//	PITCH_POS_VISION_PID.ref = PITCH_VISION; // 视觉传过来的数据
//	PID_Calc(&PITCH_POS_VISION_PID);
//	pitch_temp = PITCH_POS_VISION_PID.output;
//	PITCH_SPD_VISION_PID.fdb = GYRO_G_X_XHH;
//	PITCH_SPD_VISION_PID.ref = pitch_temp;
//	PID_Calc(&PITCH_POS_VISION_PID);
//	pid_out[1] = PITCH_POS_VISION_PID.output;

//	canbuf_pitch_bodan[0] = 0;
//	canbuf_pitch_bodan[1] = 0;
//	canbuf_pitch_bodan[2] = pid_out[1] >> 8;
//	canbuf_pitch_bodan[3] = pid_out[1];
//	// 拨弹电机数据，在此发送避免控制错误（分开发送会有0和数据间隔发送，影响控制）
//	if (buff_fire == 1)
//	{
//		canbuf_pitch_bodan[4] = ammunition_canbuf[4];
//		canbuf_pitch_bodan[5] = ammunition_canbuf[5];
//	}
//	else if (buff_fire == 0)
//	{
//		canbuf_pitch_bodan[4] = 0;
//		canbuf_pitch_bodan[5] = 0;
//	}
//	CAN1_Send_Msg(0x1ff, canbuf_pitch_bodan, 6); // 发送数据     gm_6020_PITCH      和摩擦轮一起发送
//}


