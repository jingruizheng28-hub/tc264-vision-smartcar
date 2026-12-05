#include "zf_common_headfile.h"

#pragma section all "cpu1_dsram"

void core1_main(void)
{    
    disable_Watchdog();
    interrupt_global_enable(0);
     cpu_wait_event_ready();
    // CPU1 暂时不承担 LED 任务。
    // TODO 8: 参考逐飞空白工程，完成 CPU1 看门狗处理、全局中断设置和双核同步。
    
    while(TRUE)
    {
    }
}

#pragma section all restore
