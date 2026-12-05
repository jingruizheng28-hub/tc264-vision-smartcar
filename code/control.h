#ifndef _CONTROL_H_
#define _CONTROL_H_

#include "zf_common_headfile.h"

/* CPU0上的10ms周期控制任务，当前默认不产生任何执行器输出。 */
#define CONTROL_PIT_CHANNEL       (CCU61_CH1)
#define CONTROL_INTERVAL_MS       (10U)
#define CONTROL_PIT_CHANNEL2       (CCU61_CH0)  
#define CONTROL_INTERVAL_MS2      (10U)



void control_init(void);
void control_periodic_task(void);
void control_periodic_task2(void);
void speed_decide(void);
void DirectionControl(void);
void SpeedControl(void);
void DiffSpeedControl_Motor(void);
extern float normal_speed;//全局变量方便屏幕显示
#endif
