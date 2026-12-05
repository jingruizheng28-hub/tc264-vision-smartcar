#ifndef _IMAGE_H_
#define _IMAGE_H_
#include "zf_common_typedef.h"
#include "zf_device_mt9v03x.h"

#define IMG_BLACK   0x00
#define IMG_WHITE   0xff
#define IMAGE_START_ROW 20
#define IMAGE_VALID_H   (MT9V03X_H-IMAGE_START_ROW)  //有效图像高度
#define Search_Start_Cloumn 20
#define Search_End_Cloumn   (MT9V03X_W-20)
#define Search_Start_Cloumn_Circle 75
#define Search_End_Cloumn_Circle  120
#define NoneSlope  100.0f//计算斜率不存在

extern uint8 SimBinImage[IMAGE_VALID_H][MT9V03X_W]; //全局变量，其他文件只要包含.h就可以用这个数组
extern uint8 current_threshold; //全局变量，其他文件只要包含.h就可以用这个数组
extern int Search_Stop_Line;
extern int Camera_Protect_Flag;

typedef struct
{
   int LeftBorder[IMAGE_VALID_H];  //左边界数组
   int RightBorder[IMAGE_VALID_H]; //右边界数组
   char LeftBorderFindFlag[IMAGE_VALID_H]; //左边线标志位
   char RightBorderFindFlag[IMAGE_VALID_H]; //右边线标志位
   float LeftSlope[IMAGE_VALID_H];//左边线斜率
   float RightSlope[IMAGE_VALID_H];//右边线斜率
   int Center[IMAGE_VALID_H];//计算中线
} ImageDealType;
extern ImageDealType   Img;

typedef struct 
{   int firstleftlose;    bool firstleftloseflag;
    int firstrightlose;   bool firstrightloseflag; //记录第一次左右丢线位置
    
    int firstleftnormol;   bool firstleftnormolflag;
    int firstrightnormol;  bool firstrightnormolflag; //记录第一次左右有效线的位置
    int firstroadnormal;   bool firstroadnormalflag;
    int firstroaderror;    bool firstroaderrorflag;
     int    LeftLoseCnt;
     int    RightLoseCnt;
     int    BothLoseCnt;  //记录左右丢线数

   
}  BaseTypedef;
extern    BaseTypedef Base;


uint8 Threshold_otsu(void);
void GetSimBinImage(void);
void camera_image_process(void);
void Longest_White_Column(void);
void ImageFlag_Init(void);
void GetBorder(void);
void Camera_Protect(void);

#endif
