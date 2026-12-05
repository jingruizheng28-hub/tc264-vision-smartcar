/*
 * My_Pid.c
 *
 *  Created on: 2026年7月31日
 *      Author: Lenovo
 */
#include "My_Pid.h"
#include"device.h"

#define SPEEDLOOP_Kp     0
#define SPEEDLOOP_Ki     1
#define SPEEDLOOP_Kd     2
#define SPEEDLOOP_Max    3
#define SUMERROR_MAX     4

#define SERVOCONTROL_Kp1  0
#define SERVOCONTROL_Kp2  1
#define SERVOCONTROL_Ki   2
#define SERVOCONTROL_Kd   3
#define SERVOCONTROL_MaxO 4


// --- 速度环参数（从学长的 Try_first 作为起点） ---
float speed_params[5] =
{
  6.60f,    // Kp:  误差100rpm → P输出100
  0.70f,    // Ki:  慢慢积累消除余差
  0.0f,    // Kd:  抑制超调
  3500.0f, // MaxOut: PWM最大占空比
  3500.0f  // SumErrMax: 积分上限
};

// --- 方向环参数 ---
float steer_params[5] =
{
  0.74f,    // Kp1: 基础P
  0.0f,    // Kp2: 非线性分量（先不用）
  0.0f,  // Ki先不用
  0.90f,    // Kd:  抑制画龙
  80.0f    //舵机打角限幅
};


//位置式PID
float Position_PID(float *pid_params,PID *pid,float _exval,float _nowval)
{
    //读取参数
       pid->kp = pid_params[SPEEDLOOP_Kp];
       pid->ki = pid_params[SPEEDLOOP_Ki];
       pid->kd = pid_params[SPEEDLOOP_Kd];
       pid->maxout = (float)pid_params[SPEEDLOOP_Max];
       pid->sumErrMax = (float)pid_params[SUMERROR_MAX];

       //运算
       pid->exval = _exval;
       pid->nowval = _nowval;

       //当前误差
       pid->nowError =  pid->exval - pid->nowval;
       pid->sumError +=  pid->nowError;
       pid->dError = pid->nowError - pid->lastError;
       pid->d2Error = pid->nowError - 2 * pid->lastError + pid->beforeError;
       pid->sumError = func_limit(pid->sumError,pid->sumErrMax);

       //增量
       pid->increase =
           pid->kp * pid->nowError +
           pid->ki * pid->sumError +
           pid->kd * pid->dError ;
       //更新误差
       pid->beforeError = pid->lastError;
       pid->lastError = pid->nowError;
       //限制幅度
       pid->out = func_limit(pid->increase,pid->maxout);
       //输出
       return pid->out;
}

//增量式PID
float Incremental_PID(float *pid_params,PID *pid,float _exval,float _nowval)
{   //读取参数
    pid->kp = pid_params[SPEEDLOOP_Kp];
    pid->ki = pid_params[SPEEDLOOP_Ki];
    pid->kd = pid_params[SPEEDLOOP_Kd];
    pid->maxout = (float)pid_params[SPEEDLOOP_Max];
    pid->sumErrMax = (float)pid_params[SUMERROR_MAX];
    //运算
    pid->exval = _exval;
    pid->nowval = _nowval;
    //当前误差
    pid->nowError =  pid->exval - pid->nowval;
    pid->sumError +=  pid->nowError;
    pid->dError = pid->nowError - pid->lastError;
    pid->d2Error = pid->nowError - 2 * pid->lastError + pid->beforeError;  //增量式所用
    //增量
    pid->increase =
        pid->kp * pid->dError   +
        pid->ki * pid->nowError +
        pid->kd * pid->d2Error;
    //更新误差
    pid->beforeError = pid->lastError;
    pid->lastError = pid->nowError;
    pid->out += (float)pid->increase;
    //限制幅度
    pid->out = func_limit(pid->out,pid->maxout);
    //输出
    return pid->out;
}
//舵机位置式控制 (PD)
float ServoPosition_PID(float *pid_params,ServoControlCamTypedef *pid,int16 _exval,int16 _nowval)
{
    //读取参数
    pid->kp1 = pid_params[SERVOCONTROL_Kp1];
    pid->kp2 = pid_params[SERVOCONTROL_Kp2];
    pid->ki = pid_params[SERVOCONTROL_Ki];
    pid->kd = pid_params[SERVOCONTROL_Kd];
    pid->maxout = pid_params[SERVOCONTROL_MaxO];
//    pid->minout = pid_params[SERVOCONTROL_MinO]; (后面的funclimit也控制了：有了maxout也就不需要minout了）
    pid->exval  = _exval;
    pid->nowval = _nowval;
    //当前误差
    pid->nowError =-(pid->exval - pid->nowval);
    //计算Kp
    // P（线性，非线性 kp2 先留着位，参数设 0 ）
    pid->Up = pid->kp1 * (float)pid->nowError;
   // pid->Up = (pid->kp1 * pid->nowError) + ((pid->kp2 * (ROW - 1 - Base.Topline) * pid->nowError) / 1000);
    //计算Ki
    pid->Ui = (pid->ki * (pid->nowError + pid->lastError + pid->beforeError));
    //计算Kd
    pid->Ud = (pid->kd * (pid->nowError - pid->lastError));
    //计算输出
    pid->out = (pid->Up + pid->Ui + pid->Ud );
    //更新误差
    pid->beforeError = pid->lastError;
    pid->lastError = pid->nowError;
    //限制幅度
    pid->out = func_limit(pid->out,pid->maxout);
    //输出
    return pid->out;
}


