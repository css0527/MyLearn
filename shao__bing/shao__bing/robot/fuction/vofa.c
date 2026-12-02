#include "vofa.h"
#include "usart.h"
#include "pid_regulator.h"
#include "gimbal.h"
#include <string.h> // 引入 memcpy 的头文件

// 发送数据数组，包含 8 个 float 数据
float send_data[8];
extern PID_Regulator_t PITCH_SPD_PID, YAW_SPD_PID;
extern PID_Regulator_t PITCH_POS_PID, YAW_POS_PID;
extern volatile float GYRO_YAW_ANGLE_GET_X;

void vofa_send()
{
    // 准备发送的数据，填充到 send_data 数组中
    send_data[0] = YAW_POS_PID.ref;            // Yaw 轴位置 PID 的参考值
    send_data[1] = YAW_POS_PID.fdb;         // Yaw 轴位置 PID 的输出值
    send_data[2] = 0;          // Pitch 轴位置 PID 的参考值
    send_data[3] = 0;       // 获取的陀螺仪 YAW 角度

    // 创建一个 uint8_t 类型的数据缓冲区，用于存储 float 数据和标识符
    uint8_t data_to_send[24]; // 4 floats * 4 bytes each = 16 bytes + 4 bytes for identifiers

    // 使用 memcpy 将前四个 float 类型数据复制到 uint8_t 缓冲区中
    memcpy(data_to_send, send_data, 16);

    // 添加标识符
    data_to_send[16] = 0x00; // 标识符 1
    data_to_send[17] = 0x00; // 标识符 2
    data_to_send[18] = 0x80; // 标识符 3
    data_to_send[19] = 0x7f; // 标识符 4

    // 使用 HAL 库的 UART 传输函数发送数据，长度为 20 字节
    HAL_UART_Transmit(&huart6, data_to_send, 20, 0xffff);
}
