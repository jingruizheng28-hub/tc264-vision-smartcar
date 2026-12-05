#include "zf_common_headfile.h"
#include "display.h"
#include "image.h"
#include"vofa.h"

#pragma section all "cpu0_dsram"

int core0_main(void)
{      all_init(); //PIT定时中断前完成全部初始化
     
    interrupt_global_enable(0);
    wireless_uart_init();//无线串口初始化
    control_init();

    cpu_wait_event_ready();
    
    
    

    while(TRUE)
    {     if (mt9v03x_finish_flag )
        {
            mt9v03x_finish_flag = 0;
            camera_image_process();
          
            
               if(Start_Flag==0)
               { 
                 display_show_camera(SimBinImage[0]);
                 }
            
            
             
        }

         VOFA_Send_Task();

    }

}

#pragma section all restore
