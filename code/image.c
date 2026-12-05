#include "zf_common_headfile.h"
#include "image.h"
#include "zf_common_function.h"
#include"image_used.h"


uint8 SimBinImage[IMAGE_VALID_H][MT9V03X_W];// 全局变量
uint8 current_threshold; // 全局变量
ImageDealType   Img;  // 图像处理类型，全局变量
BaseTypedef     Base; //获取赛道基本信息标志位，全局变量
int lose_error=10; //标志位函数计算
int Longest_White_Column_Left[2]; //【0】是白列长度，【1】是下标，第j列
int Longest_White_Column_Right[2];   
volatile int White_Column[MT9V03X_W];//  每列白列长度,下标代表列号，值代表该列白色像素的数量
int Search_Stop_Line;  //  搜索截至行，取最长白列的长度作为搜索截止行
int right_line_lost=0; 
int left_line_lost=0;
bool Left_Lost_Flag[IMAGE_VALID_H]; //每一行左边界是否丢线，丢线为1，不丢线为0，最下面是第0行，最上面是第IMAGE_VALID_H-1行
bool Right_Lost_Flag[IMAGE_VALID_H]; //每一行右边界是否丢线，丢线为1，不丢线为0，最下面是第0行，最上面是第IMAGE_VALID_H-1行





void camera_image_process(void)
{   current_threshold=Threshold_otsu()+1;  //计算二值化阈值
    GetSimBinImage();//二值化
    Longest_White_Column();  // 双最长白列巡线、


      ElementProcessing();//环岛元素处理
      if(Circle.FindFlag=='T')
      {
         CircleAddingLine();//环岛补线
      }

      if(Circle.Inturn_flag=='T'||Circle.Outturn_flag=='T')
     {
         Longest_White_Column();             //补线之后需要重新扫线（只针对补线采用涂黑像素的的元素）
     }





    GetBorder();//获取赛道基本信息标志位
    //Camera_Protect();//赛道保护

    if(Circle.FindFlag == 'F'&&Circle.FindFlag_R == 'F'&&Circle.FindFlag_L == 'F'&&right_circle_finished_flag==1)//环岛后才开启十字检测
    {
        Cross_Detect();//检测十字元素
    }



    if(Cross.FindFlag==1)
    {
      Longest_White_Column();  // 补线后重新双最长白列巡线
      GetBorder();//补线后重新获取赛道基本信息标志位
    }



    Centererror_Cal();//计算中线误差

}






uint8 Threshold_otsu(void)   // 大津法算阈值
{
    unsigned long HistoGram[256];     // 灰度分布直方图
    signed short j, i;
    unsigned long pixels_fore=0;    // 前景像素数
    unsigned long pixels_back=0;    // 背景像素数
    unsigned long pixels_all=0;     // 全图总像素数
    unsigned long gray_fore=0;      // 前景灰度总和
    unsigned long gray_back=0;      // 背景灰度总和
    unsigned long gray_all=0;       // 全图灰度总和
    float rate_fore;                // 前景像素占比
    float rate_back;                // 背景像素占比
    float mean_fore;                // 前景灰度均值
    float mean_back;                // 背景灰度均值
    signed short MinValue, MaxValue;
    signed short Threshold0=0;
    float SigmaB, Sigma;  // SigmaB最大类间方差，Sigma当前类间方差

    for(i=0;i<256;i++)
    {
        HistoGram[i]=0;
    }
 // 灰度分布直方图初始化

    for(i=IMAGE_START_ROW;i<MT9V03X_H;i++)
    {
        for(j=0;j<MT9V03X_W;j++)
        {
            HistoGram[mt9v03x_image[i][j]]++;
        }
    }
// 统计灰度分布   裁掉20行无效数据

   for(MinValue=0; MinValue<256&&HistoGram[MinValue]==0; MinValue++);
   for(MaxValue=255; MaxValue>MinValue&&HistoGram[MaxValue]==0; MaxValue--);
   //找到最大值最小值
   if(MaxValue==MinValue)
   {
       return (uint8)MaxValue;  // 图像中只有一种颜色
   }
    if(MinValue+1==MaxValue)
    {
         return (uint8)MinValue;  // 图像中只有二种颜色
    }
    SigmaB=-1;  // 设为初始最小值，保证第一轮就能刷新为当前方差
    for(i=MinValue; i<=MaxValue; i++)
    {
        pixels_all+=HistoGram[i];  // 全图总像素
        gray_all+=i*HistoGram[i];  // 全图灰度总值
    }

    for(i=MinValue; i<MaxValue; i++)
    {
         pixels_fore+=HistoGram[i];  // 前景像素数
         gray_fore+=i*HistoGram[i];  // 前景灰度总和
        pixels_back=pixels_all-pixels_fore;  // 背景像素数
        gray_back=gray_all-gray_fore;  // 背景灰度总和
        rate_fore=(float)pixels_fore/pixels_all;  // 前景像素占比
        rate_back=(float)pixels_back/pixels_all;  // 背景像素占比
        mean_fore=(float)gray_fore/pixels_fore;  // 前景灰度均值
        mean_back=(float)gray_back/pixels_back;  // 背景灰度均值
        Sigma=rate_fore*rate_back*(mean_fore-mean_back)*(mean_fore-mean_back);  // 类间方差
        if(Sigma>SigmaB)
        {
             SigmaB=Sigma;
             Threshold0=i;
        }



 }

 return (uint8)Threshold0;   //返回阈值

}



void GetSimBinImage(void)  // 二值化
{
     signed short i,j;

    for(i=0;i<IMAGE_VALID_H;i++)
    {
        for(j=0;j<MT9V03X_W;j++)
        {
            if(mt9v03x_image[i+IMAGE_START_ROW][j]>current_threshold)
            {
                SimBinImage[i][j]=IMG_WHITE;
            }
            else
            {
                SimBinImage[i][j]=IMG_BLACK;
            }
        }
    }
}

void Longest_White_Column(void) // 双最长白列
{
    int i,j;
    int start_column=Search_Start_Cloumn;  //搜索起始列
    int end_column=Search_End_Cloumn;   //搜索结束列
    int left_border=0,right_border=0;  //临时储存赛道边界信息
    Longest_White_Column_Left[0] = 0; //最长白列,[0]是最长白列的长度，[1】是第某列
    Longest_White_Column_Left[1] = 0; //最长白列,[0]是最长白列的长度，[1】是第某列
    Longest_White_Column_Right[0] = 0; //最长白列,[0]是最长白列的长度，[1】是第某列
    Longest_White_Column_Right[1] = 0; //最长白列,[0]是最长白列的长度，[1】是第某列
    
    if(Circle.FindFlag == 'T'&&Circle.Base==SmallR)
    {
        start_column=Search_Start_Cloumn_Circle ;
    }
    else
    {
        start_column=Search_Start_Cloumn;
    }
    
    if(Circle.FindFlag == 'T'&&Circle.Base==SmallL)
    {
        end_column=Search_End_Cloumn_Circle ;
    }
    else
    {
        end_column=Search_End_Cloumn;
    }
    ///////环岛搜索起始行截止行有所变化

    for(i=IMAGE_VALID_H-1;i>=0;i--)  //数据清零
    {
        Right_Lost_Flag[IMAGE_VALID_H-1-i]=0;   //最下面是第0行，最上面是第IMAGE_VALID_H-1行
        Left_Lost_Flag[IMAGE_VALID_H-1-i]=0;
        Img.LeftBorder[IMAGE_VALID_H-1-i]=0;  //初始化左边界，最左边
        Img.RightBorder[IMAGE_VALID_H-1-i]=MT9V03X_W-1; //初始化右边界，最右边
    }
  for(i=0;i<MT9V03X_W;i++)
    {
        White_Column[i]=0;  //每列白列长度清零
    }

  for (j=start_column; j<=end_column; j++)  //从左到右，从下到上，计算每列白列长度
  {
      for (i=IMAGE_VALID_H-1; i>=0; i--)
      {    
           if(SimBinImage[i][j]==IMG_BLACK)
           {
               break;  //遇到黑色就停止计数
           }
           else
           {
               White_Column[j]++;  //白色就计数
           }
           
      }
  }

    //从左到右找左最长白列
    Longest_White_Column_Left[0] =0;
    for(i=start_column;i<=end_column;i++)
    {
        if (Longest_White_Column_Left[0] < White_Column[i])//找最长的那一列
        {
            Longest_White_Column_Left[0] = White_Column[i];//【0】是白列长度
            Longest_White_Column_Left[1] = i;              //【1】是下标，第j列
        }
    }
    //从右到左找右边最长白列
    Longest_White_Column_Right[0] = 0;//【0】是白列长度
    for(i=end_column;i>=start_column;i--)//从右往左，注意条件，找到左边最长白列位置就可以停了
    {
        if (Longest_White_Column_Right[0] < White_Column[i])//找最长的那一列
        {
            Longest_White_Column_Right[0] = White_Column[i];//【0】是白列长度
            Longest_White_Column_Right[1] = i;              //【1】是下标，第j列
        }
    }
    Search_Stop_Line = Longest_White_Column_Left[0]; //搜索截止行取最长白列的长度，这里左右都可以取, 理论上左右差别不大
    for(i=IMAGE_VALID_H-1;i>=IMAGE_VALID_H-Search_Stop_Line;i--)  //寻线到最长白列行数
    {        
        for(j=Longest_White_Column_Right[1];j<=MT9V03X_W-1-2;j++) //从右边的最长白列开始往右找右边界)
        {
             if(SimBinImage[i][j]==IMG_WHITE&&SimBinImage[i][j+1]==IMG_BLACK&&SimBinImage[i][j+2]==IMG_BLACK)// 右边界白黑黑)
              {
                    right_border=j;
                    Right_Lost_Flag[IMAGE_VALID_H-1-i]=0;  //右丢线数组，丢线置1，不丢线置0
                    break;
              }

              else if(j>=MT9V03X_W-1-2) //没找到右边界，把屏幕最右赋值给右边界
              {
                    right_border=MT9V03X_W-1;
                    Right_Lost_Flag[IMAGE_VALID_H-1-i]=1;  //右丢线数组，丢线置1，不丢线置0
                    break;
                     
              }
        }
       for(j=Longest_White_Column_Left[1];j>=0+2;j--) //从左边的最长白列开始往左找左边界
       {
            if(SimBinImage[i][j]==IMG_WHITE&&SimBinImage[i][j-1]==IMG_BLACK&&SimBinImage[i][j-2]==IMG_BLACK)// 左边界黑黑白
            {
                left_border=j;
                Left_Lost_Flag[IMAGE_VALID_H-1-i]=0;  //左丢线数组，丢线置1，不丢线置0
                break;
            }
            else if(j<=0+2) //没找到左边界，把屏幕最左赋值给左边界
            {
                left_border=0;
                Left_Lost_Flag[IMAGE_VALID_H-1-i]=1;  //左丢线数组，丢线置1，不丢线置0
                break;
            }
        }
        Img.LeftBorder[IMAGE_VALID_H-1-i]=left_border;       //左边边界数组，最底下是第0行，最上面是第IMAGE_VALID_H-1行
        Img.RightBorder[IMAGE_VALID_H-1-i]=right_border;      //右边边界数组，最底下是第0行，最上面是第IMAGE_VALID_H-1行
    }

}

void ImageFlag_Init(void)  //获取赛道信息标志位初始化
{     Base.firstleftlose=IMAGE_VALID_H-1;//左边线第一次丢线行数
      Base.firstrightlose=IMAGE_VALID_H-1;//右边线第一次丢线行数
      Base.firstleftloseflag=1;//左边线丢线标志位
      Base.firstrightloseflag=1;//右边线丢线标志位
      Base.firstroadnormal=IMAGE_VALID_H-1;//第一次左右同时不丢线路宽计算正常的行数
      Base.firstroaderror=IMAGE_VALID_H-1;//第一次因为左或右丢线导致路宽就算不正常的行数
      Base.firstroadnormalflag=1;//第一次路宽计算正常标志位
      Base.firstroaderrorflag=1;//第一次路宽计算不正常标志位
      Base.firstleftnormol=0;//左边线第一次正常行数
      Base.firstrightnormol=0;//右边线第一次正常行数
      Base.firstleftnormolflag=1;//左边线正常标志位
      Base.firstrightnormolflag=1;//右边线正常标志位
      Base.LeftLoseCnt=0;//左边丢线数
      Base.RightLoseCnt=0;//右边丢线数
      Base.BothLoseCnt=0;//左右同时丢线
}

void GetBorder(void)  //获取赛道基本信息标志位
{    ImageFlag_Init();//图像帧初始化
     for(int i=0;i<IMAGE_VALID_H;i++)
{    //左边线
    if(Img.LeftBorder[i]<0+lose_error||Img.LeftBorder[i]>MT9V03X_W-1-lose_error
    ||Img.LeftBorder[i]>Img.RightBorder[i]||SimBinImage[IMAGE_VALID_H-1-i][max_ab(Img.LeftBorder[i] - 1, 0)]==IMG_WHITE
    ||SimBinImage[IMAGE_VALID_H-1-i][min_ab(Img.LeftBorder[i] + 1, MT9V03X_W-1)]==IMG_BLACK)//五种左边丢线情况
     Img.LeftBorderFindFlag[i] = 'F', Base.LeftLoseCnt++ ;
    
     else Img.LeftBorderFindFlag[i] = 'T';
     if(Img.LeftBorderFindFlag[i] =='F'&&Base.firstleftloseflag){
      Base.firstleftlose=i;
      Base.firstleftloseflag=0;
     }

     if(Img.LeftBorderFindFlag[i] == 'T'&&Base.firstleftnormolflag){
         Base.firstleftnormolflag=0;
         Base.firstleftnormol=i;
     }

     //计算斜率信息
     if(i>=3&&Img.LeftBorderFindFlag[i]=='T'&&Img.LeftBorderFindFlag[i-1]=='T'&&
        Img.LeftBorderFindFlag[i-2]=='T'&&Img.LeftBorderFindFlag[i-3]=='T')
        Img.LeftSlope[i]=((Img.LeftBorder[i]-Img.LeftBorder[i-3])/3.0);
        else if (i<3&&Img.LeftBorderFindFlag[i]=='T')
        Img.LeftSlope[i]=0;
        else
        Img.LeftSlope[i]=NoneSlope;


     //右边线
    if (Img.RightBorder[i] < 0 + lose_error || Img.RightBorder[i] > MT9V03X_W - 1 - lose_error ||
            Img.RightBorder[i] < Img.LeftBorder[i] ||SimBinImage[IMAGE_VALID_H - i - 1][min_ab(Img.RightBorder[i] + 1,MT9V03X_W-1 )] == IMG_WHITE
            ||SimBinImage[IMAGE_VALID_H - i - 1][max_ab(Img.RightBorder[i] - 1, 0)] == IMG_BLACK)
            Img.RightBorderFindFlag[i] = 'F', Base.RightLoseCnt++;
        else Img.RightBorderFindFlag[i] = 'T';
    if(Img.RightBorderFindFlag[i] == 'F' && Base.firstrightloseflag){
            Base.firstrightlose = i;
            Base.firstrightloseflag = 0;
        }
      if(Img.RightBorderFindFlag[i] == 'T'&&Base.firstrightnormolflag){
         Base.firstrightnormolflag=0;
         Base.firstrightnormol=i;
     }

     //计算斜率信息
     if(i>=3&&Img.RightBorderFindFlag[i]=='T'&&Img.RightBorderFindFlag[i-1]=='T'&&
        Img.RightBorderFindFlag[i-2]=='T'&&Img.RightBorderFindFlag[i-3]=='T')
        Img.RightSlope[i]=((Img.RightBorder[i]-Img.RightBorder[i-3])/3.0);
        else if (i<3&&Img.RightBorderFindFlag[i]=='T')
        Img.RightSlope[i]=0;
        else
        Img.RightSlope[i]=NoneSlope;



     //双边同时丢线
     if ((Img.LeftBorder[i] < 0 + lose_error || Img.LeftBorder[i] > MT9V03X_W - 1 - lose_error ||
            Img.LeftBorder[i] > Img.RightBorder[i] ||SimBinImage[IMAGE_VALID_H-1-i][max_ab(Img.LeftBorder[i] - 1, 0)]==IMG_WHITE
            ||SimBinImage[IMAGE_VALID_H - i - 1][min_ab(Img.LeftBorder[i] + 1, MT9V03X_W -1)] == 0)&&
            (Img.RightBorder[i] < 0 + lose_error || Img.RightBorder[i] > MT9V03X_W  - 1 - lose_error ||
            Img.RightBorder[i] < Img.LeftBorder[i]||SimBinImage[IMAGE_VALID_H - i - 1][min_ab(Img.RightBorder[i] + 1,MT9V03X_W-1 )]
           || SimBinImage[IMAGE_VALID_H - i - 1][max_ab(Img.RightBorder[i] - 1, 0)] == 0))
        {
            Base.BothLoseCnt++;

        }

}

}

int Camera_Protect_Flag=0;
void Camera_Protect(void)
{
   if(Search_Stop_Line<=10||Base.BothLoseCnt>=95||Base.LeftLoseCnt>=95||Base.RightLoseCnt>=95)
{
        Camera_Protect_Flag=1;
}
 else{
      Camera_Protect_Flag=0;
 }


}