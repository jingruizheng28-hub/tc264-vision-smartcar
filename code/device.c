#include "device.h"
#include "zf_common_headfile.h"

void device_init(void)
{
    /*
     * 空工程默认不初始化任何执行器，烧录后不会主动输出电机PWM。
     *
     * TODO:
     * 1. 核对主板原理图和逐飞驱动头文件中的引脚。
     * 2. 添加电机PWM、方向GPIO、编码器和舵机初始化。
     * 3. 首次测试时保持车轮离地，并将占空比限制在较小范围。
     */
     
     Motor_Init();
     Encoder_Init();
     Steering_Gear_Init();
}



/*==================== 电机变量 ====================*/
 volatile  int pwm_r  = 0;
 volatile  int pwm_l  = 0;
 volatile  int PWM_R  = 0;
 volatile  int PWM_L  = 0;

 /*==================== 编码器变量 ====================*/
 
 EncoderTypedef Encoder, Encoder_L, Encoder_R,Wheel;

/*==================== 陀螺仪变量 ====================*/
    IMUtypedef IMU;
    volatile float imu_gyro_z     = 0.0f;
    static  float imu_gyro_zero_z = 0.0f;    /* 上电标定的 Z 轴角速度静态零偏 (deg/s) */


 /*==================== 目标速度 ====================*/
 volatile float target_speed_L=0;   // 左轮 KEY_1/KEY_2 调整
 volatile float target_speed_R=0;   // 右轮 KEY_3/KEY_4 调整


 /*==================== 舵机 ====================*/
 volatile float Servo_Out = 0;
 volatile int   Servo_pwm = 0;

 /*==================== 启动标志 ====================*/
 volatile int   Start_Flag = 0;

 

 /*==================== 电机初始化 ====================*/
 void Motor_Init(void)
 {
     pwm_init(RIGHT_PWM, PWM_FREQ, 0);
     gpio_init(RIGHT_IO, GPO, GPIO_HIGH, GPO_PUSH_PULL);
     pwm_init(LEFT_PWM, PWM_FREQ, 0);
     gpio_init(LEFT_IO, GPO, GPIO_HIGH, GPO_PUSH_PULL);
 }

 /*==================== 电机输出 ====================*/
 void Motor_Write(void)
 {
     //做一个限幅保护 先限制速度小一点
     PWM_R = func_limit(pwm_r, 5000);
     PWM_L = func_limit(pwm_l, 5000);

     if (PWM_R >= 0)  gpio_set_level(RIGHT_IO, 1);
     else            gpio_set_level(RIGHT_IO, 0);

     if (PWM_L >= 0)  gpio_set_level(LEFT_IO, 1);
     else            gpio_set_level(LEFT_IO, 0);

     pwm_set_duty(RIGHT_PWM, func_abs(PWM_R));
     pwm_set_duty(LEFT_PWM,  func_abs(PWM_L));
 }


/*==================== 编码器滤波 ====================*/
#define FI  242   /* 滤波系数 (0~255)：新采样值在滤波结果中的权重，越小越平滑 */

static float enc_flt_last_l = 0.0f;   /* 左轮一阶低通滤波记忆 */
static float enc_flt_last_r = 0.0f;   /* 右轮一阶低通滤波记忆 */

/* 一阶低通：last = last + (now-last)*FI/256；
   记忆"滤波后的值"（而非原始采样）以获得更平滑的输出 */
static float fast_filter(float now, float *last)
{
	float fil;

	if (now < (*last))
	{
		fil = ((*last) - now) * FI ;  
		fil = fil / 256;
		fil = (*last) - fil;
	}
	else if (now > (*last))
	{
		fil = (now - (*last)) * FI ;   
		fil = fil / 256;
		fil = (*last) + fil;
	}
	else
	{
		fil = (*last);
	}

	*last = fil;
	return fil;
}

 /*==================== 编码器初始化 ====================*/
 void Encoder_Init(void)
 {
     encoder_dir_init(Encoder_Left_Tim,
                     Encoder_Left_Count,
                     Encoder_Left_Dir);

    encoder_dir_init(Encoder_Right_Tim,
                     Encoder_Right_Count,
                     Encoder_Right_Dir);
 }

 

 /*==================== 编码器读取 ====================*/
 void Encoder_Read(void)
 {
     float left_cnt  = -(float)encoder_get_count(Encoder_Left_Tim);
     float right_cnt = (float)encoder_get_count(Encoder_Right_Tim);

     encoder_clear_count(Encoder_Left_Tim);
     encoder_clear_count(Encoder_Right_Tim);

     /* 左右轮各自独立做一阶低通滤波 */
	left_cnt  = fast_filter(left_cnt,  &enc_flt_last_l);
	right_cnt = fast_filter(right_cnt, &enc_flt_last_r);

	/* 左右轮各自转速 */
	Encoder_L.SpeedNow = left_cnt ;
	Encoder_R.SpeedNow = right_cnt;

	/* 合成速度（左右平均值，也乘系数） */
	Encoder.SpeedNow = (left_cnt + right_cnt) * 0.5f;

	/* 编码器距离累计 */
	Wheel.Distance += Encoder.SpeedNow / DistanceK ;//这个转换系数需要实测
	Wheel.SpeedNow  = Encoder.SpeedNow;
 }


/*==================== 编码器清零 ====================*/
void Encoder_Clear(void)
{
    encoder_clear_count(Encoder_Left_Tim);
    encoder_clear_count(Encoder_Right_Tim);

    Encoder_L.SpeedNow = 0.0f;
    Encoder_R.SpeedNow = 0.0f;
    Encoder.SpeedNow   = 0.0f;
    
	/* 清零滤波记忆 */
	enc_flt_last_l = 0.0f;
	enc_flt_last_r = 0.0f;

	Encoder_L.SpeedNow = 0.0f;
	Encoder_R.SpeedNow = 0.0f;
	Encoder.SpeedNow   = 0.0f;
	Wheel.SpeedNow     = 0.0f;   /* 同步清零，避免残值 */
    Wheel.Distance=0.0f;
}




 /*==================== 舵机初始化 ====================*/
 void Steering_Gear_Init(void)
 {
     pwm_init(SERVO, SERVO_FREQ, SERVO_CENTER_MID);
 }

 /*==================== 舵机输出 ====================*/
 void Servo_Ctrl(void)
 {
     Servo_pwm = SERVO_CENTER_MID + (int)Servo_Out;

     // 根据实车标定结果再做一次绝对 PWM 安全限幅
     if (Servo_pwm > SERVO_LEFT_MAX)
     {
         Servo_pwm = SERVO_LEFT_MAX;
     }
     else if (Servo_pwm < SERVO_RIGHT_MIN)
     {
         Servo_pwm = SERVO_RIGHT_MIN;
     }

     pwm_set_duty(SERVO, Servo_pwm);
 }



/*==================== IMU 初始化 ====================*/
void Imu_Init(void)
{
	int   i;
	float sum = 0.0f;
	int   try_cnt = 0;
    
	/* 失败则有限重试，避免卡死 */
	while (imu660ra_init() != 0)
	{
		try_cnt++;
		if (try_cnt > 15)
		{
			/* 多次失败：点亮 LED2 上报后跳过阻塞 */
			gpio_init(LED2, GPO, GPIO_LOW, GPO_PUSH_PULL);
			gpio_set_level(LED2, 0);
			break;
		}
		system_delay_ms(2);
	}

	/* 延时等待 IMU 上电内部校准/温漂初步稳定后再采零偏 */
	system_delay_ms(IMU_CAL_STABLE_DELAY_MS);

	sum = 0.0f;
	for (i = 0; i < IMU_CAL_SAMPLE_NUM; i++)
	{
		imu660ra_get_gyro();
		sum += imu660ra_gyro_transition(imu660ra_gyro_z);
		system_delay_ms(2);
	}
	imu_gyro_zero_z = sum / (float)IMU_CAL_SAMPLE_NUM;

	imu_gyro_z       = 0.0f;
	IMU.TurnLeft_I   = 0.0f;
	IMU.TurnRight_I  = 0.0f;
	IMU.Yaw_I_Enable = 'F';
}

/*==================== IMU 更新 ====================*/
void Imu_Update(void)
{
	float gyro;
	float abs_gyro;

	imu660ra_get_gyro();

	/* 原始角速度并扣除静态零偏 */
	gyro = imu660ra_gyro_transition(imu660ra_gyro_z) - imu_gyro_zero_z;
	imu_gyro_z = gyro;

	/* 死区：取角速度绝对值，静止/微小噪声不参与积分 */
	if (imu_gyro_z > 0.0f)
	{
		abs_gyro = imu_gyro_z;
	}
	else
	{
		abs_gyro = -imu_gyro_z;
	}

	if (abs_gyro < IMU_DEADBAND)
	{
		imu_gyro_z = 0.0f;
		return;
	}

	/* 当 Yaw_I_Enable='T' 时按正负累计到左右积分 */
	if (IMU.Yaw_I_Enable == 'T')
	{
		if (imu_gyro_z > 0.0f)
		{
			IMU.TurnRight_I += imu_gyro_z * IMU_DT;
		}
		else
		{
			IMU.TurnLeft_I += -imu_gyro_z * IMU_DT;
		}
	}
}

void Protect(void)
{

 if(Camera_Protect_Flag)
 {
    Start_Flag=0;

 }
 

}