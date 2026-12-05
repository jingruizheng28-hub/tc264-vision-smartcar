#ifndef _DEVICE_H_
#define _DEVICE_H_

/*
 * 硬件层：
 * 1. 在这里定义经过确认的电机、编码器、舵机和按键引脚。
 * 2. 不要直接照搬其他车的引脚、PWM极性和编码器方向。
 */

#include "zf_common_headfile.h"

//所有引脚的定义

//LED引脚定义
#define LED1                    (P20_9)
#define LED2                    (P20_8)
#define LED3                    (P21_5)

//电机引脚定义
#define RIGHT_PWM      (ATOM0_CH5_P02_5)
#define RIGHT_IO       (P02_4)
#define LEFT_PWM       (ATOM0_CH7_P02_7)
#define LEFT_IO        (P02_6)
#define PWM_FREQ            17000

//编码器引脚定义
// 左轮——主板编码器2接口
#define Encoder_Left_Tim    TIM5_ENCODER
#define Encoder_Left_Count  TIM5_ENCODER_CH1_P10_3//计数引脚
#define Encoder_Left_Dir    TIM5_ENCODER_CH2_P10_1//方向引脚

// 右轮——主板编码器4接口
#define Encoder_Right_Tim   TIM6_ENCODER
#define Encoder_Right_Count TIM6_ENCODER_CH1_P20_3//计数引脚
#define Encoder_Right_Dir   TIM6_ENCODER_CH2_P20_0//方向引脚

//舵机引脚定义  之后再改吧
#define SERVO               (ATOM0_CH1_P33_9)
#define SERVO_FREQ           50
#define SERVO_CENTER_MID     760
#define SERVO_RIGHT_MIN      680
#define SERVO_LEFT_MAX       840
#define SERVO_OUT_MAX        80            // 以760为中心，左右安全偏移量均为80

//编码器结构体
typedef struct {
    float SpeedNow;
    float SpeedLast;
    float Acc;
    float Distance;
} EncoderTypedef;

extern EncoderTypedef Encoder, Encoder_L, Encoder_R,Wheel;

typedef struct{

        float TurnLeft_I;//左转积分
        float TurnRight_I;//右转积分
        char Yaw_I_Enable; //积分使能标志位

}IMUtypedef;
extern IMUtypedef IMU ;











//速度换算系数
#define DistanceK  120.0f   /* 编码器计数换算成实际距离的系数 (mm) */

/*==================== 全局变量（电机/舵机/状态） ====================*/
extern volatile int   pwm_r, pwm_l;
extern volatile int   PWM_R,PWM_L;
extern volatile float target_speed_L;   // 左轮 KEY_1/KEY_2 调整
extern volatile float target_speed_R;   // 右轮 KEY_3/KEY_4 调整
extern volatile int Start_Flag;
extern volatile float Servo_Out ;
extern volatile int   Servo_pwm ;

/*==================== 函数声明 ====================*/
// 初始化
void device_init(void);
void Motor_Init(void);
void Encoder_Init(void);
void Steering_Gear_Init(void);

// 周期函数
void Encoder_Read(void);
void Motor_Write(void);
void Servo_Ctrl(void);
void Encoder_Clear(void);

//赛道保护
void Protect(void);

/*==================== IMU ====================*/
#define IMU_DT   0.01f                 /* 积分周期 (s)  */

/* 角速度死区 (deg/s)：
   防止静止/抖动噪声被积累导致圆环提前误判。真车噪声大则适当调大 */
#define IMU_DEADBAND 1.5f

/* 开机零偏标定：延时等待内部稳定后开始采样(ms) */
#define IMU_CAL_STABLE_DELAY_MS  200
#define IMU_CAL_SAMPLE_NUM       100  /* 零偏采样次数 */

extern volatile float imu_gyro_z;      /* 零票之后的z轴角速度 (deg/s) */

void Imu_Init(void);                   
void Imu_Update(void);              






#endif
