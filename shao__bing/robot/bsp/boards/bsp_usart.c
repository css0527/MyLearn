#include "bsp_usart.h"
#include "main.h"
#include "bsp_buzzer.h"
#include "detect_task.h"
#include <string.h>
#include "usb_task.h"
#include "st_version.h"
#include "gimbal.h"
#include "gimbal_ctrl.h"
#define RX_BUFFER_SIZE 17

#define VISION_DMA_RXBUF_SIZE 8 // 接收缓存区大小

unsigned char vision_dma_rxbuf[VISION_DMA_RXBUF_SIZE];
unsigned char RxBuffer[20];
//extern gimbal_motor_back gimbal_motor_info[2];
extern UART_HandleTypeDef huart1;
extern DMA_HandleTypeDef hdma_usart1_tx;
extern UART_HandleTypeDef huart6;
extern DMA_HandleTypeDef hdma_usart6_rx;
extern DMA_HandleTypeDef hdma_usart6_tx;

void vision_data_UARTget(uint8_t *RxBuffer);

//void usart1_tx_dma_init(void)
//{

//    // enable the DMA transfer for the receiver and tramsmit request
//    // 使能DMA串口接收和发送
//    SET_BIT(huart1.Instance->CR3, USART_CR3_DMAR);
//    SET_BIT(huart1.Instance->CR3, USART_CR3_DMAT);

//    // disable DMA
//    // 失效DMA
//    __HAL_DMA_DISABLE(&hdma_usart1_tx);

//    while (hdma_usart1_tx.Instance->CR & DMA_SxCR_EN)
//    {
//        __HAL_DMA_DISABLE(&hdma_usart1_tx);
//    }

//    hdma_usart1_tx.Instance->PAR = (uint32_t) & (USART1->DR);
//    hdma_usart1_tx.Instance->M0AR = (uint32_t)(NULL);
//    hdma_usart1_tx.Instance->NDTR = 0;
//}
void usart1_tx_dma_init(void)
{

    //enable the DMA transfer for the receiver and tramsmit request
    //使能DMA串口接收和发送
    SET_BIT(huart1.Instance->CR3, USART_CR3_DMAR);
    SET_BIT(huart1.Instance->CR3, USART_CR3_DMAT);

    //disable DMA
    //失效DMA
    __HAL_DMA_DISABLE(&hdma_usart1_tx);

    while(hdma_usart1_tx.Instance->CR & DMA_SxCR_EN)
    {
        __HAL_DMA_DISABLE(&hdma_usart1_tx);
    }

    hdma_usart1_tx.Instance->PAR = (uint32_t) & (USART1->DR);
    hdma_usart1_tx.Instance->M0AR = (uint32_t)(NULL);
    hdma_usart1_tx.Instance->NDTR = 0;


}

void usart1_tx_dma_enable(uint8_t *data, uint16_t len)
{
    //disable DMA
    //失效DMA
    __HAL_DMA_DISABLE(&hdma_usart1_tx);

    while(hdma_usart1_tx.Instance->CR & DMA_SxCR_EN)
    {
        __HAL_DMA_DISABLE(&hdma_usart1_tx);
    }

    __HAL_DMA_CLEAR_FLAG(&hdma_usart1_tx, DMA_HISR_TCIF7);

    hdma_usart1_tx.Instance->M0AR = (uint32_t)(data);
    __HAL_DMA_SET_COUNTER(&hdma_usart1_tx, len);

    __HAL_DMA_ENABLE(&hdma_usart1_tx);
}


void usart6_init(uint8_t *rx1_buf, uint8_t *rx2_buf, uint16_t dma_buf_num)
{

    // enable the DMA transfer for the receiver and tramsmit request
    // 使能DMA串口接收和发送
    SET_BIT(huart6.Instance->CR3, USART_CR3_DMAR);
    SET_BIT(huart6.Instance->CR3, USART_CR3_DMAT);

    // enalbe idle interrupt
    // 使能空闲中断
    __HAL_UART_ENABLE_IT(&huart6, UART_IT_IDLE);

    // disable DMA
    // 失效DMA
    __HAL_DMA_DISABLE(&hdma_usart6_rx);

    while (hdma_usart6_rx.Instance->CR & DMA_SxCR_EN)
    {
        __HAL_DMA_DISABLE(&hdma_usart6_rx);
    }

    __HAL_DMA_CLEAR_FLAG(&hdma_usart6_rx, DMA_LISR_TCIF1);

    hdma_usart6_rx.Instance->PAR = (uint32_t) & (USART6->DR);
    // memory buffer 1
    // 内存缓冲区1
    hdma_usart6_rx.Instance->M0AR = (uint32_t)(rx1_buf);
    // memory buffer 2
    // 内存缓冲区2
    hdma_usart6_rx.Instance->M1AR = (uint32_t)(rx2_buf);
    // data length
    // 数据长度
    __HAL_DMA_SET_COUNTER(&hdma_usart6_rx, dma_buf_num);

    // enable double memory buffer
    // 使能双缓冲区
    SET_BIT(hdma_usart6_rx.Instance->CR, DMA_SxCR_DBM);

    // enable DMA
    // 使能DMA
    __HAL_DMA_ENABLE(&hdma_usart6_rx);

    // disable DMA
    // 失效DMA
    __HAL_DMA_DISABLE(&hdma_usart6_tx);

    while (hdma_usart6_tx.Instance->CR & DMA_SxCR_EN)
    {
        __HAL_DMA_DISABLE(&hdma_usart6_tx);
    }

    hdma_usart6_tx.Instance->PAR = (uint32_t) & (USART6->DR);
}

void usart6_tx_dma_enable(uint8_t *data, uint16_t len)
{
    // disable DMA
    // 失效DMA
    __HAL_DMA_DISABLE(&hdma_usart6_tx);

    while (hdma_usart6_tx.Instance->CR & DMA_SxCR_EN)
    {
        __HAL_DMA_DISABLE(&hdma_usart6_tx);
    }

    __HAL_DMA_CLEAR_FLAG(&hdma_usart6_tx, DMA_HISR_TCIF6);

    hdma_usart6_tx.Instance->M0AR = (uint32_t)(data);
    __HAL_DMA_SET_COUNTER(&hdma_usart6_tx, len);

    __HAL_DMA_ENABLE(&hdma_usart6_tx);
}

void usart1_init(uint8_t *rx1_buf,  uint16_t dma_buf_num)
{

    //enable the DMA transfer for the receiver and tramsmit request
    //使能DMA串口接收和发送
    SET_BIT(huart6.Instance->CR3, USART_CR3_DMAR);
    SET_BIT(huart6.Instance->CR3, USART_CR3_DMAT);

    //enalbe idle interrupt
    //使能空闲中断
    __HAL_UART_ENABLE_IT(&huart6, UART_IT_IDLE);



    //disable DMA
    //失效DMA
    __HAL_DMA_DISABLE(&hdma_usart6_rx);
    
    while(hdma_usart6_rx.Instance->CR & DMA_SxCR_EN)
    {
        __HAL_DMA_DISABLE(&hdma_usart6_rx);
    }

    __HAL_DMA_CLEAR_FLAG(&hdma_usart6_rx, DMA_LISR_TCIF1);

    hdma_usart6_rx.Instance->PAR = (uint32_t) & (USART6->DR);
    //memory buffer 1
    //内存缓冲区1
    hdma_usart6_rx.Instance->M0AR = (uint32_t)(rx1_buf);
//    //memory buffer 2
//    //内存缓冲区2
//    hdma_usart6_rx.Instance->M1AR = (uint32_t)(rx2_buf);
    //data length
    //数据长度
    __HAL_DMA_SET_COUNTER(&hdma_usart6_rx, dma_buf_num);

    //enable double memory buffer
    //使能双缓冲区
    SET_BIT(hdma_usart6_rx.Instance->CR, DMA_SxCR_DBM);

    //enable DMA
    //使能DMA
    __HAL_DMA_ENABLE(&hdma_usart6_rx);


    //disable DMA
    //失效DMA
    __HAL_DMA_DISABLE(&hdma_usart6_tx);

    while(hdma_usart6_tx.Instance->CR & DMA_SxCR_EN)
    {
        __HAL_DMA_DISABLE(&hdma_usart6_tx);
    }

    hdma_usart6_tx.Instance->PAR = (uint32_t) & (USART6->DR);

}

int RX_FLAG=0;

//使用串口空闲中断
void USART1_IRQHandler(void)
{
	static uint8_t res = 0,rxConut=0;
	if(__HAL_UART_GET_FLAG(&huart1,UART_FLAG_RXNE) != RESET)
	{
		//HAL_UART_Receive(&huart1,&res,1,0x1fff);
		res=huart1.Instance->DR;
		if(!RX_FLAG){
			RxBuffer[rxConut++]=res;
			if(rxConut==RX_BUFFER_SIZE)
				RX_FLAG=1;		
		}
		__HAL_UART_CLEAR_FLAG(&huart1,UART_FLAG_RXNE);
	}

	if(__HAL_UART_GET_FLAG(&huart1,UART_FLAG_IDLE) != RESET)  //接收到一帧数据
	{		
		//while(__HAL_UART_GET_FLAG(&huart1,UART_FLAG_TC) != SET);
	
		//HAL_UART_Transmit(&UART1_HandleStructure,pData,len,1000);
		//发
		res=huart1.Instance->DR;
		RX_FLAG=0;
		vision_data_UARTget(RxBuffer);
		rxConut = 0;
		//__HAL_UART_CLEAR_IDLEFLAG(&huart1);
		__HAL_UART_CLEAR_FLAG(&huart1,UART_FLAG_IDLE);
	}
}

void usart1_Init(void)
{
    __HAL_UART_ENABLE_IT(&huart1, UART_IT_RXNE); // 接收中断
    __HAL_UART_ENABLE_IT(&huart1, UART_IT_IDLE); // 空闲中断
}

uint8_t vision_buffer[17];

uint16_t lenth;
int id;


int VISION_CNT = 0;
//int buff_fire = 0;

float last_yaw_notzero = 0;
float last_pitch_notzero = 0;

extern int distinguish;
//extern int buff_auto_status;
extern uint16_t change_gimbal_patrol_identify_flag;

union shijue_union vx_vision, vy_vision, vz_vision; // 导航数据
//union shijue_union pitch_patrol_vision;             // 视觉发的pitch数据数据
union shijue_union vyaw_vision;                     // 变速小陀螺数据

union shijue_union pitch_vision_set, yaw_vision_set,distence; // 视觉数据

/// @brief 导航数据相关变量
volatile float PITCH_VISION_PATROL;
volatile float VX_VISION, VY_VISION, VZ_VISION;
//volatile float VYAW_VISION;

volatile u8 gimbal_patrol_flag;                 // 云台巡逻标志 0不巡逻  1巡逻
volatile float v_omega_spin;                    // 小陀螺速度
//volatile u8 fire_flag;                          // 开火标志     0不开火  1开火
 u8 navigation_flag;                    // 导航标志     0不导航  1导航
volatile u8 Self_aiming_flag;                   // 自瞄标志     0不识别  1识别

volatile float PITCH_VISION,YAW_VISION,PITCH_VISION_LAST,YAW_VISION_LAST,DISTENCE;
#define shaobing 1
#define baibu 0
extern volatile float GYRO_YAW_ANGLE_GET_X, GYRO_G_Z_XHH;
extern volatile float GYRO_PITCH_ANGLE_GET_X, GYRO_G_X_XHH;
///@brief end
#if baibu
void vision_data_UARTget(uint8_t *RxBuffer)                        //读取视觉
{
	int i,yaw,pitch,fire;
 	yaw = 0;
	pitch = 0;
	PITCH_VISION_LAST=PITCH_VISION;	
	VISION_CNT++;														//	VISION_CNT=1
	for(i=0;i<RX_BUFFER_SIZE;i++)
	{
		vision_buffer[i] = RxBuffer[i];								//读取信息
	}
	if( vision_buffer[0] == 0xED && vision_buffer[11] == 0xEC)							//首位0xED 末尾0xEC
	{	
		for(int i=0;i<4;i++)
		{
			yaw_vision_set.b[i]=vision_buffer[i+1];//yaw   1 2 3 4 位
			pitch_vision_set.b[i]=vision_buffer[i+5];//pitch 5 6 7 8 位
		}
			PITCH_VISION=pitch_vision_set.a;
		if(vision_buffer[9]==0x77){
				buzzer_on(95, 10000); 
				distinguish=1;//5位检测到0x77 蜂鸣器开
		}
		else if(vision_buffer[9]==0x88){
				buzzer_on(95, 10000); 
				distinguish=3;//5位检测到0x77 蜂鸣器开
		}
		else
		{
			buzzer_on(10,2000);

			PITCH_VISION=GYRO_PITCH_ANGLE_GET_X;
			distinguish=0;
		}
		if(vision_buffer[10]==0x55){
//			buff_auto_status=1;																								//5位检测到0x55 1 风车模式
		}
		if(vision_buffer[10]==0x00){
//			buff_auto_status=0;																								//5位检测到0x00 0 装甲板模式
		}
//		if(buff_auto_status==1&&vision_buffer[6]==0x11)
//			buff_fire=40;																											//风车模式且6位0x11   buff_fire在射击control函数里用为判断
		
//		PITCH_VISION=pitch_vision.a;
		YAW_VISION=yaw_vision_set.a;																								//pitch yaw数据处理
		last_yaw_notzero=YAW_VISION;																				//测算出的YAW	赋给last_yaw_notzero
	}	
	else 																																	//如果没收到 
	{
		buzzer_off();
		PITCH_VISION=0.0f;
		YAW_VISION=last_yaw_notzero;                                       //蜂鸣器关，PITCH=0，YAW_VISION等于上一次的last_yaw_notzero 
	}
}

#endif


#if shaobing
extern volatile float GYRO_YAW_ANGLE_GET_X, GYRO_G_Z_XHH;
extern volatile float GYRO_PITCH_ANGLE_GET_X, GYRO_G_X_XHH;
void vision_data_UARTget(uint8_t *RxBuffer)                        //读取视觉
{
	int i,yaw,pitch,fire;
 	yaw = 0;
	pitch = 0;
	PITCH_VISION_LAST=PITCH_VISION;	

	VISION_CNT++;														//	VISION_CNT=1
	for(i=0;i<RX_BUFFER_SIZE;i++)
	{
		vision_buffer[i] = RxBuffer[i];								//读取信息
	}
	#define shaobing1 1
	#if shaobing1
	if( vision_buffer[0] == 0xED && vision_buffer[15] == 0xEC)							//首位0xED 末尾0xEC
	{	
		for(int i=0;i<4;i++)
		{	
			pitch_vision_set.b[i]=vision_buffer[i+1];//yaw   1 2 3 4 位     //新
			yaw_vision_set.b[i]=vision_buffer[i+5];//pitch 5 6 7 8 位
		distence.b[i]=vision_buffer[i+11];
//			yaw_vision_set.b[i]=vision_buffer[i+1];//yaw   1 2 3 4 位
//			pitch_vision_set.b[i]=vision_buffer[i+5];//pitch 5 6 7 8 位
			
		}
		
		if(vision_buffer[9]==0x01){           //0x77旧
//				buzzer_on(95, 10000); 
				distinguish=1;//5位检测到0x77 蜂鸣器开	   打弹
		}
		else if(vision_buffer[9]==0x00||vision_buffer[9]==0x02||vision_buffer[9]==0x03||vision_buffer[9]==0x04){    //0x88旧
//				buzzer_on(95, 10000);																		//测算出的YAW	赋给last_yaw_notzero
				distinguish=0;//5位检测到0x77 蜂鸣器开   不打弹
		}
//		
//			Self_aiming_flag =1;
		if(vision_buffer[10]==0x61){
			buzzer_on(95, 10000); 
//			buff_auto_status=1;																								//5位检测到0x55 1 风车模式
			Self_aiming_flag =1;
		}
	else if(vision_buffer[10]==0x62){
		 buzzer_on(10,2000);
//			buff_auto_status=0;																								//5位检测到0x00 0 装甲板模式
		  Self_aiming_flag=0;
		PITCH_VISION=0;
		YAW_VISION=last_yaw_notzero;                           
		}

//				else
//		{
//			

//			Self_aiming_flag=0;
////    PITCH_VISION=PITCH_VISION_LAST;
////		YAW_VISION=last_yaw_notzero;	
////			distinguish=0;
//		}

		
		PITCH_VISION=pitch_vision_set.a/100.0f;
		YAW_VISION=yaw_vision_set.a/100.0f;																								//pitch yaw数据处理
		DISTENCE=distence.a;
//		PITCH_VISION=pitch_vision_set.a;
//		YAW_VISION=yaw_vision_set.a;																								//pitch yaw数据处理
		last_yaw_notzero=YAW_VISION;																				//测算出的YAW	赋给last_yaw_notzero
		last_pitch_notzero=PITCH_VISION;
	}	
	#endif
	
	#define shaobing2 0
	#if shaobing2
	if( vision_buffer[0] == 0xff && vision_buffer[15] == 0x0d)							//首位0xED 末尾0xEC
	{	
		
			if(vision_buffer[1]==0x01){           //0x77旧
//				buzzer_on(95, 10000); 
				distinguish=1;//5位检测到0x77 蜂鸣器开	   打弹
		}
		else if(vision_buffer[1]==0x00){    //0x88旧
//				buzzer_on(95, 10000);																		//测算出的YAW	赋给last_yaw_notzero
				distinguish=0;//5位检测到0x77 蜂鸣器开   不打弹
		}
		for(int i=0;i<4;i++)
		{	
		
			pitch_vision_set.b[i]=vision_buffer[i+2];//yaw  
			yaw_vision_set.b[i]=vision_buffer[i+6];//pitch 
		distence.b[i]=vision_buffer[i+10];

			
		}
		

	
			Self_aiming_flag =1;
		if(vision_buffer[10]==0x61){
			buzzer_on(95, 10000); 
//			buff_auto_status=1;																								//5位检测到0x55 1 风车模式
			Self_aiming_flag =1;
		}
	else if(vision_buffer[10]==0x62){
		 buzzer_on(10,2000);
//			buff_auto_status=0;																								//5位检测到0x00 0 装甲板模式
		  Self_aiming_flag=0;
		PITCH_VISION=0;
		YAW_VISION=last_yaw_notzero;                           
		}

//				else
//		{
//			

//			Self_aiming_flag=0;
////    PITCH_VISION=PITCH_VISION_LAST;
////		YAW_VISION=last_yaw_notzero;	
////			distinguish=0;
//		}

		
		PITCH_VISION=pitch_vision_set.a/100.0f;
		YAW_VISION=yaw_vision_set.a/100.0f;																								//pitch yaw数据处理
		DISTENCE=distence.a/100.0f;
//		PITCH_VISION=pitch_vision_set.a;
//		YAW_VISION=yaw_vision_set.a;																								//pitch yaw数据处理
		last_yaw_notzero=YAW_VISION;																				//测算出的YAW	赋给last_yaw_notzero
		last_pitch_notzero=PITCH_VISION;
	}	
#endif
	else if (vision_buffer[0] == 0xAA && vision_buffer[16] == 0xBB) // 导航接收
    {
			  navigation_flag = 1;
	      lenth = vision_buffer[1]; // 总长度
        id = vision_buffer[2];    // 消息id
        for (int i = 0; i < 4; i++)
        {
            vx_vision.b[i] = vision_buffer[i + 3];  // vx   3  4  5  6    位
            vy_vision.b[i] = vision_buffer[i + 7];  // vy   7  8  9  10   位
            vz_vision.b[i] = vision_buffer[i + 11]; // vz   11 12 13 14   位
        }

        VX_VISION = vx_vision.a / 1000;
        VY_VISION = vy_vision.a / 1000;
        VZ_VISION = vz_vision.a / 1000;

        if (VX_VISION > 3)VX_VISION = 3;            
        if (VX_VISION < -3)  VX_VISION = -3;          
        if (VY_VISION > 3)VX_VISION = 3;            
        if (VY_VISION < -3)VX_VISION = -3;      
        if (VZ_VISION > 3)  VX_VISION = 3;  
        if (VZ_VISION < -3) VX_VISION = -3;
           
    }
			else 																																	//如果没收到 
	{
		
		buzzer_off();
 	  navigation_flag = 0;
		Self_aiming_flag=0;
		PITCH_VISION=last_pitch_notzero;
		YAW_VISION=last_yaw_notzero;                                       //蜂鸣器关，PITCH=0，YAW_VISION等于上一次的last_yaw_notzero 
	}
	
}

void receive_from_C_board_navgation(uint32_t id, u8 *canbuf_receive) {
    if (canbuf_receive == NULL) return;

    if (id == 0x110) {
        // 解析速度信息（short → float，还原放大1000倍的值）
        int16_t vx = (canbuf_receive[0] << 8) | canbuf_receive[1];
        int16_t vy = (canbuf_receive[2] << 8) | canbuf_receive[3];
        int16_t vz = (canbuf_receive[4] << 8) | canbuf_receive[5];
//        int16_t vomega=(canbuf_receive[6] << 8) | canbuf_receive[7]
        VX_VISION = vx / 1000.0f;
        VY_VISION = vy / 1000.0f;
        VZ_VISION = vz / 1000.0f;
         
       v_omega_spin = ((u8)canbuf_receive[6]) / 10.0f;  // 关键修改点
        navigation_flag = canbuf_receive[7];
//			if(	(VX_VISION>-0.12&&VX_VISION<0.12)&&(VY_VISION>-0.12&&VY_VISION<0.12))navigation_flag=0;
						if(	VX_VISION==0&&VY_VISION==0)navigation_flag=0;
			
    }
}

void receive_from_C_board_selfaiming(uint32_t id, u8 *canbuf_receive){
    if (canbuf_receive == NULL) return;

    if (id == 0x120) {
     int16_t  yaw  = (canbuf_receive[0] << 8) | canbuf_receive[1];
     int16_t pitch = (canbuf_receive[2] << 8) | canbuf_receive[3];

YAW_VISION=yaw/1000.0f;
PITCH_VISION=pitch/1000.0f;			
			
	  Self_aiming_flag=canbuf_receive[4];
    distinguish=canbuf_receive[5];			
		}
}


#endif