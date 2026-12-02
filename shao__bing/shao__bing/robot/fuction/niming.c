#include "niming.h"
#include "main.h"
#include "usart.h"
uint8_t data_to_send[100];
 
//通过F1帧发送2个uint16类型的数据
void ANO_DT_Send_F1(uint16_t _a, uint16_t _b)
{
	uint8_t _cnt = 0;
	uint16_t i = 0;
    uint8_t sumcheck = 0;
	uint8_t addcheck = 0;
	uint16_t flen = data_to_send[4] + data_to_send[5] * 256;
	
	data_to_send[_cnt++] = 0xAB;//帧头
	data_to_send[_cnt++] = 0x00;//源地址
    data_to_send[_cnt++] = 0xFF;//目标地址
    data_to_send[_cnt++] = 0xF1;//功能码
    data_to_send[_cnt++] = 0x04; //数据长度
	data_to_send[_cnt++] = 0x00;
	//单片机为小端模式-低地址存放低位数据，匿名上位机要求先发低位数据，所以先发低地址
	data_to_send[_cnt++] = BYTE0(_a);       
    data_to_send[_cnt++] = BYTE1(_a);
	
    data_to_send[_cnt++] = BYTE0(_b);
    data_to_send[_cnt++] = BYTE1(_b);
	
	for ( i = 0; i < (flen+6); i++)
    {
        sumcheck += data_to_send[i];//和校验
        addcheck += sumcheck;//附加校验
    }
    data_to_send[_cnt++] = sumcheck;
    data_to_send[_cnt++] = addcheck;
	HAL_UART_Transmit_DMA(&huart1,data_to_send,_cnt);//这里是串口发送函数
}
void ANO_DT_Send_F2(float a1,float b1){





    
}
