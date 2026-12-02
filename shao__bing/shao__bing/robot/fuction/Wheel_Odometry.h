#ifndef WHEEL_ODOMETRY_H
#define WHEEL_ODOMETRY_H
#include "math.h"

// 机器人结构参数
#define WHEEL_RADIUS    0.04   // 轮子半径 (m)
#define ROBOT_LENGTH    0.3    // 机器人前后轮距离 (m)
#define ROBOT_WIDTH     0.3    // 机器人左右轮距离 (m)
#define PI              3.141592653589793

// 时间间隔 (定时器中断间隔时间)
#define DELTA_T         0.01   // 更新间隔 (s)

// 里程计结果
typedef struct {
    float x;        // 机器人全局 x 坐标 (m)
    float y;        // 机器人全局 y 坐标 (m)
    float theta;    // 机器人全局方向角 (rad)
} Odometry;

// 初始化里程计状态
extern Odometry odometry ;



void calculate_robot_velocity(float *vx, float *vy, float *omega_z);

void update_odometry();

#endif