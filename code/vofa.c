#include "vofa.h"

typedef union
{
    float float_data;//存入数据
    uint8 byte_data[4];//将存入的数据拆成四个字节，然后发送
} VofaFloatUnion;

static volatile float vofa_center_error = 0.0f;
static volatile float vofa_servo_offset = 0.0f;

static volatile float vofa_left_target = 0.0f;
static volatile float vofa_left_actual = 0.0f;

static volatile float vofa_right_target = 0.0f;
static volatile float vofa_right_actual = 0.0f;
static volatile float vofa_wheel_distance = 0.0f;
static volatile float vofa_turn_left_integral = 0.0f;
static volatile float vofa_turn_right_integral = 0.0f;

static volatile uint8 vofa_send_pending = 0U;




void VOFA_Send_Data(
    float center_error_data,
    float servo_offset_data,
    float left_target_data,
    float left_actual_data,
    float right_target_data,
    float right_actual_data,
    float wheel_distance_data,
    float turn_left_integral_data,
    float turn_right_integral_data
)//Vofa发送数据函数
{
    uint8 channel;
    uint8 byte;
    VofaFloatUnion data[9];

    data[0].float_data = center_error_data;
    data[1].float_data = servo_offset_data;
    data[2].float_data = left_target_data;
    data[3].float_data = left_actual_data;
    data[4].float_data = right_target_data;
    data[5].float_data = right_actual_data;
    data[6].float_data = wheel_distance_data;
    data[7].float_data = turn_left_integral_data;
    data[8].float_data = turn_right_integral_data;

    for(channel = 0; channel < 9; channel++)
    {
        for(byte = 0; byte < 4; byte++)
        {
            wireless_uart_send_byte(data[channel].byte_data[byte]);//拆成四个字节发送
        }
    }

    // VOFA+ JustFloat帧尾
    wireless_uart_send_byte(0x00);
    wireless_uart_send_byte(0x00);
    wireless_uart_send_byte(0x80);
    wireless_uart_send_byte(0x7F);
}



void VOFA_Update_Data(
    float center_error_data,
    float servo_offset_data,
    float left_target_data,
    float left_actual_data,
    float right_target_data,
    float right_actual_data,
    float wheel_distance_data,
    float turn_left_integral_data,
    float turn_right_integral_data
)
{
    vofa_center_error = center_error_data;
    vofa_servo_offset = servo_offset_data;

    vofa_left_target = left_target_data;
    vofa_left_actual = left_actual_data;

    vofa_right_target = right_target_data;
    vofa_right_actual = right_actual_data;
    vofa_wheel_distance = wheel_distance_data;
    vofa_turn_left_integral = turn_left_integral_data;
    vofa_turn_right_integral = turn_right_integral_data;

    // 通知主循环：有一组新数据可以发送
    vofa_send_pending = 1U;
}

void VOFA_Send_Task(void)
{
    float center_error_snapshot;
    float servo_offset_snapshot;
    float left_target_snapshot;
    float left_actual_snapshot;
    float right_target_snapshot;
    float right_actual_snapshot;
    float wheel_distance_snapshot;
    float turn_left_integral_snapshot;
    float turn_right_integral_snapshot;

    if(0U == vofa_send_pending)
    {
        return;
    }
    else
    {
    center_error_snapshot = vofa_center_error;
    servo_offset_snapshot = vofa_servo_offset;

    left_target_snapshot = vofa_left_target;
    left_actual_snapshot = vofa_left_actual;

    right_target_snapshot = vofa_right_target;
    right_actual_snapshot = vofa_right_actual;
    wheel_distance_snapshot = vofa_wheel_distance;
    turn_left_integral_snapshot = vofa_turn_left_integral;
    turn_right_integral_snapshot = vofa_turn_right_integral;

    // 清除发送请求，避免主循环反复发送同一组数据
    vofa_send_pending = 0U;

    VOFA_Send_Data(
        center_error_snapshot,
        servo_offset_snapshot,
        left_target_snapshot,
        left_actual_snapshot,
        right_target_snapshot,
        right_actual_snapshot,
        wheel_distance_snapshot,
        turn_left_integral_snapshot,
        turn_right_integral_snapshot
    );
    }
}
