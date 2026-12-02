#include "Wheel_Odometry.h"
#include "chassis.h"
Odometry odometry ;
extern chassis_motor_back chassis_motor_info[4];
	
float wheel_speeds[4];  // 单位 rad/s// 电机角速度 (从编码器获取)
void calculate_robot_velocity(float *vx, float *vy, float *omega_z) {
    // 运动学矩阵计算



	
	for(int i=0;i<4;i++){
	
	wheel_speeds[i]=chassis_motor_info[i].rpm;
	}
	
	
    float v1 = WHEEL_RADIUS * wheel_speeds[0];  // 前右轮
    float v2 = WHEEL_RADIUS * wheel_speeds[1];  // 前左轮
    float v3 = WHEEL_RADIUS * wheel_speeds[3];  // 后左轮
    float v4 = WHEEL_RADIUS * wheel_speeds[2];  // 后右轮

    *vx = (v1 + v2 + v3 + v4) / 4.0f;
    *vy = (-v1 + v2 - v3 + v4) / 4.0f;
    *omega_z = (-v1 + v2 + v3 - v4) / (4.0f * (ROBOT_LENGTH + ROBOT_WIDTH));
	
}
 extern float vx,vy,vyaw;
void update_odometry() {
//    float vx, vy, omega_z;
    calculate_robot_velocity(&vx, &vy, &vyaw);

    // 全局坐标系速度分量
    float vx_global = vx * cos(odometry.theta) - vy * sin(odometry.theta);
    float vy_global = vx * sin(odometry.theta) + vy * cos(odometry.theta);

    // 更新位姿
    odometry.x += vx_global * DELTA_T;
    odometry.y += vy_global * DELTA_T;
    odometry.theta += vyaw *  DELTA_T;

    // 角度归一化到 [-PI, PI]
    if (odometry.theta > PI) odometry.theta -= 2 * PI;
    if (odometry.theta < -PI) odometry.theta += 2 * PI;
	  odometry.theta=odometry.theta*180/PI;
}
