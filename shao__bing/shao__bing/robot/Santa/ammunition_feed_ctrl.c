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

extern volatile int shoot_num;
extern RC_ctrl_t rc_ctrl;
extern ramp_function_source_t fric1_ramp,fric2_ramp;        //射击数据
extern uint16_t fric_pwm1,fric_pwm2;
int danda;

//拨弹初始化

extern Game_info game_info;
void Ammunition_Init(void)
{
	Ammunition_pid_init();
}

