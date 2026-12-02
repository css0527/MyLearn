#include "ammunition_feed_ctrl.h"
#include "main.h"
#include "ammunition_feed.h"
#include "remote_control.h"
#include "referee_st.h"
#include "cmsis_os.h"
#include "referee_usart_task_st.h"
#include "usart.h"
#include "bsp_fric.h"
#include "user_lib.h"
#include "voltage_task.h"
#include "init.h"
#include "bsp_laser.h"
#include "shoot_fric.h"


extern RC_ctrl_t rc_ctrl;
extern ramp_function_source_t fric1_ramp,fric2_ramp;        //射击数据
extern uint16_t fric_pwm1,fric_pwm2;


//拨弹初始化

extern Game_info game_info;
void Ammunition_Init(void)
{
	Ammunition_pid_init();
}

int now_power,BUTTEN_TRIG_PIN=0;	
uint32_t jam_cnt = 0;		//卡弹计时
uint32_t jam_t = 0;			//卡弹，电机反转计时
uint32_t con_s=0;
int inforbuff=0;
uint32_t single=0;

extern int distinguish;
 uint8_t shoot_num,sheng_dan;
void Ammunition_Ctrl(void)
{
//		BUTTEN_TRIG_PIN =HAL_GPIO_ReadPin(BUTTON_TRIG_GPIO_Port, BUTTON_TRIG_Pin);
		Shoot_fric_Ctrl();                    //摩擦轮控制
	
//		if(RC_Key_Read( RC_KEY_Q) == 1){single=1;inforbuff=1;}//单发
//		if(RC_Key_Read( RC_KEY_E) == 1){single=0;inforbuff=0;}//连发
//		if(single ==0){normal_shoot();}
//		if(single ==1){single_shoot();}


	now_power=game_info.game_robot_state.shooter_barrel_heat_limit - game_info.power_heat_data.shooter_id1_17mm_cooling_heat;//计算现有热量
	shoot_num=game_info.bullet_remaining_t.bullet_remaining_num_17mm;            //实时更新现有子弹数
	sheng_dan=now_power/10;        
	
		if(rc_ctrl.rc.s[0] == 1||(rc_ctrl.rc.s[0] == 3&&distinguish==1))	{
			if(sheng_dan>=8 && sheng_dan<45) 
				yaobai(-4500);  //3000  &&distinguish==1
			else Ammunition_Motor_Speed_Set(0);
		}
		else{
		Ammunition_Motor_Speed_Set(0);
		}

//	if( RC_Key_Read( RC_KEY_G) == 1)   //初始化
//	{	
//	 RM_init();	
//	}
	
}


void normal_shoot()
{
//	uint8_t shoot_num,sheng_dan;
//	now_power=game_info.game_robot_state.shooter_barrel_heat_limit - game_info.power_heat_data.shooter_id1_17mm_cooling_heat;//计算现有热量
//	shoot_num=game_info.bullet_remaining_t.bullet_remaining_num_17mm;            //实时更新现有子弹数
//	sheng_dan=now_power/10;                  //计算还可以打几个弹
//	  正常播弹
// if(now_power<20)
//  {
//		Ammunition_Motor_Speed_Set(0);
//	}
//	else
//	{
	//判断是否拨弹（遥控器控制，热量限制）
//	if(rc_ctrl.rc.s[0] == 1 || rc_ctrl.mouse.press_l == 1)
//	 {
//			yaobai(500);

//	 }
//	else Ammunition_Motor_Speed_Set(0);
//}
}
void single_shoot()							//单发
{
			if(rc_ctrl.mouse.press_l == 1)
		{
			if(BUTTEN_TRIG_PIN==1)
			{
					Ammunition_Motor_Speed_Set(-1000);
			}
			if(BUTTEN_TRIG_PIN==0)
			{
					Ammunition_Motor_Speed_Set(0);
			}
		}
		if(rc_ctrl.mouse.press_l != 1)
		{
					if(BUTTEN_TRIG_PIN==0)
					{
						yaobai(-2000);
					}	
					if(BUTTEN_TRIG_PIN==1)
						Ammunition_Motor_Speed_Set(0);	
		}
}

void yaobai(short speed_2006)  // 卡弹处理函数
{
    static int is_reversing = 0;  // 标记是否处于反转状态

    if (jam_t > 0)  // 反转模式
    {
        Ammunition_Motor_Speed_Set(speed_2006);  // 设置为反转速度
        jam_t--;  // 反转时间倒计时
        con_s++;

        // 判断反转是否成功疏通
        if (ammunition_motor_info.rpm < 10 && con_s > 27)  
        {
            //Ammunition_Motor_Speed_Set(2100);  // 重新设置转动速度
					Ammunition_Motor_Speed_Set(-speed_2006);  // 重新设置转动速度
        }
    }
    else  // 正常拨弹模式
    {
        if (ABS(ammunition_motor_info.rpm) < 20)  // 检测转速判断是否卡弹
        {
            jam_cnt++;  // 卡弹计数增加
            if (jam_cnt > 25) 
            {
                jam_t = 27;  // 设定反转时间
                is_reversing = 1;  // 进入反转状态
            }
        }
        else  // 正常状态
        {
            jam_cnt = 0;
            con_s = 0;
            is_reversing = 0;
            Ammunition_Motor_Speed_Set(-speed_2006);  // 正常速度
        }
    }
}
