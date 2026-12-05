#include "isr_config.h"
#include "isr.h"
#include "control.h"

/*
 * CPU0：CCU6_1通道1，10 ms周期控制中断。
 * 中断源所属CPU、通道和优先级必须与 control.h、isr_config.h 保持一致。
 */
IFX_INTERRUPT(cc61_pit_ch1_isr, 0, CCU6_1_CH1_ISR_PRIORITY)
{
    interrupt_global_enable(0);
    pit_clear_flag(CONTROL_PIT_CHANNEL);
    control_periodic_task();
}
//整车PID控制中断


IFX_INTERRUPT(cc61_pit_ch0_isr, 0, CCU6_1_CH0_ISR_PRIORITY)
{
    interrupt_global_enable(0);
    pit_clear_flag(CONTROL_PIT_CHANNEL2);
    control_periodic_task2();
}
//按键调参中断




IFX_INTERRUPT(exti_ch3_ch7_isr, 0, EXTI_CH3_CH7_INT_PRIO)
{
    interrupt_global_enable(0);

    if(exti_flag_get(MT9V03X_VSYNC_PIN))
    {
        exti_flag_clear(MT9V03X_VSYNC_PIN);

        // 通知摄像头驱动新的一帧开始了
        camera_vsync_handler();
    }
}
//VSYNC中断，通知dma开始采集新的一帧图像,让dma打开

IFX_INTERRUPT(dma_ch5_isr,0, DMA_INT_PRIO)
{
     interrupt_global_enable(0); //开启中断嵌套，允许更高优先级的中断响应，然后再回来这个中断
      camera_dma_handler();  //摄像头一帧图像DMA完成搬运

}
//dma中断，搬运摄像头数据

// UART2接收中断：读取收到的数据放入无线串口接收缓冲区，自动波特率握手，更新无线串口初始化状态
IFX_INTERRUPT(uart2_rx_isr, 0, UART2_RX_INT_PRIO)
{
    interrupt_global_enable(0);
    wireless_module_uart_handler();
}