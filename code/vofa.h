#ifndef _VOFA_H_
#define _VOFA_H_

#include"zf_common_headfile.h"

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
);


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
);

void VOFA_Send_Task(void);






#endif
