#include "all_init.h"
#include "zf_common_headfile.h"
#include "display.h"
#include "Device.h"
#include "image_used.h"

void all_init(void)
{
    clock_init();
    debug_init();

    device_init();
     Imu_Init();
    Element_Init();


    display_init();
    mt9v03x_init();
}

      



