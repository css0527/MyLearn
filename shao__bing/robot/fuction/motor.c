#include "motor.h"
#include "struct_typedef.h"
#include "chassis_power.h"
#include "cmsis_os.h"
#include "bsp_usart.h"
#include "main.h"
#include "bsp_rng.h"
#include "chassis.h"
#include "gimbal.h"
#include "ammunition_feed.h"
#include "can.h"
#include "detect_task.h"
#include "shoot_fric.h"
//#include "BMI088.h"

u8 Can1_ReceiveBuffer[8];		//can1接收缓冲区
u8 Can2_ReceiveBuffer[8];		//can2接收缓冲区
uint8_t chassis_C_can_send_data[8];
static CAN_TxHeaderTypeDef  chassis_C_tx_message;
/**
  * @brief          hal库CAN回调函数,接收电机数据
  * @param[in]      hcan:CAN句柄指针
  * @retval         none
  */
void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan)
{
    CAN_RxHeaderTypeDef rx_header1,rx_header2;
    uint8_t rx_data1[8],rx_data2[8];
	
	if(hcan == &hcan1){

		HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO0, &rx_header1, rx_data1);

		static uint8_t i = 0;
//            //get motor id
		for( i = 0; i < rx_header1.DLC; ++i)
		{
			Can1_ReceiveBuffer[i] = rx_data1[i]; 
		}
	//从缓冲区提取信息


		Get_Gimbal_4310_Motor_Info( rx_header1.StdId, Can1_ReceiveBuffer);
		
//		Get_Power_Info( rx_header1.StdId, Can1_ReceiveBuffer);
//				Get_Chaojidianrong(rx_header1.StdId,Can1_ReceiveBuffer);
		receive_from_C_board_navgation(rx_header1.StdId,Can1_ReceiveBuffer);
//		receive_from_C_board_selfaiming(rx_header1.StdId,Can1_ReceiveBuffer);
		
//		Get_C_Motor_Info( rx_header1.StdId, Can1_ReceiveBuffer);
	}		
	
	if(hcan == &hcan2){

		HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO0, &rx_header2, rx_data2);

		static uint8_t i = 0;
//            //get motor id
		for( i = 0; i < rx_header2.DLC; ++i)
		{
			Can2_ReceiveBuffer[i] = rx_data2[i];
		}
	Get_Chassis_Motor_Info( rx_header2.StdId, Can2_ReceiveBuffer);
	Get_Gimbal_6020_Motor_Info( rx_header2.StdId, Can2_ReceiveBuffer);
	Get_Ammunition_Motor_Info( rx_header2.StdId, Can2_ReceiveBuffer);
	Get_Shoot_Motor_Info( rx_header2.StdId, Can2_ReceiveBuffer);
	}			
}

//CAN1发送函数（标准ID）
void CAN1_Send_Msg( uint32_t stdid, u8 *msg, u8 len)
{
//	u8 mbox;
	u16 i = 0;
	u8 TxData[8];
	uint32_t send_mail_box;
	CAN_TxHeaderTypeDef TxMessage;
	TxMessage.StdId = stdid;
	TxMessage.ExtId = 0x12;
	TxMessage.IDE = 0;			//标准标识符
	TxMessage.RTR = 0;			//数据帧
	TxMessage.DLC = len;
	
	for( i = 0; i < len; ++i)
		TxData[i] = msg[i];
	
//	while (HAL_CAN_IsTxMessagePending(&hcan1, CAN_TX_MAILBOX0 | CAN_TX_MAILBOX1 | CAN_TX_MAILBOX2)) {
//    osDelay(1);  // 等待邮箱空闲
//}
HAL_CAN_AddTxMessage(&hcan1, &TxMessage, TxData, &send_mail_box);


}

void CAN2_Send_Msg( uint32_t stdid, u8 *msg, u8 len)
{

	u16 i = 0;
	u8 TxData[8];
	uint32_t send_mail_box;
	CAN_TxHeaderTypeDef TxMessage;
	TxMessage.StdId = stdid;
	TxMessage.ExtId = 0x12;
	TxMessage.IDE = 0;			//标准标识符
	TxMessage.RTR = 0;			//数据帧
	TxMessage.DLC = len;
	
	for( i = 0; i < len; ++i)
		TxData[i] = msg[i];
	HAL_CAN_AddTxMessage(&hcan2, &TxMessage, TxData, &send_mail_box);
}
void CAN_cmd_chassis_C(can_chassis_transmit_t can_transmit_data)
{
    uint32_t send_mail_box;
    chassis_C_tx_message.StdId = CAN_C_ID;
    chassis_C_tx_message.IDE = CAN_ID_STD;
    chassis_C_tx_message.RTR = CAN_RTR_DATA;
    chassis_C_tx_message.DLC = 0x08;
    chassis_C_can_send_data[0] = (uint8_t)(can_transmit_data.pitch>>8);
	  chassis_C_can_send_data[1] = (uint8_t)(can_transmit_data.pitch);
    chassis_C_can_send_data[2] = (uint8_t)(can_transmit_data.yaw>>8);
    chassis_C_can_send_data[3] = (uint8_t)(can_transmit_data.yaw);
    chassis_C_can_send_data[4] = (uint8_t)can_transmit_data.s[0];
    chassis_C_can_send_data[5] = (uint8_t)can_transmit_data.s[1] ;
    chassis_C_can_send_data[6] = (uint8_t)(can_transmit_data.muzzle_heat1);
    chassis_C_can_send_data[7] = (uint8_t)(can_transmit_data.muzzle_heat2);
    
    HAL_CAN_AddTxMessage(&hcan2, &chassis_C_tx_message, chassis_C_can_send_data, &send_mail_box);
}

can_chassis_transmit_rx can_rx_data;
union INS_union ins;

void Get_C_Motor_Info( uint32_t motor_id, u8 *canbuf_receive)
{
	if(motor_id==0x102)
	{
		can_rx_data.muzzle_heat1=canbuf_receive[0];
		can_rx_data.muzzle_heat2=canbuf_receive[1];
		for(uint8_t i=0;i<4;i++)
			ins.b[i]=canbuf_receive[2+i];
		can_rx_data.ins_yaw=ins.a;
	}
}

