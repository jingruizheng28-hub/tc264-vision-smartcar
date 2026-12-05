/*
 * My_Pid.h
 *
 *  Created on: 2026年7月31日
 *      Author: Lenovo
 */

#ifndef CODE_MY_PID_H_
#define CODE_MY_PID_H_

#include "zf_common_headfile.h"

//速度环PID结构体定义
typedef struct
{
        float exval;                //期望的状态
        float nowval;               //现在的状态
        float kp;                   //比例系数
        float ki;                   //积分系数
        float kd;                   //微分系数
        float nowError;             //现在的误差
        float lastError;            //上次的误差
        float beforeError;          //上上次的误差
        float sumError;             //积分
        float sumErrMax;            //积分限幅
        float dError;               //微分
        float d2Error;              //二次微分
        float increase;             //增量（输出的暂时存储变量）
        float out;                  //输出值
        float maxout;               //最大速度
}PID;


//方向环PID结构体定义
typedef struct
{
    int16 exval;
    int16 nowval;
    float Up;
    float Ui;
    float Ud;
    float kp1;
    float kp2;
    float kd;
    float ki;
    int16 nowError;
    int16 lastError;
    int16 beforeError;
    float out;
    float maxout;
}ServoControlCamTypedef;

//函数声明
float Position_PID(float *pid_params,PID *pid,float _exval,float _nowval);  //位置式
float Incremental_PID(float *pid_params,PID *pid,float _exval,float _nowval);  //增量式
float ServoPosition_PID(float *pid_params,ServoControlCamTypedef *pid,int16 _exval,int16 _nowval); //位置式（舵机）







#endif /* CODE_MY_PID_H_ */
