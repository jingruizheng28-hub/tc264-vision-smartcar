#include"zf_common_headfile.h"
#include"display.h"
#include "image.h"
#include "image_used.h"
#include "device.h"
#include "control.h"

static uint16 page_id;
static uint16 camera_id;
static uint16 center_error_label_id;
static uint16 target_speed_label_id;

// 每侧使用三条相邻线，将边界显示为 3 像素宽
#define BOUNDARY_LINE_WIDTH 3
#define BOUNDARY_LINE_CENTER (BOUNDARY_LINE_WIDTH / 2)

// 左右边界在图像组件中的坐标点
static ips200pro_image_line_uint8_struct left_boundary_line[BOUNDARY_LINE_WIDTH][IMAGE_VALID_H];
static ips200pro_image_line_uint8_struct right_boundary_line[BOUNDARY_LINE_WIDTH][IMAGE_VALID_H];

// 计算中线同样使用三条相邻线，显示为 3 像素宽
#define CALCULATED_CENTER_LINE_WIDTH 3
#define CALCULATED_CENTER_LINE_CENTER (CALCULATED_CENTER_LINE_WIDTH / 2) 
static ips200pro_image_line_uint8_struct calculated_center_line[CALCULATED_CENTER_LINE_WIDTH][IMAGE_VALID_H];

// 红色中心参考线从图像底部向上延伸 60 像素
#define CENTER_REFERENCE_LENGTH 60
static ips200pro_image_line_uint8_struct image_center_reference_line[CENTER_REFERENCE_LENGTH];

// 本帧需要显示的边界点数量
static uint16 boundary_line_length;
static uint16 calculated_center_line_length;

// 左边界使用紫色，右边界使用绿色
#define LEFT_BOUNDARY_COLOR  IPS200PRO_RGB888_TO_RGB565(255, 0, 255)
#define RIGHT_BOUNDARY_COLOR IPS200PRO_RGB888_TO_RGB565(0, 255, 0)
#define CENTER_REFERENCE_COLOR IPS200PRO_RGB888_TO_RGB565(255, 0, 0)
#define CALCULATED_CENTER_COLOR IPS200PRO_RGB888_TO_RGB565(0, 0, 139)

void display_init(void)
{     page_id=ips200pro_init(
        "camera",
        IPS200PRO_TITLE_BOTTOM,
        30

);
    ips200pro_set_default_font(FONT_SIZE_16);

    
    ips200pro_set_direction(IPS200PRO_PORTRAIT);

    
    ips200pro_set_format(IPS200PRO_FORMAT_GBK);

    
    ips200pro_set_backlight(255);

    ips200pro_page_switch(
        page_id,
        PAGE_ANIM_ON
    );
    camera_id=ips200pro_image_create(
        26,
        85,
        MT9V03X_W,
        IMAGE_VALID_H
    );

    // 在图像上方显示当前帧计算出的中线误差
    center_error_label_id = ips200pro_label_create(
        26,
        50,
        MT9V03X_W,
        24
    );

    // 在中线误差上方显示左右轮目标速度
    target_speed_label_id = ips200pro_label_create(
        26,
        20,
        MT9V03X_W,
        24
    );

}

static void display_update_boundary_lines(void)
{
    int i;
    int line_index;
    int left_x;
    int right_x;
    int center_x;
    int left_start_x;
    int right_start_x;
    int center_start_x;
    int point_x;
    int screen_y;
    int line_length = Search_Stop_Line;

    // 将边界长度限制在显示数组范围内
    if(line_length < 0)
    {
        line_length = 0;
    }
    else if(line_length > IMAGE_VALID_H)
    {
        line_length = IMAGE_VALID_H;
    }

    boundary_line_length = (uint16)line_length;
    calculated_center_line_length = 0;

    // 参考线从图像底部 y=99 向上生成，到 y=40 为止
    for(i = 0; i < CENTER_REFERENCE_LENGTH; i++)
    {
        image_center_reference_line[i].x = (uint8)(MT9V03X_W / 2);
        image_center_reference_line[i].y = (uint8)(IMAGE_VALID_H - 1 - i);
    }

    // 将寻线结果转换为 IPS200PRO 图像组件使用的坐标点
    for(i = 0; i < line_length; i++)
    {
        left_x = Img.LeftBorder[i];
        right_x = Img.RightBorder[i];

        // 限制左边界横坐标，防止越出图像
        if(left_x < 0)
        {
            left_x = 0;
        }
        else if(left_x >= MT9V03X_W)
        {
            left_x = MT9V03X_W - 1;
        }

        // 限制右边界横坐标，防止越出图像
        if(right_x < 0)
        {
            right_x = 0;
        }
        else if(right_x >= MT9V03X_W)
        {
            right_x = MT9V03X_W - 1;
        }

        // 边界数组第 0 行在图像底部，显示坐标第 0 行在顶部
        screen_y = IMAGE_VALID_H - 1 - i;

        // 确定三像素线的起始位置；靠近边缘时整体向图像内部移动
        left_start_x = left_x - BOUNDARY_LINE_CENTER;
        right_start_x = right_x - BOUNDARY_LINE_CENTER;

        if(left_start_x < 0)
        {
            left_start_x = 0;
        }
        else if(left_start_x > MT9V03X_W - BOUNDARY_LINE_WIDTH)
        {
            left_start_x = MT9V03X_W - BOUNDARY_LINE_WIDTH;
        }

        if(right_start_x < 0)
        {
            right_start_x = 0;
        }
        else if(right_start_x > MT9V03X_W - BOUNDARY_LINE_WIDTH)
        {
            right_start_x = MT9V03X_W - BOUNDARY_LINE_WIDTH;
        }

        // 生成三个互不重叠的横坐标，保证左右边界都显示为三像素宽
        for(line_index = 0; line_index < BOUNDARY_LINE_WIDTH; line_index++)
        {
            point_x = left_start_x + line_index;
            left_boundary_line[line_index][i].x = (uint8)point_x;
            left_boundary_line[line_index][i].y = (uint8)screen_y;

            point_x = right_start_x + line_index;
            right_boundary_line[line_index][i].x = (uint8)point_x;
            right_boundary_line[line_index][i].y = (uint8)screen_y;
        }

        // 只显示本行有效的计算中线，做法对应学长 ShowRepairLine 中的 Center 判断
        if(CenterFlag[i])
        {
            center_x = Img.Center[i];

            if(center_x < 0)
            {
                center_x = 0;
            }
            else if(center_x >= MT9V03X_W)
            {
                center_x = MT9V03X_W - 1;
            }

            center_start_x = center_x - CALCULATED_CENTER_LINE_CENTER;
            if(center_start_x < 0)
            {
                center_start_x = 0;
            }
            else if(center_start_x > MT9V03X_W - CALCULATED_CENTER_LINE_WIDTH)
            {
                center_start_x = MT9V03X_W - CALCULATED_CENTER_LINE_WIDTH;
            }

            for(line_index = 0; line_index < CALCULATED_CENTER_LINE_WIDTH; line_index++)
            {
                point_x = center_start_x + line_index;
                calculated_center_line[line_index][calculated_center_line_length].x = (uint8)point_x;
                calculated_center_line[line_index][calculated_center_line_length].y = (uint8)screen_y;
            }

            calculated_center_line_length++;
        }
    }
}

void display_show_camera(uint8 *image)
{
    uint8 line_index;

    // 先把寻线结果转换为屏幕图像坐标

    // 左边界使用线条 ID 1~3，右边界使用线条 ID 4~6
    display_update_boundary_lines();
    for(line_index = 0; line_index < BOUNDARY_LINE_WIDTH; line_index++)
    {
        ips200pro_image_draw_line(
            camera_id,
            line_index + 1,
            left_boundary_line[line_index],
            boundary_line_length,
            IMAGE_LINE_TYPE_UINT8,
            LEFT_BOUNDARY_COLOR
        );

        ips200pro_image_draw_line(
            camera_id,
            line_index + 1 + BOUNDARY_LINE_WIDTH,
            right_boundary_line[line_index],
            boundary_line_length,
            IMAGE_LINE_TYPE_UINT8,
            RIGHT_BOUNDARY_COLOR
        );
    }

    // 线条 ID 7：固定显示图像中心 x=94，方便调整摄像头朝向
    ips200pro_image_draw_line(
        camera_id,
        7,
        image_center_reference_line,
        CENTER_REFERENCE_LENGTH,
        IMAGE_LINE_TYPE_UINT8,
        CENTER_REFERENCE_COLOR
    );

    // 线条 ID 8~10：当前图像算法计算出的有效中线，深蓝色、3 像素宽
    for(line_index = 0; line_index < CALCULATED_CENTER_LINE_WIDTH; line_index++)
    {
        ips200pro_image_draw_line(
            camera_id,
            line_index + 8,
            calculated_center_line[line_index],
            calculated_center_line_length,
            IMAGE_LINE_TYPE_UINT8,
            CALCULATED_CENTER_COLOR
        );
    }

    if(0 != center_error_label_id)
    {
        ips200pro_label_printf(center_error_label_id, "Center error: %d", center_error);
    }

    if(0 != target_speed_label_id)
    {
        ips200pro_label_printf(
            target_speed_label_id,
            "Normal speed:%d",
            (int)normal_speed
        );
    }

    // 必须最后更新图像，屏幕才会同时显示本帧边界
    ips200pro_image_display(
        camera_id,
        image,
        MT9V03X_W,
        IMAGE_VALID_H,
        IMAGE_GRAYSCALE,
        0
    );
}
