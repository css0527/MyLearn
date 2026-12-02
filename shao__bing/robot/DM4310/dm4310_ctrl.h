#ifndef __DM4310_CTRL_H__
#define __DM4310_CTRL_H__
#include "main.h"
#include "dm4310_drv.h"

extern int8_t motor_id;

typedef enum
{
	Motor1=0,
	Motor2,
	Motor3,
	Motor4,
	Motor5,
	Motor6,
	Motor7,
	Motor8,
	num
} motor_num;

extern motor_t motor[num];

void dm4310_motor_init(void);
void ctrl_enable(void);
void ctrl_disable(void);
void ctrl_set(void);
void ctrl_clear_para(void);
void ctrl_clear_err(void);
void ctrl_add(void);
void ctrl_minus(void);
void ctrl_send(void);
void ctrl_enable_chassis_all(void);
void pos_speed_judge_ctrl(hcan_t* hcan,uint16_t motor_id, float pos, float vel);
void ctrl_disable_chassis_all(void);

#endif /* __DM4310_CTRL_H__ */

