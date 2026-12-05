#include "zf_common_headfile.h"
#include "image_used.h"
#include"image.h"
#include"zf_common_function.h"


bool CenterFlag[IMAGE_VALID_H]={1};



int everyroad[IMAGE_VALID_H]={
        /*    00 - 09     */        146,144,144,143,142,141,140,139,137,137,
        /*    10 - 19     */        135,135,133,132,131,130,129,128,126,126,
        /*    20 - 29     */        124,124,122,121,120,119,118,117,116,115,
        /*    30 - 39     */        113,113,111,111,109,108,107,106,105,104,
        /*    40 - 49     */        102,102,100,99,98,96,96,94,94,92,
        /*    50 - 59     */        92,90,89,88,87,85,83,82,81,81,
        /*    60 - 69     */        80,80,79,78,77,76,74,74,72,72,
        /*    70 - 79     */        70,69,68,67,66,65,63,62,61,60,
        /*    80 - 89     */        59,57,57,55,55,53,52,51,50,49,
        /*    90 - 99     */        48,46,46,44,43,42,40,39,39,37
};

int RoadWide[IMAGE_VALID_H]={0};
void GetRoadWide(void)//获取路宽
{   
     for( int i=0;i<IMAGE_VALID_H;i++){
      if(Img.LeftBorderFindFlag[i]=='T'&&Img.RightBorderFindFlag[i]=='T')
        RoadWide[i]=Img.RightBorder[i]-Img.LeftBorder[i];
      else
         RoadWide[i]=0;
     }
}

int turn_add=0;
  static int SelectTurnAdd(void)
 {

     int add=0;
      if(right_circle_finished_flag==0)//出环前
    {
        add=2;
    }
    else if(right_circle_finished_flag==1)//出环后
    {
        if(Cross.FindFlag==1)//十字元素检测到
        {
            add=2;
        }
        else if(Cross.FindFlag==0)//十字元素未检测到,普通急弯
        {
            add=-9;
        }

    }
      return add;
  }


void RoadDeal (void)//计算中线
{    int num=5;
     
     turn_add=SelectTurnAdd();


     for(int i=0;i<IMAGE_VALID_H;i++)
    {   CenterFlag[i]=1;//一开始全置1，有效
        if(i<num||i>IMAGE_VALID_H-1-num)//太过下或太过上
        {
              if(Img.LeftBorderFindFlag[i]=='T'&&Img.RightBorderFindFlag[i]=='T')
                  Img.Center[i]=(Img.LeftBorder[i]+Img.RightBorder[i])/2;
              else CenterFlag[i]=0;//0代表无效
        }
        else{   //左边无丢线，右边丢线
               if(Img.LeftBorderFindFlag[i]=='T'&&Img.LeftBorderFindFlag[i-num]=='T'
              &&Img.LeftBorderFindFlag[i+num]=='T'&&Img.RightBorderFindFlag[i]=='F')
              {
                  Img.Center[i]=Img.LeftBorder[i]+everyroad[i]/2-turn_add;
                  Img.Center[i]=func_limit_ab(Img.Center[i],0,MT9V03X_W-1);
              }
               //左边丢线，右边无丢线
        else  if(Img.RightBorderFindFlag[i]=='T'&&Img.RightBorderFindFlag[i-num]=='T'
              &&Img.RightBorderFindFlag[i+num]=='T'&&Img.LeftBorderFindFlag[i]=='F')
              {
                  Img.Center[i]=Img.RightBorder[i]-everyroad[i]/2+turn_add;
                  Img.Center[i]=func_limit_ab(Img.Center[i],0,MT9V03X_W-1);
              }
              //左右同时无丢线
        else  if(Img.LeftBorderFindFlag[i]=='T'&&Img.RightBorderFindFlag[i]=='T')
                {
                  Img.Center[i]=(Img.LeftBorder[i]+Img.RightBorder[i])/2;

                }
           //左右同时丢线
          else 
          {
                  CenterFlag[i]=0;

          }

        }
    }
}

int weight[IMAGE_VALID_H]={
        /*     1 - 10     */        0,0,0,0,0,0,0,0,0,0,
        /*    11 - 20     */        0,0,0,0,0,1,1,1,1,1,
        /*    21 - 30     */        1,1,1,1,1,1,1,1,1,1,
        /*    31 - 40     */        5,5,5,5,5,5,5,5,5,5,
        /*    41 - 50     */        5,5,5,5,5,5,5,5,5,5,
        /*    51 - 60     */        10,10,10,10,10,10,10,10,10,10,
        /*    61 - 70     */        10,10,10,10,10,10,10,10,10,10,
        /*    71 - 80     */        10,10,10,10,10,10,10,10,10,10,
        /*    81 - 90     */        6,6,6,6,6,6,6,6,6,6,
        /*    91 - 100    */        3,3,3,3,3,3,3,3,3,3,
};//正常权重误差，环岛，十字和直道使用

int curve_weight[IMAGE_VALID_H]={
 
        /*     1 - 10     */        0,0,0,0,0,0,0,0,0,0,
        /*    11 - 20     */        0,0,0,0,0,1,1,1,1,1,
        /*    21 - 30     */        1,1,1,1,1,1,1,1,1,1,
        /*    31 - 40     */        5,5,5,5,5,5,5,5,5,5,
        /*    41 - 50     */        5,5,5,5,5,5,5,5,5,5,
        /*    51 - 60     */        7,7,7,7,7,7,7,7,7,7,
        /*    61 - 70     */        10,10,10,10,10,10,10,10,10,10,
        /*    71 - 80     */        10,10,10,10,10,10,10,10,10,10,
        /*    81 - 90     */        9,9,9,9,9,9,9,9,9,9,
        /*    91 - 100    */        3,3,3,3,3,3,3,3,3,3,


};//曲率权重误差，弯道时提高远端权重


//volatile关键字--是表示编译器要实时读取内存值，知道这是一个随时可能变化的量，一般是主循环和PIT中断共有的变量
volatile bool Imgfinish_flag = 0;//误差计算完毕，全局变量，传给控制
volatile int center_error=0;//误差，全局变量，传给控制
static int last_center_error=0;
volatile int Circle_center_error=0;
float TurnLeft_cen=0;
float TurnRight_cen=0;//左右环岛固定误差转弯的时候加减偏差


static int get_dynamic_weight(int row);

void CenterCal(void)//加权计算中线偏差
{   float sumcenter=0;

    int sumweight=0;
    
   for(int i=0;i<IMAGE_VALID_H;i++)
{   if(CenterFlag[i])
    {    
      
        int row_weight = get_dynamic_weight(i);
        sumcenter += (CenterCol - Img.Center[i]) * row_weight;
        sumweight += row_weight;
         
    }
}

if(sumweight)
{
  center_error=(int)(2.0*sumcenter/sumweight);//将加权像素误差放大两倍
  last_center_error=center_error;//不断记录上次误差以便在环岛中间的时候固定误差转
  Imgfinish_flag=1;
}

}

static int16 avg_control_center(uint8 start, uint8 end)
{
    
    uint16 sum = 0;
    uint8 cnt = 0;
    uint8 t=0;
    
    if(start>end)
    {  t=start;
       start=end;
       end=t;
    }//防止大小弄反
   
    if(start<=5){
        start=5;
    }
    if(end>=IMAGE_VALID_H-1-5){
        end=IMAGE_VALID_H-1-5;
    }
  //太过上或太过下不计算

    for( int i= start; i <= end; i++)
    {
        if (CenterFlag[i])
      {
          sum += Img.Center[i];
          cnt++;
      }
    
    }

    if(cnt < 4)
    {
        return -1;
    }

    return (int16)(sum / cnt);
}

static uint8 map_curve_level_to_blend(uint16 level){


if (level <= 30){
    return 0;
}

if (level >= 60) 
{
    return 100;
}


return (level - 30) * 100 / (60 - 30);

}



//计算曲率，看远近误差的差值，为后续动态误差权重提供判断条件
uint16 vision_curve_level = 0;
uint8 vision_weight_blend = 0;
static void update_vision_weight_blend(void)
{
    static float vision_curve_filter = 0.0f;// 视觉曲率滤波

    int16 far_mid;
    int16 mid_mid;
    int16 near_mid;
    //近中远的平均中线
    int16 e_far;
    int16 e_mid;
    int16 e_near;
    //近中远的误差
    int16 bend;//远处误差减近处误差
    uint16 raw_level;//计算曲率等级

    if(Circle.state != CircleOut|| Cross.FindFlag!=0)
    {
        vision_curve_filter = 0.0f;
        vision_curve_level = 0;
        vision_weight_blend = 0;
        return;
    }
   
    far_mid = avg_control_center(80, 90);
    mid_mid = avg_control_center(50, 60);
    near_mid = avg_control_center(30, 40);

    if (far_mid < 0 || mid_mid < 0 || near_mid < 0)
   {
    vision_curve_filter = 0.0f;
    vision_curve_level = 0;
    vision_weight_blend = 0;
    return;
   }//远中近只要有一段大量丢线就退出


    e_far  = CenterCol - far_mid;
    e_mid  = CenterCol - mid_mid;
    e_near = CenterCol - near_mid;
    bend = e_far - e_near;

   raw_level = abs(e_mid) + abs(bend);

    vision_curve_filter = vision_curve_filter * 0.75f + (float)raw_level * 0.25f;
    vision_curve_level = (uint16)vision_curve_filter;
    vision_weight_blend = map_curve_level_to_blend(vision_curve_level);

}


static int get_dynamic_weight(int row)
{
    int blend = vision_weight_blend;

    return weight[row] * (100 - blend)
         + curve_weight[row] * blend;
}


void Centererror_Cal(void)
{
      if(Circle.In_flag=='T')
      {     if(Circle.Base==SmallL)
            {
                Circle_center_error=last_center_error+TurnLeft_cen;
            }
            else if(Circle.Base==SmallR)
            {
                Circle_center_error=last_center_error-TurnRight_cen;
            }
            
            Imgfinish_flag=1;
      }//此时处于环岛中间把误差固定下来直到转到出环视角是直的再次发现右上角点
   else
   {
       RoadDeal();//补线后重新计算中线
       update_vision_weight_blend();//计算曲率等级和权重混合系数
       CenterCal();//计算中线误差

   }


}






//从图像上方上到下，分别是 A  B  C 点，返回中间 角B 的角度
double three_point_angle(int x1,int y1,int x2,int y2,int x3,int y3)
{
    int a2,b2,c2;
    a2 = (x2 - x3) * (x2 - x3) + (y2 - y3) * (y2 - y3);
    b2 = (x1 - x3) * (x1 - x3) + (y1 - y3) * (y1 - y3);
    c2 = (x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2);

    double a = sqrt((double)a2);
//    double b = sqrt(b2);
    double c = sqrt((double)c2);

    double cosB = (a2 + c2 - b2) / (2 * a * c);
    double angleB = acos(cosB) *180 / PI;
    return angleB;
}

////////////////////////////////十字/////////////////

CrossTypedef Cross;
int Left_Up_Find;//左上角点发现标志位
int Right_Up_Find;//右上角点发现标志位
int Right_Down_Find;//右下角点发现标志位
int Left_Down_Find;//左下角点发现标志位
void Cross_Detect(void)//十字路口检测
{      int down_search_start=0;//下角点搜索开始行
       
       Left_Up_Find=0;
       Right_Up_Find=0;


     if(Base.LeftLoseCnt>=15&&Base.RightLoseCnt>=15)//车子正入十字，双边都有比较多的丢线，此时同时找上面两个角点
     {   Find_Up_Point(0,IMAGE_VALID_H-1-15);//同时找上面两个角点
         if(Left_Up_Find==0&&Right_Up_Find==0)//都没找到
           {
                Cross.FindFlag=0;
                return;
           }
     }
     else{
         Cross.FindFlag=0;//未确定是十字
     }



    if(Left_Up_Find==0&&Right_Up_Find==0&&Base.LeftLoseCnt>=20)//车身偏左，左边丢线较多，优先找右边上角点
    {        Find_Up_Point_Right(0,IMAGE_VALID_H-1-15);
             if(Right_Up_Find!=0)
             {
                 Find_Up_Point_Left(0,IMAGE_VALID_H-1-15);//右上角点找到后再找左上角点
             }
             if(Right_Up_Find==0)//右上角点没找到
             {
                    Cross.FindFlag=0;
                    return;
             }
    }
    else{
        Cross.FindFlag=0;
    }
    

    if(Left_Up_Find==0&&Right_Up_Find==0&&Base.RightLoseCnt>=20)//车身偏右，右边丢线较多，优先找左边上角点
    {        Find_Up_Point_Left(0,IMAGE_VALID_H-1-15);
             if(Left_Up_Find!=0)
             {
                 Find_Up_Point_Right(0,IMAGE_VALID_H-1-15);//左上角点找到后再找右上角点
             }
             if(Left_Up_Find==0)//左上角点没找到
             {
                    Cross.FindFlag=0;
                    return;
             }
    }
    else{
        Cross.FindFlag=0;
    }
////////////////////////////////三种检测情况：正入，左偏，右偏///////////////////////////////////////////////

/////////////////////////////// 三种角点情况的补线/////////////////////////////////////////
   
     
    if(Left_Up_Find!=0&&Right_Up_Find!=0&&(abs(Img.LeftBorder[Left_Up_Find+2]-Img.RightBorder[Right_Up_Find+2])>=30)&&Img.LeftBorder[Left_Up_Find+1]<Img.RightBorder[Right_Up_Find+1])//两个上角点都找到
    {          Cross.FindFlag=1;//确定是十字路口
               down_search_start=min_ab(Left_Up_Find,Right_Up_Find);//下角点搜索上限取上面两个角点靠下的行数
                Find_Down_Point(down_search_start-2,0);//在上拐点下2行作为下角点的截止行
                if(Left_Down_Find>=Left_Up_Find)
                {
                    Left_Down_Find=0;//下角点不能在上角点上面,无效
                }
               if(Right_Down_Find>=Right_Up_Find)
                {
                    Right_Down_Find=0;//下角点不能在上角点上面,无效
                }
               
                if(Left_Down_Find!=0&&Right_Down_Find!=0)//四个角点都在，直接连线
                {     
                      AddingLeftBorderLine(Left_Down_Find-3,Img.LeftBorder[Left_Down_Find-3],Left_Up_Find+3,Img.LeftBorder[Left_Up_Find+3]);
                      AddingRightBorderLine(Right_Down_Find-3,Img.RightBorder[Right_Down_Find-3],Right_Up_Find+3,Img.RightBorder[Right_Up_Find+3]);
                }
                else if(Left_Down_Find==0&&Right_Down_Find!=0)//右下角点找到，左下角点没找到
                {    
                         Lengthen_Left_Boundry(Left_Up_Find+3,0);//向上找三个点作为起始点，向下延长补线
                         AddingRightBorderLine(Right_Down_Find-3,Img.RightBorder[Right_Down_Find-3],Right_Up_Find+3,Img.RightBorder[Right_Up_Find+3]);
                }
                else if(Left_Down_Find!=0&&Right_Down_Find==0)//左下角点找到，右下角点没找到
                {
                        AddingLeftBorderLine(Left_Down_Find-3,Img.LeftBorder[Left_Down_Find-3],Left_Up_Find+3,Img.LeftBorder[Left_Up_Find+3]);
                        Lengthen_Right_Boundry(Right_Up_Find+3,0);//向上找三个点作为起始点，向下延长补线
                }
                else if(Left_Down_Find==0&&Right_Down_Find==0)//两个下角点都没找到
                {
                        Lengthen_Left_Boundry(Left_Up_Find+3,0);//向上找三个点作为起始点，向下延长补线
                        Lengthen_Right_Boundry(Right_Up_Find+3,0);//向上找三个点作为起始点，向下延长补线
                }
    }
    else if(Right_Up_Find!=0&&Left_Up_Find==0)//右上角点找到，左上角点没找到
    {
        down_search_start=Right_Up_Find;
         Find_Down_Point_Right(down_search_start-2,0);
         if(Right_Down_Find!=0&&(Img.RightBorder[Right_Down_Find-2]-Img.RightBorder[Right_Up_Find+2])>=10&&(Right_Up_Find-Right_Down_Find)>=10)//单上角点的十字证据较弱，在找到下角点后还需要进行条件检验
          {
               Cross.FindFlag=1;
               AddingLeftBorderLine(0,10,99,20);//左下角点不管有没有找到，都在最左边加一条斜线
               AddingRightBorderLine(Right_Down_Find-3,Img.RightBorder[Right_Down_Find-3],Right_Up_Find+3,Img.RightBorder[Right_Up_Find+3]);
          }
    }
    else if(Right_Up_Find==0&&Left_Up_Find!=0)//右上角点没找到，左上角点找到
    {    down_search_start=Left_Up_Find;
         Find_Down_Point_Left(down_search_start-2,0);
         if(Left_Down_Find!=0&&Img.LeftBorder[Left_Up_Find+2]-Img.LeftBorder[Left_Down_Find-2]>=10&&(Left_Up_Find - Left_Down_Find) >=10)
          {  
             Cross.FindFlag=1;
              AddingRightBorderLine(0,178,99,178);//右下角点不管有没有找到，都在最右边加一条斜线
              AddingLeftBorderLine(Left_Down_Find-3,Img.LeftBorder[Left_Down_Find-3],Left_Up_Find+3,Img.LeftBorder[Left_Up_Find+3]);
          }
    }

}

///////////////////////////////////////找上下角点/////////////////////////////////////////////////////////////
void Find_Up_Point(int start,int end)//同时寻找两个上角点
{
      int i,t;
      Left_Up_Find=0;
      Right_Up_Find=0;
      if(start>end)
      {
           t=start;
           start=end;
           end=t;

      }//防止大小互换

      if(start<=5){
        start=5;
      }
      if(end>=IMAGE_VALID_H-1-5){
        end=IMAGE_VALID_H-1-5;
      }
      //太过上或太过下不搜索
    for(i=start;i<=end;i++)//从下往上找
    {   if(Left_Up_Find==0&&
         abs(Img.LeftBorder[i]-Img.LeftBorder[i+1])<=3&&//往上左右偏差不大
         abs(Img.LeftBorder[i+1]-Img.LeftBorder[i+2])<=3&&
         abs(Img.LeftBorder[i+2]-Img.LeftBorder[i+3])<=3&&
         Img.LeftBorder[i]-Img.LeftBorder[i-2]>=4&&
         Img.LeftBorder[i]-Img.LeftBorder[i-3]>=10&&//往下左右偏差较大
         Img.LeftBorder[i]-Img.LeftBorder[i-4]>=15)//找到第一个左上角点就停
        {     
             //加多一个限制，取三个点，算角点夹角，小于150有效
             //if(three_point_angle(Img.LeftBorder[i+3],i+3,Img.LeftBorder[i],i,Img.LeftBorder[i-3],i-3)<150)
            {
                   Left_Up_Find=i;//角点所在行

            }

        }

      if(Right_Up_Find==0&&
         abs(Img.RightBorder[i]-Img.RightBorder[i+1])<=3&&//往上左右偏差不大
         abs(Img.RightBorder[i+1]-Img.RightBorder[i+2])<=3&&
         abs(Img.RightBorder[i+2]-Img.RightBorder[i+3])<=3&&
         Img.RightBorder[i]-Img.RightBorder[i-2]<=-4&&
         Img.RightBorder[i]-Img.RightBorder[i-3]<=-10&&//往下左右偏差较大
         Img.RightBorder[i]-Img.RightBorder[i-4]<=-15)//找到第一个右上角点就停
        {     
             //加多一个限制，取三个点，算角点夹角，小于150有效
             //if(three_point_angle(Img.RightBorder[i+3],i+3,Img.RightBorder[i],i,Img.RightBorder[i-3],i-3)<150)
            {
                   Right_Up_Find=i;//角点所在行

            }

        }

       if(Left_Up_Find!=0&&Right_Up_Find!=0)//上面两个角点都找到了就出去
       {
           break;
       }
    }
        if(Left_Up_Find!=0&&Right_Up_Find!=0&&abs(Right_Up_Find-Left_Up_Find)>=30)//两个角点纵向撕裂过大，无效
       {
              Left_Up_Find=0;
              Right_Up_Find=0;

       }
}

void Find_Up_Point_Right(int start,int end)
{     int i,t;
    Right_Up_Find=0;
    if(start>end)
    {  t=start;
       start=end;
       end=t;
    }//防止大小弄反
   
    if(start<=5){
        start=5;
    }
    if(end>=IMAGE_VALID_H-1-5){
        end=IMAGE_VALID_H-1-5;
    }//太过上或太过下不搜索
    for(i=start;i<=end;i++)//从下往上找
    {   if(Right_Up_Find==0&&
         abs(Img.RightBorder[i]-Img.RightBorder[i+1])<=3&&//往上左右偏差不大
         abs(Img.RightBorder[i+1]-Img.RightBorder[i+2])<=3&&
         abs(Img.RightBorder[i+2]-Img.RightBorder[i+3])<=3&&
         Img.RightBorder[i]-Img.RightBorder[i-2]<=-4&&
         Img.RightBorder[i]-Img.RightBorder[i-3]<=-8&&//往下左右偏差较大
         Img.RightBorder[i]-Img.RightBorder[i-4]<=-10)//找到第一个右上角点就停
        {     
             //加多一个限制，取三个点，算角点夹角，小于150有效
             //if(three_point_angle(Img.RightBorder[i+3],i+3,Img.RightBorder[i],i,Img.RightBorder[i-3],i-3)<150&&i>25)
            {
                   Right_Up_Find=i;//角点所在行

            }

        }
        if(Right_Up_Find!=0)//右上角点找到就出去
        {
            break;
        }

    }
}


void Find_Up_Point_Left(int start,int end)
{     int i,t;
    Left_Up_Find=0;
    if(start>end)
    {  t=start;
       start=end;
       end=t;
    }//防止大小弄反
   
    if(start<=5){
        start=5;
    }
    if(end>=IMAGE_VALID_H-1-5){
        end=IMAGE_VALID_H-1-5;
    }//太过上或太过下不搜索
    for(i=start;i<=end;i++)//从下往上找
    {   if(Left_Up_Find==0&&
         abs(Img.LeftBorder[i]-Img.LeftBorder[i+1])<=3&&//往上左右偏差不大
         abs(Img.LeftBorder[i+1]-Img.LeftBorder[i+2])<=3&&
         abs(Img.LeftBorder[i+2]-Img.LeftBorder[i+3])<=3&&
         Img.LeftBorder[i]-Img.LeftBorder[i-2]>=4&&
         Img.LeftBorder[i]-Img.LeftBorder[i-3]>=8&&//往下左右偏差较大
         Img.LeftBorder[i]-Img.LeftBorder[i-4]>=10)//找到第一个左上角点就停
        {     
             //加多一个限制，取三个点，算角点夹角，小于150有效
             //if(three_point_angle(Img.LeftBorder[i+3],i+3,Img.LeftBorder[i],i,Img.LeftBorder[i-3],i-3)<150&&i>25)
            {
                   Left_Up_Find=i;//角点所在行

            }

        }
        if(Left_Up_Find!=0)//左上角点找到就出去
        {
            break;
        }

    }
}



void Find_Down_Point(int start,int end)//同时寻找两个下角点
{
      int i,t;
      Left_Down_Find=0;
      Right_Down_Find=0;
      if(start>end)
      {
           t=start;
           start=end;
           end=t;

      }//防止大小互换

      if(start<=5){
        start=5;
      }
      if(end>=IMAGE_VALID_H-1-5){
        end=IMAGE_VALID_H-1-5;
      }
      //太过上或太过下不搜索
    for(i=start;i<=end;i++)//从下往上找
    {   if(Left_Down_Find==0&&
         abs(Img.LeftBorder[i]-Img.LeftBorder[i-1])<=3&&//往下左右偏差不大
         abs(Img.LeftBorder[i-1]-Img.LeftBorder[i-2])<=3&&
         abs(Img.LeftBorder[i-2]-Img.LeftBorder[i-3])<=3&&
         Img.LeftBorder[i]-Img.LeftBorder[i+2]>=4&&
         Img.LeftBorder[i]-Img.LeftBorder[i+3]>=10&&//往上左右偏差较大
         Img.LeftBorder[i]-Img.LeftBorder[i+4]>=15)//找到第一个左下角点就停
        {     
             //加多一个限制，取三个点，算角点夹角，小于150有效
             //if(three_point_angle(Img.LeftBorder[i+3],i+3,Img.LeftBorder[i],i,Img.LeftBorder[i-3],i-3)<150)
            {
                   Left_Down_Find=i;//角点所在行

            }

        }

      if(Right_Down_Find==0&&
         abs(Img.RightBorder[i]-Img.RightBorder[i-1])<=3&&//往下左右偏差不大
         abs(Img.RightBorder[i-1]-Img.RightBorder[i-2])<=3&&
         abs(Img.RightBorder[i-2]-Img.RightBorder[i-3])<=3&&
         Img.RightBorder[i]-Img.RightBorder[i+2]<=-4&&
         Img.RightBorder[i]-Img.RightBorder[i+3]<=-8&&//往上左右偏差较大
         Img.RightBorder[i]-Img.RightBorder[i+4]<=-10)//找到第一个右下角点就停
        {     
             //加多一个限制，取三个点，算角点夹角，小于150有效
             //if(three_point_angle(Img.RightBorder[i+3],i+3,Img.RightBorder[i],i,Img.RightBorder[i-3],i-3)<150)
            {
                   Right_Down_Find=i;//角点所在行

            }

        }

       if(Left_Down_Find!=0&&Right_Down_Find!=0)//下面两个角点都找到了就出去
       {
           break;
       }
    }
}

void Find_Down_Point_Right(int start,int end)
{     int i,t;
    Right_Down_Find=0;
    if(start>end)
    {  t=start;
       start=end;
       end=t;
    }//防止大小弄反
   
    if(start<=5){
        start=5;
    }
    if(end>=IMAGE_VALID_H-1-5){
        end=IMAGE_VALID_H-1-5;
    }//太过上或太过下不搜索
    for(i=start;i<=end;i++)//从下往上
    {   if(Right_Down_Find==0&&
         abs(Img.RightBorder[i]-Img.RightBorder[i-1])<=3&&//往下左右偏差不大
         abs(Img.RightBorder[i-1]-Img.RightBorder[i-2])<=3&&
         abs(Img.RightBorder[i-2]-Img.RightBorder[i-3])<=3&&
         Img.RightBorder[i]-Img.RightBorder[i+2]<=-4&&
         Img.RightBorder[i]-Img.RightBorder[i+3]<=-8&&//往上左右偏差较大
         Img.RightBorder[i]-Img.RightBorder[i+4]<=-10)//找到第一个右下角点就停
        {     
             //加多一个限制，取三个点，算角点夹角，小于150有效
             //if(three_point_angle(Img.RightBorder[i+3],i+3,Img.RightBorder[i],i,Img.RightBorder[i-3],i-3)<150&&i>25)
            {
                   Right_Down_Find=i;//角点所在行

            }

        }
        if(Right_Down_Find!=0)//右下角点找到就出去
        {
            break;
        }

    }
}

void Find_Down_Point_Left(int start,int end)
{     int i,t;
    Left_Down_Find=0;
    if(start>end)
    {  t=start;
       start=end;
       end=t;
    }//防止大小弄反
   
    if(start<=5){
        start=5;
    }
    if(end>=IMAGE_VALID_H-1-5){
        end=IMAGE_VALID_H-1-5;
    }//太过上或太过下不搜索
    for(i=start;i<=end;i++)//从下往上
    {   if(Left_Down_Find==0&&
         abs(Img.LeftBorder[i]-Img.LeftBorder[i-1])<=3&&//往下左右偏差不大
         abs(Img.LeftBorder[i-1]-Img.LeftBorder[i-2])<=3&&
         abs(Img.LeftBorder[i-2]-Img.LeftBorder[i-3])<=3&&
         Img.LeftBorder[i]-Img.LeftBorder[i+2]>=4&&
         Img.LeftBorder[i]-Img.LeftBorder[i+3]>=8&&//往上左右偏差较大
         Img.LeftBorder[i]-Img.LeftBorder[i+4]>=10)//找到第一个左下角点就停
        {     
             //加多一个限制，取三个点，算角点夹角，小于150有效
             //if(three_point_angle(Img.LeftBorder[i+3],i+3,Img.LeftBorder[i],i,Img.LeftBorder[i-3],i-3)<150&&i>25)
            {
                   Left_Down_Find=i;//角点所在行

            }

        }
        if(Left_Down_Find!=0)//左下角点找到就出去
        {
            break;
        }

    }
}

//////////////////////////////////////////////补线///////////////////////////////////////////////////////////////////
void AddingLeftBorderLine(int y1,int x1,int y2,int x2)//同一边上下两个角点都找到直接连线
{     if(x1!=x2)
    {    float k=1.0*(y2-y1)/(x2-x1);
         float b=y1-k*x1;
        for(int i=0;i<IMAGE_VALID_H;i++)
          {  if(InRange(i,y1,y2))
             {   Img.LeftBorder[i]=(int)((i-b)/k);

                  if(Img.LeftBorder[i]>=MT9V03X_W-1-2)
                 {
                  Img.LeftBorder[i]=MT9V03X_W-1-2;
                 }
                  else if(Img.LeftBorder[i]<=0+2)
                 {
                  Img.LeftBorder[i]=0+2;
                 }//限幅

             SimBinImage[IMAGE_VALID_H-1-i][Img.LeftBorder[i]]=0,
             SimBinImage[IMAGE_VALID_H-1-i][Img.LeftBorder[i]-1]=0,
             SimBinImage[IMAGE_VALID_H-1-i][Img.LeftBorder[i]-2]=0,
             SimBinImage[IMAGE_VALID_H-1-i][Img.LeftBorder[i]+1]=0,
             SimBinImage[IMAGE_VALID_H-1-i][Img.LeftBorder[i]+2]=0,
             CenterFlag[i]=1;
             }
             else
                CenterFlag[i]=0;
          }

    }
    else{
      
        for(int i=0;i<IMAGE_VALID_H;i++)
          {  if(InRange(i,y1,y2))
             {   Img.LeftBorder[i]=x1;

                  if(Img.LeftBorder[i]>=MT9V03X_W-1-2)
                  {
                    Img.LeftBorder[i]=MT9V03X_W-1-2;
                  }
                  else if(Img.LeftBorder[i]<=0+2)
                  {
                    Img.LeftBorder[i]=0+2;
                  }//限幅

             SimBinImage[IMAGE_VALID_H-1-i][Img.LeftBorder[i]]=0,
             SimBinImage[IMAGE_VALID_H-1-i][Img.LeftBorder[i]-1]=0,
             SimBinImage[IMAGE_VALID_H-1-i][Img.LeftBorder[i]-2]=0,
             SimBinImage[IMAGE_VALID_H-1-i][Img.LeftBorder[i]+1]=0,
             SimBinImage[IMAGE_VALID_H-1-i][Img.LeftBorder[i]+2]=0,
             CenterFlag[i]=1;
             }
             else
                CenterFlag[i]=0;
          }
    }
}

void AddingRightBorderLine(int y1,int x1,int y2,int x2)//同一边上下两个角点都找到直接连线
{     if(x1!=x2)
    {    float k=1.0*(y2-y1)/(x2-x1);
         float b=y1-k*x1;
        for(int i=0;i<IMAGE_VALID_H;i++)
          {  if(InRange(i,y1,y2))
             {  Img.RightBorder[i]=(int)((i-b)/k);
                
                if(Img.RightBorder[i]>=MT9V03X_W-1-2)
               {
                Img.RightBorder[i]=MT9V03X_W-1-2;
               }
                else if(Img.RightBorder[i]<=0+2)
               {
                Img.RightBorder[i]=0+2;
               }//限幅

             SimBinImage[IMAGE_VALID_H-1-i][Img.RightBorder[i]]=0,
             SimBinImage[IMAGE_VALID_H-1-i][Img.RightBorder[i]-1]=0,
             SimBinImage[IMAGE_VALID_H-1-i][Img.RightBorder[i]-2]=0,
             SimBinImage[IMAGE_VALID_H-1-i][Img.RightBorder[i]+1]=0,
             SimBinImage[IMAGE_VALID_H-1-i][Img.RightBorder[i]+2]=0,
             CenterFlag[i]=1;
             }
             else
                CenterFlag[i]=0;
          }

    }
    else{
      
        for(int i=0;i<IMAGE_VALID_H;i++)
          {  if(InRange(i,y1,y2))
             {   Img.RightBorder[i]=x1;

                if(Img.RightBorder[i]>=MT9V03X_W-1-2)
                  {
                    Img.RightBorder[i]=MT9V03X_W-1-2;
                  }
                else if(Img.RightBorder[i]<=0+2)
                {
                    Img.RightBorder[i]=0+2;
                }//限幅



             SimBinImage[IMAGE_VALID_H-1-i][Img.RightBorder[i]]=0,
             SimBinImage[IMAGE_VALID_H-1-i][Img.RightBorder[i]-1]=0,
             SimBinImage[IMAGE_VALID_H-1-i][Img.RightBorder[i]-2]=0,
             SimBinImage[IMAGE_VALID_H-1-i][Img.RightBorder[i]+1]=0,
             SimBinImage[IMAGE_VALID_H-1-i][Img.RightBorder[i]+2]=0,
             CenterFlag[i]=1;
             }
             else
                CenterFlag[i]=0;
          }
    }
}

void Lengthen_Right_Boundry(int start,int end)//右边上角点找到下角点没找到
{   int i,t;
    float k=0;
    if(start>=IMAGE_VALID_H-1)
        start=IMAGE_VALID_H-1;
    else if(start<=0)
        start=0;

    if(end>=IMAGE_VALID_H-1)
        end=IMAGE_VALID_H-1;
    else if(end<=0)
        end=0;
    ////////起始点终止点矫正



    if(end>start)
    {
        t=end;
        end=start;
        start=t;
    }//保证start>end，后面从start开始向下延长补线，i--
   
    if(start>IMAGE_VALID_H-1-5){
        AddingRightBorderLine(end,Img.RightBorder[end],start,Img.RightBorder[start]);
    }
    else{
      k=(float)((Img.RightBorder[start]-Img.RightBorder[start+5])/5.0);//这里取斜率的倒数并且加个负号方便计算
      for(i=start;i>=end;i--)
       {   Img.RightBorder[i]=(int)((start-i)*k+Img.RightBorder[start]);
            CenterFlag[i]=1;//因为向下补线所以全置1
             
            if(Img.RightBorder[i]>=MT9V03X_W-1-2)
            {
                Img.RightBorder[i]=MT9V03X_W-1-2;
            }
            else if(Img.RightBorder[i]<=0+2)
            {
                Img.RightBorder[i]=0+2;
            }//限幅

            SimBinImage[IMAGE_VALID_H-1-i][Img.RightBorder[i]]=0,
            SimBinImage[IMAGE_VALID_H-1-i][Img.RightBorder[i]-1]=0,
            SimBinImage[IMAGE_VALID_H-1-i][Img.RightBorder[i]-2]=0,
            SimBinImage[IMAGE_VALID_H-1-i][Img.RightBorder[i]+1]=0,
            SimBinImage[IMAGE_VALID_H-1-i][Img.RightBorder[i]+2]=0;
       }
    }
}

void Lengthen_Left_Boundry(int start,int end)//左边上角点找到下角点没找到
{   int i,t;
    float k=0;
    if(start>=IMAGE_VALID_H-1)
        start=IMAGE_VALID_H-1;
    else if(start<=0)
        start=0;

    if(end>=IMAGE_VALID_H-1)
        end=IMAGE_VALID_H-1;
    else if(end<=0)
        end=0;
    ////////起始点终止点矫正

    if(end>start)
    {
        t=end;
        end=start;
        start=t;
    }//保证start>end，后面从start开始向下延长补线，i--

    if(start>IMAGE_VALID_H-1-5){
        AddingLeftBorderLine(end,Img.LeftBorder[end],start,Img.LeftBorder[start]);
    }
    else{
      k=(float)((Img.LeftBorder[start]-Img.LeftBorder[start+5])/5.0);//这里取斜率的倒数并且加个负号方便计算
      for(i=start;i>=end;i--)
       {   Img.LeftBorder[i]=(int)((start-i)*k+Img.LeftBorder[start]);
            CenterFlag[i]=1;//因为向下补线所以全置1
             
            if(Img.LeftBorder[i]>=MT9V03X_W-1-2)
            {
                Img.LeftBorder[i]=MT9V03X_W-1-2;
            }
            else if(Img.LeftBorder[i]<=0+2)
            {
                Img.LeftBorder[i]=0+2;
            }//限幅

            SimBinImage[IMAGE_VALID_H-1-i][Img.LeftBorder[i]]=0,
            SimBinImage[IMAGE_VALID_H-1-i][Img.LeftBorder[i]-1]=0,
            SimBinImage[IMAGE_VALID_H-1-i][Img.LeftBorder[i]-2]=0,
            SimBinImage[IMAGE_VALID_H-1-i][Img.LeftBorder[i]+1]=0,
            SimBinImage[IMAGE_VALID_H-1-i][Img.LeftBorder[i]+2]=0;
       }
    }
}
/////////////////////////////////环岛//////////////////////////

int ruhuan_line_R_max=85;
int ruhuan_line_R_min=35;//以上两个数值要具体实测，范围就是确保能围住刚入环第一次发现右上角点的位置
volatile int firstRUflag=1;
volatile uint8 right_circle_finished_flag=0;
int right_up_line=0;//刚入环第一次发现右上角点的位置，要固定下来去固定补线
int right_up_line2=0;//后续发现右上角点的位置用来出环判断
CircleTypedef   Circle;


void Element_Init(void)
{
    Cross.FindFlag=0;
     
    Circle.FindFlag='F';
    Circle.FindFlag_L='F';
    Circle.FindFlag_R='F';
    Circle.Inturn_flag='F';
    Circle.Outturn_flag = 'F';
    Circle.state = CircleOut;
    Circle.In_flag='F';
    Circle.Distance=0;
    Circle.InDis_L1=0;
    Circle.InDis_R1=93;
    Circle.OutDis_L2=0;
    Circle.OutDis_R2=50;
    Circle.InturnDis_L=0;
    Circle.InturnDis_R=48;
    Circle.Speed=190;
}


void ElementProcessing(void)//元素处理
{
       
///////////////////////////////环岛//////////////////////////////////
      if(Cross.FindFlag==0&&Circle.FindFlag_L=='F')
      {
         Small_Right_CircleJudge();//右小环岛判断
      }
      if(Cross.FindFlag==0&&Circle.FindFlag_R=='F')
      {
         Small_Left_CircleJudge();//左小环岛判断
      }

//////////////////////////////////////////直道//////////////////////////////////

    Long_Judge();


}


void  Small_Right_CircleJudge(void)
{

/////////////////////////////////////环岛CheckFound状态检测////////////////////////////////////////////
   if(Circle.state==CircleOut&&Circle.FindFlag_R=='F'&&right_circle_finished_flag==0)
   {       
         if(CircleCheckFound_R())//右小环岛条件检测
         {
              Circle.FindFlag='T';
              Circle.Base=SmallR;
              Circle.state=CircleFound;
              Circle.Distance=Wheel.Distance;
          } //刚发现环岛
   }

////////////////////////////////////环岛CheckCenetr检测//////////////////////////
   if(Circle.state==CircleFound)
   {
       if(Wheel.Distance-Circle.Distance>=Circle.InDis_R1)//InDis_R1要实际测量
         {
            Circle.state=CircleCenter;
            Circle.Distance=0;
         }

   }//准备进入环岛，发现环岛后走了一段距离

////////////////////////////////////环岛CircleInTurn检测///////////////////////
    if(Circle.state==CircleCenter)
   {
       if(Find_Up_Point_Right_Circle(0,IMAGE_VALID_H-5)&&Circle.Dir=='R')
        {
             Circle.Inturn_flag='T';
             Circle.state=CircleInTurn;
             Circle.Distance=Wheel.Distance;
            IMU.Yaw_I_Enable='T';//入环打方向，开启陀螺仪积分，TurnRight_I开始累计本次转向角度

        }//准备进入环岛，标志是发现右上角点并且确定是右环岛，同时Inturn_flag置'T'开始补线

   }

//////////////////////////////////环岛CircleInTurn2检测///////////////////////

    if(Circle.state==CircleInTurn)
{
     if(Wheel.Distance-Circle.Distance>=Circle.InturnDis_R)//这个进环岛距离也要实测
     {
                   Circle.state = CircleInTurn2;
                   right_up_line=0;
                   Circle.Inturn_flag='F';
                   Circle.Distance = 0;
     }

}//入环一段距离后停止补线提高稳定性,同时清零找到的右上角点，这个时候差不多完全入环


////////////////////////////////////////环岛CircleIn检测///////////////////////

   if(Circle.state==CircleInTurn2)
{
      if(IMU.TurnRight_I>=150)//陀螺仪角度积分要实测就是转弯转到环岛的中间时的积分值
    {
         Circle.state=CircleIn;
         Circle.Inturn_flag='F';
         Circle.In_flag='T';
    }
}//在这个状态下后续偏差一直用这个转出去环岛

/////////////////////////////////////CircleCheckOut检测//////////////////////////////////

if(Circle.state==CircleIn&&IMU.TurnRight_I>=320)//这个出环陀螺仪积分也要实测
{
        Find_Up_Point_Right_Circle(0,IMAGE_VALID_H-20);
        if((right_up_line2!=0&&right_up_line2<60)||IMU.TurnRight_I >=340)//右上角点找到并且在图像下半部分，或者陀螺仪积分达到出环的最大值给找不到右上角点兜底，这个也要实测
        {
            Circle.In_flag='F';
            Circle.Outturn_flag='T';//找到左上角点了可以开始补线
            Circle.state=CircleOutStraight;
            Circle.Distance=Wheel.Distance;

        }
}

//////////////////////////////////////CircleOutStraight检测////////////////////////////////////

  if(Circle.state==CircleOutStraight)
{
     Find_Up_Point_Right_Circle(0,IMAGE_VALID_H-20);
    if(Wheel.Distance-Circle.Distance>=Circle.OutDis_R2)//这个出环距离也要实测
    {
        Circle.state=CircleOut;
        Circle.Outturn_flag='F';
        Circle.Distance=0;
        Circle.FindFlag_R='F';
        Circle_center_error=0;
        IMU.TurnRight_I=0;
        IMU.Yaw_I_Enable = 'F';
        Circle.FindFlag='F';
        firstRUflag=1;
        right_circle_finished_flag=1;

    }


}
}

void Small_Left_CircleJudge(void)
{

}




bool CircleCheckFound_R(void)//CheckFound状态检测
{
     if(Base.BothLoseCnt<=5&&Base.RightLoseCnt>=15&&Base.LeftLoseCnt<=5&&Continuity_Change_Left(0,99)==0)//左边线连续，右边丢线较多，共同丢线较少
     {
           if(center_error<=20&&center_error>=-20)//到直道才开始环岛角点检测，防止弯道误判
          {  if(Find_Down_Point_Right_Circle(0,IMAGE_VALID_H-1)<45&&Find_Down_Point_Right_Circle(0,IMAGE_VALID_H-1)!=0)//右边偏下找到右下角点
             {
                  Circle.Dir='R';
                  Circle.FindFlag_R='T';
                  return 1;
             }
          }
     }

 return 0;


}



bool CircleCheckFound_L(void)
{













return 0;


}

int Continuity_Change_Left(int start,int end)
{
        int i;
        int t;
        int continuity_change_flag=0;

        if(Base.LeftLoseCnt>=0.9*IMAGE_VALID_H)//左边大部分都丢线，没必要判断了
        return 1;
    
        if(start>end)//都是从下往上计算的，反了就互换一下
       {
          t=start;
          start=end;
          end=t;
       }

       if(start<=5){
        start=5;
      }
      if(end>=IMAGE_VALID_H-1-5){
        end=IMAGE_VALID_H-1-5;
      }//限幅
  
     for(i=start;i<=end;i++)
     {    if(abs(Img.LeftBorder[i]-Img.LeftBorder[i+1])>=5)//相邻两行左边界不能不能隔太远，小于5就是连续，阈值可调
         {
            continuity_change_flag=i;
             break;
    
         }

     }
     
     return continuity_change_flag;


}

int Find_Up_Point_Right_Circle(int start,int end)
{
     int i,t;
    right_up_line2=0;
    if(Base.RightLoseCnt>=0.9*IMAGE_VALID_H)//大部分都丢线，没有拐点判断的意义
        return right_up_line;
    if(start>end)
    {  t=start;
       start=end;
       end=t;
    }//防止大小弄反
   
    if(start<=5){
        start=5;
    }
    if(end>=IMAGE_VALID_H-1-5){
        end=IMAGE_VALID_H-1-5;
    }//太过上或太过下不搜索
    for(i=start;i<=end;i++)//从下往上找
    {   if(right_up_line2==0&&
         abs(Img.RightBorder[i]-Img.RightBorder[i+1])<=3&&//往上左右偏差不大
         abs(Img.RightBorder[i+1]-Img.RightBorder[i+2])<=3&&
         abs(Img.RightBorder[i+2]-Img.RightBorder[i+3])<=3&&
         Img.RightBorder[i]-Img.RightBorder[i-2]<=-4&&
         Img.RightBorder[i]-Img.RightBorder[i-3]<=-10&&//往下左右偏差较大
         Img.RightBorder[i]-Img.RightBorder[i-4]<=-15)//找到第一个右上角点就停
        {     
             //加多一个限制，取三个点，算角点夹角，小于150有效
             //if(three_point_angle(Img.RightBorder[i+3],i+3,Img.RightBorder[i],i,Img.RightBorder[i-3],i-3)<150&&i>25)
                if(i<ruhuan_line_R_max&&i>ruhuan_line_R_min&&firstRUflag)
                {
                     right_up_line=i;
                     firstRUflag=0;
                     break;
                }
            else
            {
                    right_up_line2=i;
                    break;
            }
        }
        

    }
   
        return right_up_line;//返回这个值固定补线
    

}

int Find_Down_Point_Right_Circle(int start,int end)
{

int i,t;
    Right_Down_Find=0;
    if(start>end)
    {  t=start;
       start=end;
       end=t;
    }//防止大小弄反
   
    if(start<=5){
        start=5;
    }
    if(end>=IMAGE_VALID_H-1-5){
        end=IMAGE_VALID_H-1-5;
    }//太过上或太过下不搜索
    for(i=start;i<=end;i++)//从下往上
    {   if(Right_Down_Find==0&&
         abs(Img.RightBorder[i]-Img.RightBorder[i-1])<=3&&//往下左右偏差不大
         abs(Img.RightBorder[i-1]-Img.RightBorder[i-2])<=3&&
         abs(Img.RightBorder[i-2]-Img.RightBorder[i-3])<=3&&
         Img.RightBorder[i]-Img.RightBorder[i+2]<=-4&&
         Img.RightBorder[i]-Img.RightBorder[i+3]<=-10&&//往上左右偏差较大
         Img.RightBorder[i]-Img.RightBorder[i+4]<=-15)//找到第一个右下角点就停
        {     
             //加多一个限制，取三个点，算角点夹角，小于150有效
             if(three_point_angle(Img.RightBorder[i+3],i+3,Img.RightBorder[i],i,Img.RightBorder[i-3],i-3)<150&&i>25)
            {
                   Right_Down_Find=i;//角点所在行

            }

        }
        if(Right_Down_Find!=0)//右下角点找到就出去
        {
            break;
        }

    }
    return Right_Down_Find;
}


void  CircleAddingLine(void)
{
       if( Circle.Inturn_flag=='T')//准备进环开始补线
       {
           if(Circle.Base==SmallR)
           {
             Circle_Draw_Line(0,IMAGE_VALID_H-1-30,188,IMAGE_VALID_H-1-(right_up_line+10));//固定两个点进行固定补线，取第零列第30行和最后一列右角点往上10行
           }
          
       }

       if(Circle.Outturn_flag=='T')
       {     
              if(right_up_line2!=0&&right_up_line2 > 0 && right_up_line2 < 60)
              Lengthen_Right_Boundry(right_up_line2+3,0);//向上找三个点作为起始点，向下延长补线
       }


}

void Circle_Draw_Line(int startX, int startY, int endX, int endY)
{
     int i,x,y;
     int start=0,end=0;

      
     if(startX>=MT9V03X_W-1)
        startX=MT9V03X_W-1;
     else if(startX<=0)
        startX=0;
     if(endX>=MT9V03X_W-1)
        endX=MT9V03X_W-1;
     else if(endX<=0)
        endX=0;
    if(startY>=IMAGE_VALID_H-6)
        startY=IMAGE_VALID_H-6;
     else if(startY<=0)
        startY=0;
     if(endY>=IMAGE_VALID_H-6)
        endY=IMAGE_VALID_H-6;
     else if(endY<=0)
        endY=0;
    ////限幅
  if(startX==endX)//第一种特殊情况补一条竖线
    { if(startY>endY)
     {
         start=endY;
         end=startY;

     }
    else
    {
        start=startY;
        end=endY;
    }
     for(i=start;i<=end;i++)
      {
        if(startX<=1)
         startX=1;
        SimBinImage[i][startX]=0;
        SimBinImage[i][startX-1]=0;
      }
    }
 else if(startY==endY)//第二种特殊情况补一条横线
    {
        if(startX>endX)
     {
         start=endX;
         end=startX;

     }
    else
    {
        start=startX;
        end=endX;
    }
      for(i=start;i<=end;i++)
      {
        if(startY<=1)
         startY=1;
        SimBinImage[startY][i]=0;
        SimBinImage[startY-1][i]=0;
      }
    }
    else //正常情况补一条斜线
    {
       if(startY>endY)
      {
         start=endY;
         end=startY;

      }
      else
      {
         start=startY;
         end=endY;
      }
      for(i=start;i<=end;i++)
      {
         x =(int)(startX+(endX-startX)*(i-startY)/(endY-startY));//两点式变形
         if(x>=MT9V03X_W-1)
         {
             x=MT9V03X_W-1;
         }
         else if(x<=15)
         {
             x=15;
         }//限幅
         SimBinImage[i][x] = 0;
         SimBinImage[i][x-1] = 0;
         SimBinImage[i][x-2] = 0;
         SimBinImage[i][x-3] = 0;
         SimBinImage[i][x-4] = 0;
         SimBinImage[i][x-5] = 0;
         SimBinImage[i][x-6] = 0;
         SimBinImage[i][x-7] = 0;
         SimBinImage[i][x-8] = 0;
         SimBinImage[i][x-9] = 0;
         SimBinImage[i][x-10] = 0;
         SimBinImage[i][x-11] = 0;
         SimBinImage[i][x-12] = 0;
         SimBinImage[i][x-13] = 0;
         SimBinImage[i][x-14] = 0;
         SimBinImage[i][x-15] = 0;
      }//固定补线每个点往左15个元素涂黑
      if(startX>endX)
     {
         start=endX;
         end=startX;

     }
    else
    {
        start=startX;
        end=endX;
    }
    for(i=start;i<=end;i++)
       {
           y =(int)(startY+(endY-startY)*(i-startX)/(endX-startX));//两点式变形
            if(y>=IMAGE_VALID_H-1)
            y=IMAGE_VALID_H-1;
            else if(y<=0)
             y=0;

           SimBinImage[y][i] = 0;
       }
    } //确保两点连线的直线都被涂黑，防止出现断线

}

///////////////////////////////////////////////直道///////////////////////////////////////////////////////////////////

int long_flag=0;

void Long_Judge(void)
{

  if(Search_Stop_Line >=90&& Base.BothLoseCnt <= 10 && Base.LeftLoseCnt <=20 && Base.RightLoseCnt <=20&&Circle.FindFlag=='F'&&Cross.FindFlag==0)
{
     long_flag=1;

}
else{
    long_flag=0;

}

}

float Acc_speed=0;
float Center_error_long=30;
float Kp_acc=0.5;


void Long_Judge_Acc(void)
{
 if(abs(center_error)<=Center_error_long&& Base.BothLoseCnt <= 10 && Base.LeftLoseCnt <=20 && Base.RightLoseCnt <=20)
 {
   Acc_speed=(Center_error_long-abs(center_error))*Kp_acc;
   long_flag=1;

 }

else{
   Acc_speed=0;
   long_flag=0;
}
}





    




























