#ifndef _IMAGE_USED_H_
#define _IMAGE_USED_H_
#include "zf_common_typedef.h"
#include "zf_device_mt9v03x.h"
#include"image.h"

#define CenterCol  (MT9V03X_W/2)


//全局变量
extern int RoadWide[IMAGE_VALID_H];
extern int everyroad[IMAGE_VALID_H];
extern bool CenterFlag[IMAGE_VALID_H];
extern volatile int center_error;
extern volatile bool Imgfinish_flag;
extern volatile int firstRUflag  ;
extern volatile int Circle_center_error;
extern volatile uint8 right_circle_finished_flag;
extern int long_flag;

void GetRoadWide(void);
void RoadDeal(void);
void CenterCal(void);
void Cross_Detect(void);
void Find_Up_Point(int start,int end);
void Find_Up_Point_Right(int start,int end);
int Find_Up_Point_Right_Circle(int start,int end);
void Find_Up_Point_Left(int start,int end);
int Find_Up_Point_Left_Circle(int start,int end);
void Find_Down_Point(int start,int end);
void AddingLeftBorderLine(int y1,int x1,int y2,int x2);
void AddingRightBorderLine(int y1,int x1,int y2,int x2);
void Lengthen_Right_Boundry(int start,int end);
void Lengthen_Left_Boundry(int start,int end);
void Find_Down_Point_Left(int start,int end);
int  Find_Down_Point_Left_Circle(int start,int end);
void Find_Down_Point_Right(int start,int end);
int Find_Down_Point_Right_Circle(int start,int end);
void ElementProcessing(void);
void Element_Init(void);
void  Small_Left_CircleJudge(void);
void  Small_Right_CircleJudge(void);
bool CircleCheckFound_R(void);
bool CircleCheckFound_L(void);
int Continuity_Change_Left(int start,int end);
void CircleAddingLine(void);
void Circle_Draw_Line(int startX, int startY, int endX, int endY);
void Centererror_Cal(void);
void Long_Judge(void);
void Long_Judge_ACC(void);
double three_point_angle(int x1,int y1,int x2,int y2,int x3,int y3);








typedef  struct
{

char  FindFlag;

}CrossTypedef;
 extern CrossTypedef Cross;

///////////////////////////////////环岛//////////////////////////////////////
typedef enum
{
    CircleFound = 0,
    CircleCenter,
    CircleInTurn,
    CircleInTurn2,
    CircleIn,
    CircleOutStraight,
    CircleOut,
} CircleStateEnum;//定义一个枚举体类型，定义枚举体变量后只能赋枚举体里面的值



typedef enum
{
    None = 0,
    SmallL = 10,
    SmallR = 20,
    
} CircleBaseEnum;//这个枚举体类型来判断左小环岛和右小环岛

typedef struct 
{
    
    char FindFlag;                 // 当前是否正在处理某个环岛
    char Inturn_flag;              // 是否正在执行入环补线/控制
    char Outturn_flag;             // 是否正在执行出环补线/控制
    char FindFlag_L;               // 左环岛是否已经识别
    char FindFlag_R;               // 右环岛是否已经识别
    char In_flag;
    CircleStateEnum state;         // 当前环岛状态

    float Distance;                // 进入某状态时记录的编码器路程
    float InDis_L1;                // 左小环岛接近阶段的距离参数
    float InDis_R1;                // 右小环岛接近阶段的距离参数
    float OutDis_L2;               // 左小环岛离开阶段的距离参数
    float OutDis_R2;               // 右小环岛离开阶段的距离参数
    float InturnDis_L;             // 左小环岛进入环岛阶段的距离参数
    float InturnDis_R;             // 右小环岛进入环岛阶段的距离参数



    char Dir;                      // 环岛方向：'L'或'R'
    float Speed;                   // 环岛目标速度，可暂时不用
    CircleBaseEnum Base;           // SmallL或SmallR


}CircleTypedef;//环岛状态位结构体

extern  CircleTypedef   Circle;






























#endif
