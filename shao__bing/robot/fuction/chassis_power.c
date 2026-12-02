#include "chassis_power.h"
#include "chassis.h"
#include "usart.h"
#include "motor.h"
#include "referee_st.h"
 int temp_v,temp_i;
float chassis_pmax(void)
{
//	if(game_info.power_heat_data.chassisPowerBuffer>WD)
//		return(((game_info.power_heat_data.chassisPowerBuffer-WD)/T_POWER)+80);
//	else
		return 100.0f;
}

void chassis_power(short *motor_current)
{
	short i;
	float pmax,current_c,voltage_c,imax,k;
//	current_c=(float)game_info.power_heat_data.chassis_current/1000;
//	voltage_c=(float)game_info.power_heat_data.chassis_volt/1000;
	imax=pmax/voltage_c;
	//printf("v=%f\r\n",voltage_c);
	//printf("c=%f\r\n",current_c);
	//printf("p=%f\r\n",voltage_c*current_c);
	pmax=80.0;
	imax=pmax/voltage_c;
	k=imax/current_c;
	//printf("c_s:%d\r\n",current_sum);
	
	if(current_c< imax)
		return;
	else
	{
		//printf("jingru\r\n");
		for(i=0;i<4;i++)
		{
			motor_current[i]=(short)(k*motor_current[i]);
		}
	}
}
void Get_Power_Info(uint32_t id, u8 *canbuf_receive)
{
	//float power_v,power_i;
	u16 t[4];
//			printf("123\r\n");
//	printf("id%d\r\n",id);
//		printf("i=%fA\r\n",temp_i/1000.0);
	if(id==0x211)
	{
		t[0]=canbuf_receive[0] << 8 | canbuf_receive[1];
		t[1]=canbuf_receive[2] << 8 | canbuf_receive[3];
		t[2]=canbuf_receive[4] << 8 | canbuf_receive[5];
		t[3]=canbuf_receive[6] << 8 | canbuf_receive[7];
		temp_v=t[0] << 16 | t[1];
		temp_i=t[2] << 16 | t[3];
//		printf("qwe\r\n");
//		printf("v=%fV\r\n",temp_v/1000.0);
//		printf("i=%fA\r\n",temp_i/1000.0);
	}
}
// void test ()
// {
// 
// 
// printf("v=%fV\r\n",temp_v/1000.0);
// printf("i=%fA\r\n",temp_i/1000.0);
// }

u16 temp;
extern Game_info game_info;						//裁判系统数据
void Send_Power_Cap(){
  
	u8 send[8];
temp=(game_info.game_robot_state.chassis_power_limit )* 100.0f;
	

	
//	send[0]=temp>>8;
//	send[1]=temp;
		send[1]=temp>>8;
  	send[0]=temp;
	
	CAN2_Send_Msg(0x210,send,8);
	
	
}
