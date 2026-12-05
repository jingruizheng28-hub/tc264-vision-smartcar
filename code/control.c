#include "control.h"
#include "image.h"
#include"image_used.h"
#include"device.h"
#include"vofa.h"



  /*==================== PID 实例（左右各一套）====================*/
  static PID                    speed_pid_L;   // 左轮增量式PID
  static PID                    speed_pid_R;   // 右轮增量式PID
  static ServoControlCamTypedef steer_pid;     // 方向环位置式 PD

  /*==================== 速度环参数表（增量式）====================*/
  extern float speed_params[5];   // 定义在 My_Pid.c

  /*==================== 方向环参数表（位置式 PD，Ki=0）====================*/
  extern float steer_params[5];   // 定义在 My_Pid.c

/*==================== PID累积停车后清零====================*/

static void Speed_PID_Reset(void)
{
    speed_pid_L = (PID){0};
    speed_pid_R = (PID){0};
}

/* 保存最近一帧图像PD输出，不包含陀螺仪补偿。 */
static float image_steer_out = 0.0f;

/* 陀螺仪阻尼系数 */
float steer_gyro_k = 0.10f;

static void Steer_PID_Reset(void)
{
    steer_pid = (ServoControlCamTypedef){0};
    image_steer_out = 0.0f;
}

///////////////////////////////////////////////////////////////
void control_init(void)
{
    key_init(10);   // 按键扫描周期 10ms
    pit_ms_init(CONTROL_PIT_CHANNEL, CONTROL_INTERVAL_MS);
    pit_ms_init(CONTROL_PIT_CHANNEL2, CONTROL_INTERVAL_MS2);
}

 float actual_speed_L=0;
 float actual_speed_R=0;
 float ExSpeed_L=0;
 float ExSpeed_R=0;
 float long_speed=270;
float normal_speed=0;
float ExSpeed=0;
static uint8_t cnt=0;
void control_periodic_task(void)//10ms速度环
{
    /*
     * 10ms固定周期控制入口。
     *
     * 建议顺序：
     * 1. 读取编码器；
     * 2. 计算速度反馈；
     * 3. 执行速度闭环/方向控制；
     * 4. 限幅后更新PWM。
     *
     * 不要在这里进行图像处理、刷屏、长延时或阻塞串口发送。
     */
   

    
    if(Start_Flag==0)
    {     pwm_l=0;
          pwm_r=0;
          Servo_Out=0;
          Speed_PID_Reset();
          Steer_PID_Reset();
          Encoder_Clear();
          cnt=0;
          Motor_Write();
          Servo_Ctrl();

    }
    else{
          Protect();
          cnt++;
         
         Imu_Update();    /* read gyro + turn integration (every 10ms) */
 //////////////////////////////////////////////////////////////方向环----位置式PID////////////////////////////////////////////

         DirectionControl();


////////////////////////////////////////////////////////////////////速度环-----增量式PID/////////////////////////////////////////

          speed_decide();
          DiffSpeedControl_Motor();
          SpeedControl();


/////////////////////////////////////////////////// 统一输出，已加限幅////////////////////////////////////////////////
         
                     Servo_Ctrl();
                     Motor_Write();
         
        
        }
             
         
    
        
        
         VOFA_Update_Data(
        (float)center_error,
        (float)(Servo_pwm - SERVO_CENTER_MID),
        ExSpeed_L,
        actual_speed_L,
        ExSpeed_R,
        actual_speed_R,
        Wheel.Distance,
        IMU.TurnLeft_I,
        IMU.TurnRight_I
           );//VOFA传数据
 }


//按键控制期望值
void control_periodic_task2(void)
{
    key_scanner();
    // 左轮目标值控制：KEY_1(+), KEY_2(-)
    if (key_get_state(KEY_1) == KEY_SHORT_PRESS)
    {
        normal_speed +=10.0f;
         
        key_clear_state(KEY_1);
    }
    if (key_get_state(KEY_2) == KEY_SHORT_PRESS)
    {
        normal_speed -= 10.0f;
        
        if (normal_speed< 0.0f) normal_speed = 0.0f;
        
        key_clear_state(KEY_2);
    }
    // 右轮目标值控制：KEY_3(+), KEY_4(-)
    if (key_get_state(KEY_3) == KEY_SHORT_PRESS)
    {
        Start_Flag = 1;
        key_clear_state(KEY_3);
    }
    if (key_get_state(KEY_4) == KEY_SHORT_PRESS)
    {
          Start_Flag = 0;

           // 停止后清除目标速度，防止再次启动时突然加速
         ExSpeed_L= 0.0f;
         ExSpeed_R = 0.0f;
        key_clear_state(KEY_4);
    }
   

}



void speed_decide(void)
{
  if(Circle.FindFlag_L=='T'||Circle.FindFlag_R=='T')
 {
       ExSpeed=Circle.Speed;

 }
 //else if(long_flag)//发车点在直道不要立刻加速，后续可以调，这个距离要实测
 // {ExSpeed=long_speed;
   
 //}

 else{
       if(right_circle_finished_flag==0)
  { ExSpeed=normal_speed;
  }
  
  else if(right_circle_finished_flag==1)
  { 
    if(long_flag)//发车点在直道不要立刻加速，后续可以调，这个距离要实测
  {ExSpeed=long_speed;
   
    }
   else{ ExSpeed=normal_speed+20.0f;}
  }

    
 }

}

void SpeedControl(void)
{


          Encoder_Read();
          actual_speed_L = Encoder_L.SpeedNow;
          actual_speed_R = Encoder_R.SpeedNow;
        //速度环---左右轮增量式PID（各自独立控速）
         float out_L = Incremental_PID(speed_params, &speed_pid_L,
                                        ExSpeed_L, actual_speed_L);
         float out_R = Incremental_PID(speed_params, &speed_pid_R,
                                        ExSpeed_R, actual_speed_R);

         

         pwm_l = (int)out_L;
         pwm_r = (int)out_R;

}

void DirectionControl(void)
{
    if (cnt >= 1)
    {
        cnt = 0;

        /* 图像PD仅在新图像到来时更新，原D项和参数不变。 */
        if (Imgfinish_flag == 1)
        {
            int16 turn_error = (int16)center_error;
            if (Circle.In_flag == 'T')
            {
                turn_error = (int16)Circle_center_error;
            }

            Imgfinish_flag = 0;
            image_steer_out = ServoPosition_PID(
                steer_params, &steer_pid, 0, turn_error);
        }

        /* 每10ms用最新角速度重新合成，不等待新图像、不累加旧输出。 */
        /* 保留原约定：舵机正值为左转，角速度正值为右转。 */
        Servo_Out = image_steer_out + steer_gyro_k * imu_gyro_z;
        if (Servo_Out >  (float)SERVO_OUT_MAX) Servo_Out =  (float)SERVO_OUT_MAX;
        if (Servo_Out < -(float)SERVO_OUT_MAX) Servo_Out = -(float)SERVO_OUT_MAX;
    }
}

int   Speed_K    = 490;     //Servo_Out满偏 * 180 / 满偏前轮转角(度)，算出这个系数
int   Speed_Dead = 20;       //差速死区，|Servo_Out| 小于该值时不差速 
float Out_ratio  = 0.15f;   //外轮加速阻尼,外轮加速少一点
float AckK       = 0.375f;   //几何系数 = 轮距/(2*轴距) = B/(2L),数据要实测

void DiffSpeedControl_Motor(void)//阿克曼差速
{
    float ang = Servo_Out * 3.14159f / Speed_K;   /* 前轮转角(弧度) */
    float t   = (float)tan(ang) * AckK;
    //左转
    if (Servo_Out > Speed_Dead) 
    {                
        ExSpeed_L = ExSpeed * (1.0f - t);   
        ExSpeed_R = ExSpeed * (1.0f + t* Out_ratio);               
    }
    //右转(此时t为负数)
    else if (Servo_Out < -Speed_Dead) 
    {           
         ExSpeed_L = ExSpeed * (1.0f - t* Out_ratio);
         ExSpeed_R= ExSpeed* (1.0f + t );
    }
    //直行，不差速
    else 
    {                                        
        ExSpeed_L = ExSpeed;
        ExSpeed_R = ExSpeed;
    }
}