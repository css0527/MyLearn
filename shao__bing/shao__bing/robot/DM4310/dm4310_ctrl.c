#include "dm4310_drv.h"
#include "dm4310_ctrl.h"
#include "can_driver.h"
#include "key_modlue.h"
#include "string.h"

motor_t motor[num];

int8_t motor_id = 1;

/**
************************************************************************
* @brief:      	dm4310_motor_init: DM4310电机初始化函数
* @param:      	void
* @retval:     	void
* @details:    	初始化三个DM4310型号的电机，设置默认参数和控制模式。
*               分别初始化Motor1和Motor2，设置ID、控制模式和命令模式等信息。
************************************************************************
**/
void dm4310_motor_init(void)
{
	// 初始化Motor1和Motor2的电机结构
	memset(&motor[Motor1], 0, sizeof(motor[Motor1]));
	memset(&motor[Motor2], 0, sizeof(motor[Motor2]));
	memset(&motor[Motor3], 0, sizeof(motor[Motor3]));
	memset(&motor[Motor4], 0, sizeof(motor[Motor4]));
	memset(&motor[Motor5], 0, sizeof(motor[Motor5]));
	memset(&motor[Motor6], 0, sizeof(motor[Motor6]));
	memset(&motor[Motor7], 0, sizeof(motor[Motor7]));
	memset(&motor[Motor8], 0, sizeof(motor[Motor8]));

	// 设置Motor1的电机信息
	motor[Motor1].id = 1;
	motor[Motor1].ctrl.mode = 1;		// 0: MIT模式   1: 位置速度模式   2: 速度模式
	motor[Motor1].cmd.mode = 1;

	// 设置Motor2的电机信息
	motor[Motor2].id = 2;
	motor[Motor2].ctrl.mode = 1;
	motor[Motor2].cmd.mode = 1;
	
	// 设置Motor3的电机信息
	motor[Motor3].id = 3;
	motor[Motor3].ctrl.mode = 1;
	motor[Motor3].cmd.mode = 1;
	
	// 设置Motor4的电机信息
	motor[Motor4].id = 4;
	motor[Motor4].ctrl.mode = 1;
	motor[Motor4].cmd.mode = 1;
	
	// 设置Motor5的电机信息
	motor[Motor5].id = 5;
	motor[Motor5].ctrl.mode = 1;
	motor[Motor5].cmd.mode = 1;
	
	// 设置Motor6的电机信息
	motor[Motor6].id = 6;
	motor[Motor6].ctrl.mode = 1;
	motor[Motor6].cmd.mode = 1;
	
	// 设置Motor7的电机信息
	motor[Motor7].id = 7;
	motor[Motor7].ctrl.mode = 1;
	motor[Motor7].cmd.mode = 1;
	
	// 设置Motor8的电机信息
	motor[Motor8].id = 8;
	motor[Motor8].ctrl.mode = 1;
	motor[Motor8].cmd.mode = 1;
	
	ctrl_enable_chassis_all();
	
}
/**
************************************************************************
* @brief:      	motor_para_add: 修改电机参数函数
* @param[in]:   motor:   指向motor_t结构的指针，包含电机参数信息
* @retval:     	void
* @details:    	根据当前LCD标志位（lcd_flag），修改指定电机的参数信息。
*               根据lcd_flag的不同，可修改电机ID、控制模式、位置设定、速度设定、
*               扭矩设定、比例增益和微分增益等参数。
************************************************************************
**/
void motor_para_add(motor_t *motor)
{
	switch(1/*lcd_flag*/)
	{
		case 0:
			motor_id += 1;
			if (motor_id > num)
				motor_id = 1;
			break;
		case 1:
			motor->ctrl.mode += 1;
			if (motor->ctrl.mode > 2)
				motor->ctrl.mode = 0;
			break;
		case 2:
			motor->cmd.pos_set += 1.0f;
			break;
		case 3:
			motor->cmd.vel_set += 1.0f;
			break;
		case 4:
			motor->cmd.tor_set += 1.0f;
			break;
		case 5:
			motor->cmd.kp_set += 1.0f;
			break;
		case 6:
			motor->cmd.kd_set += 0.5f;
			break;
	}
}
/**
************************************************************************
* @brief:      	motor_para_minus: 减小电机参数函数
* @param[in]:   motor:   指向motor_t结构的指针，包含电机参数信息
* @retval:     	void
* @details:    	根据当前LCD标志位（lcd_flag），减小指定电机的参数信息。
*               根据lcd_flag的不同，可减小电机ID、控制模式、位置设定、速度设定、
*               扭矩设定、比例增益和微分增益等参数。
************************************************************************
**/
void motor_para_minus(motor_t *motor)
{
	switch(1/*lcd_flag*/)
	{
		case 0:
			motor_id -= 1;
			if (motor_id < 1)
				motor_id = num;
			break;
		case 1:
			motor->ctrl.mode -= 1;
			if (motor->ctrl.mode < 0)
				motor->ctrl.mode = 2;
			break;
		case 2:
			motor->cmd.pos_set -= 1.0f;
			break;
		case 3:
			motor->cmd.vel_set -= 1.0f;
			break;
		case 4:
			motor->cmd.tor_set -= 1.0f;
			break;
		case 5:
			motor->cmd.kp_set -= 1.0f;
			break;
		case 6:
			motor->cmd.kd_set -= 0.5f;
			break;
	}
}
/**
************************************************************************
* @brief:      	ctrl_enable: 启用电机控制函数
* @param:      	void
* @retval:     	void
* @details:    	根据当前电机ID（motor_id），启用对应的电机控制。
*               设置指定电机的启动标志，并调用dm4310_enable函数启用电机。
************************************************************************
**/
void ctrl_enable(void)
{
	switch(motor_id)
	{
		case 1:
			// 启用Motor1的电机控制
			motor[Motor1].start_flag = 1;
			dm4310_enable(&hcan1, &motor[Motor1]);
			break;
//		case 2:
//			// 启用Motor2的电机控制
//			motor[Motor2].start_flag = 1;
//			dm4310_enable(&hcan2, &motor[Motor2]);
//			break;
		case 3:
			// 启用Motor3的电机控制
			motor[Motor3].start_flag = 1;
			dm4310_enable(&hcan1, &motor[Motor3]);
			break;
	}
}
/**
************************************************************************
* @brief:      	ctrl_enable_chassis_all: 启用所有底盘电机控制函数（）
* @param:      	void
* @retval:     	void
* @details:    	启用底盘对应的电机控制。
*               设置指定电机的启动标志，并调用dm4310_enable函数启用电机。
************************************************************************
**/
void ctrl_enable_chassis_all(void)
{
//	motor_num M_number;
//	for(M_number=Motor1;M_number<num;M_number++)
//	{
//	motor[M_number].start_flag = 1;
//			dm4310_enable(&hcan1, &motor[M_number]);
//	}
		motor[0].start_flag = 1;
		motor[1].start_flag = 1;
		motor[2].start_flag = 1;
		motor[3].start_flag = 1;
		motor[4].start_flag = 1;
		motor[5].start_flag = 1;
		motor[6].start_flag = 1;
		motor[7].start_flag = 1;
		dm4310_enable(&hcan1, &motor[0]);
		dm4310_enable(&hcan1, &motor[1]);
		dm4310_enable(&hcan1, &motor[2]);
		dm4310_enable(&hcan1, &motor[3]);
		dm4310_enable(&hcan1, &motor[4]);
		dm4310_enable(&hcan1, &motor[5]);
		dm4310_enable(&hcan1, &motor[6]);
		dm4310_enable(&hcan1, &motor[7]);
			
}
/**
************************************************************************
* @brief:      	ctrl_enable_disable_all: 禁用所有底盘电机控制函数（）
* @param:      	void
* @retval:     	void
* @details:    	禁用底盘对应的电机控制。
*               设置指定电机的启动标志，并调用dm4310_disable函数启用电机。
************************************************************************
**/
void ctrl_disable_chassis_all(void)
{

		motor[0].start_flag = 0;
		motor[1].start_flag = 0;
		motor[2].start_flag = 0;
		motor[3].start_flag = 0;
		motor[4].start_flag = 0;
		motor[5].start_flag = 0;
		motor[6].start_flag = 0;
		motor[7].start_flag = 0;
		dm4310_disable(&hcan1, &motor[0]);
		dm4310_disable(&hcan1, &motor[1]);
		dm4310_disable(&hcan1, &motor[2]);
		dm4310_disable(&hcan1, &motor[3]);
		dm4310_disable(&hcan1, &motor[4]);
		dm4310_disable(&hcan1, &motor[5]);
		dm4310_disable(&hcan1, &motor[6]);
		dm4310_disable(&hcan1, &motor[7]);
			
}
/**
************************************************************************
* @brief:      	ctrl_disable: 禁用电机控制函数
* @param:      	void
* @retval:     	void
* @details:    	根据当前电机ID（motor_id），禁用对应的电机控制。
*               设置指定电机的启动标志为0，并调用dm4310_disable函数禁用电机。
************************************************************************
**/
void ctrl_disable(void)
{
	switch(motor_id)
	{
		case 1:
			// 禁用Motor1的电机控制
			motor[Motor1].start_flag = 0;
			dm4310_disable(&hcan1, &motor[Motor1]);
			break;
//		case 2:
//			// 禁用Motor2的电机控制
//			motor[Motor2].start_flag = 0;
//			dm4310_disable(&hcan2, &motor[Motor2]);
//			break;
		case 3:
			// 禁用Motor2的电机控制
			motor[Motor3].start_flag = 0;
			dm4310_disable(&hcan1, &motor[Motor3]);
			break;
	}
}
/**
************************************************************************
* @brief:      	ctrl_set: 设置电机参数函数
* @param:      	void
* @retval:     	void
* @details:    	根据当前电机ID（motor_id），设置对应电机的参数。
*               调用dm4310_set函数设置指定电机的参数，以响应外部命令。
************************************************************************
**/
void ctrl_set(void)
{
	switch(motor_id)
	{
		case 1:
			// 设置Motor1的电机参数
			dm4310_set(&motor[Motor1]);
			break;
		case 2:
			// 设置Motor2的电机参数
			dm4310_set(&motor[Motor2]);
			break;
		case 3:
			// 设置Motor3的电机参数
			dm4310_set(&motor[Motor3]);
			break;
	}
}
/**
************************************************************************
* @brief:      	ctrl_clear_para: 清除电机参数函数
* @param:      	void
* @retval:     	void
* @details:    	根据当前电机ID（motor_id），清除对应电机的参数。
*               调用dm4310_clear函数清除指定电机的参数，以响应外部命令。
************************************************************************
**/
void ctrl_clear_para(void)
{
	switch(motor_id)
	{
		case 1:
			// 清除Motor1的电机参数
			dm4310_clear_para(&motor[Motor1]);
			break;
		case 2:
			// 清除Motor2的电机参数
			dm4310_clear_para(&motor[Motor2]);
			break;
		case 3:
			// 清除Motor2的电机参数
			dm4310_clear_para(&motor[Motor3]);
			break;
	}
}
/**
************************************************************************
* @brief:      	ctrl_clear_err: 清除电机错误信息
* @param:      	void
* @retval:     	void
* @details:    	根据当前电机ID（motor_id），清除对应电机的参数。
*               调用dm4310_clear函数清除指定电机的参数，以响应外部命令。
************************************************************************
**/
//void ctrl_clear_err(void)
//{
//	switch(motor_id)
//	{
//		case 1:
//			// 清除Motor1的电机错误参数
//			dm4310_clear_err(&hcan1, &motor[Motor1]);
//			break;
//		case 2:
//			// 清除Motor2的电机错误参数
//			dm4310_clear_err(&hcan2, &motor[Motor2]);
//			break;
//		case 3:
//			// 清除Motor3的电机错误参数
//			dm4310_clear_err(&hcan1, &motor[Motor3]);
//			break;
//	}
//}
/**
************************************************************************
* @brief:      	ctrl_add: 增加电机参数函数
* @param:      	void
* @retval:     	void
* @details:    	根据当前电机ID（motor_id），增加对应电机的参数。
*               调用motor_para_add函数增加指定电机的参数，以响应外部命令。
************************************************************************
**/
void ctrl_add(void)
{
	switch(motor_id)
	{
		case 1:
			// 增加Motor1的电机参数
			motor_para_add(&motor[Motor1]);
			break;
		case 2:
			// 增加Motor2的电机参数
			motor_para_add(&motor[Motor2]);
			break;
		case 3:
			// 增加Motor3的电机参数
			motor_para_add(&motor[Motor3]);
			break;
	}
}
/**
************************************************************************
* @brief:      	ctrl_minus: 减少电机参数函数
* @param:      	void
* @retval:     	void
* @details:    	根据当前电机ID（motor_id），减少对应电机的参数。
*               调用motor_para_minus函数减少指定电机的参数，以响应外部命令。
************************************************************************
**/
void ctrl_minus(void)
{
	switch(motor_id)
	{
		case 1:
			// 减少Motor1的电机参数
			motor_para_minus(&motor[Motor1]);
			break;
		case 2:
			// 减少Motor2的电机参数
			motor_para_minus(&motor[Motor2]);
			break;
		case 3:
			// 减少Motor3的电机参数
			motor_para_minus(&motor[Motor3]);
			break;
	}
}
/**
************************************************************************
* @brief:      	ctrl_send: 发送电机控制命令函数
* @param:      	void
* @retval:     	void
* @details:    	根据当前电机ID（motor_id），向对应电机发送控制命令。
*               调用dm4310_ctrl_send函数向指定电机发送控制命令，以响应外部命令。
************************************************************************
**/
//void ctrl_send(void)
//{
//	switch(motor_id)
//	{
//		case 1:
//			 // 向Motor1发送控制命令
//			dm4310_ctrl_send(&hcan1, &motor[Motor1]);
//			break;
//		case 2:
//			 // 向Motor2发送控制命令
//			dm4310_ctrl_send(&hcan2, &motor[Motor2]);
//			break;
//		case 3:
//			 // 向Motor3发送控制命令
//			dm4310_ctrl_send(&hcan1, &motor[Motor3]);
//			break;
//	}
//}
/**
************************************************************************
* @brief:      	Singl_ctrl_send: 发送电机控制命令函数
* @param:      	void
* @retval:     	void
* @details:    	根据当前电机ID（motor_id），向对应电机发送控制命令。
*               调用dm4310_ctrl_send函数向指定电机发送控制命令，以响应外部命令。
************************************************************************
**/
void Singl_ctrl_send(motor_t*dm_motor )
{
			 // 向Motor发送控制命令
			dm4310_ctrl_send(&hcan1, dm_motor);
	
}
/**
************************************************************************
* @brief:      	can1_rx_callback: CAN1接收回调函数
* @param:      	void
* @retval:     	void
* @details:    	处理CAN1接收中断回调，根据接收到的ID和数据，执行相应的处理。
*               当接收到ID为0时，调用dm4310_fbdata函数更新Motor的反馈数据。
************************************************************************
**/
//void can1_rx_callback(void)
//{
//	uint16_t rec_id;
//	uint8_t rx_data[8] = {0};
//	canx_receive_data(&hcan1, &rec_id, rx_data);
//	switch (rec_id)
//	{
// 		case 0: 
//			{
//				switch ((rx_data[0])&0x0F)
//				{
//					case 11: dm4310_fbdata(&motor[Motor1], rx_data); break;
//					case 12: dm4310_fbdata(&motor[Motor3], rx_data); break;
//				}
//				
//			} break;
//	}
//}
///**
//************************************************************************
//* @brief:      	can1_rx_callback: CAN1接收回调函数
//* @param:      	void
//* @retval:     	void
//* @details:    	处理CAN1接收中断回调，根据接收到的ID和数据，执行相应的处理。
//*               当接收到ID为0时，调用dm4310_fbdata函数更新Motor的反馈数据。
//************************************************************************
//**/
void can1_rx_callback(void)
{
	uint16_t rec_id;
	uint8_t rx_data[8] = {0};
	canx_receive_data(&hcan1, &rec_id, rx_data);
	//switch (rec_id)
	//{
 	//	case 0: 
	//		{
				switch (rx_data[0]&0x0F)
				{
					case 1: dm4310_fbdata(&motor[Motor1], rx_data); break;
					case 2: dm4310_fbdata(&motor[Motor2], rx_data); break;
					case 3: dm4310_fbdata(&motor[Motor3], rx_data); break;
					case 4: dm4310_fbdata(&motor[Motor4], rx_data); break;
					case 5: dm4310_fbdata(&motor[Motor5], rx_data); break;
					case 6: dm4310_fbdata(&motor[Motor6], rx_data); break;
					case 7: dm4310_fbdata(&motor[Motor7], rx_data); break;
					case 8: dm4310_fbdata(&motor[Motor8], rx_data); break;
				}
				
	//		} break;
	//}
}
/**
************************************************************************
* @brief:      	can1_rx_callback: CAN2接收回调函数
* @param:      	void
* @retval:     	void
* @details:    	处理CAN1接收中断回调，根据接收到的ID和数据，执行相应的处理。
*               当接收到ID为0时，调用dm4310_fbdata函数更新Motor的反馈数据。
************************************************************************
**/
uint16_t rec_id;
//void can2_rx_callback(void)
//{
//	
//	uint8_t rx_data[8] = {0};
//	canx_receive_data(&hcan2, &rec_id, rx_data);
//	switch (rec_id)
//	{
//		case 0: dm4310_fbdata(&motor[Motor2], rx_data); break;
//	}
//}
/**
************************************************************************
* @brief:      	pos_speed_ctrl: 位置速度控制函数
* @param[in]:   hcan:			指向CAN_HandleTypeDef结构的指针，用于指定CAN总线
* @param[in]:   motor_id:	电机ID，指定目标电机
* @param[in]:   vel:			速度给定值
* @retval:     	void
* @details:    	通过CAN总线向电机发送位置速度控制命令
************************************************************************
**/
void pos_speed_judge_ctrl(hcan_t* hcan,uint16_t motor_id, float pos, float vel)
{
	uint8_t id=motor_id-1;
	if(motor[id].para.state==0)
	{
		dm4310_enable(&hcan1, &motor[id]);
		pos_speed_ctrl(hcan,motor_id,pos,vel);
	}
	else if(motor[id].para.state==1){
			pos_speed_ctrl(hcan,motor_id,pos,vel);
	}
}

