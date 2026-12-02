/**
  ****************************(C) COPYRIGHT SMU2021 AJI****************************
  * @file       UI_task.c/.h
  * @brief      自定义UI任务
  * @note       
  * @history
  *  Version    Date            Author          Modification
  *  V1.0.0     Mar-18-2021     LRJ             1. done
  *
  @verbatim
  ==============================================================================

  ==============================================================================
  @endverbatim
  ****************************(C) COPYRIGHT SMU2021 AJI****************************
  */


#include "UI_task.h"
#include "main.h"
#include "string.h"
#include "freertos.h"
#include "task.h"
#include "math.h"
#include "protocol.h"
#include "referee_st.h"
#include "struct_typedef.h"
#include "usart.h"
#include "st_UI.h"
#include "bsp_buzzer.h"
#include "ammunition_feed_ctrl.h"
#include "voltage_task.h"
#include "detect_task.h"
 
graphic_data_struct_t Line_0,Line_1,Line_2,Line_3,Line_4,Line_5,Line_6,Line_7; //瞄准线




ext_client_custom_character_t Line_C1,Line_C2,Line_C3,Line_C4,Line_C5;//瞄准线的适用距离
graphic_data_struct_t D_C1,D_C2,D_C3,D_C4,FS;//底盘的四个圆，表示底盘四个电机和发射机构状态
ext_client_custom_character_t yaw,pitch,dr;//yaw，pitch,遥控器状态
ext_client_custom_character_t yaw_angle,pitch_angle;//pitch和yaw的角度
graphic_data_struct_t battery1,battery2;//电池
ext_client_custom_character_t battery_Num;//电池电量


void float_to_str(char* str, float num,int precision);//将浮点型转换为字符型,第三个参数是小数位数
void Draw(void);//推送图像



/**************************************************************************************************************/
void UI_task(void const *pvParameters)//绘制ui的函数
{
	/*初始化数据*/
	memset(&Line_0,0,sizeof(Line_0));//中心垂线
	memset(&Line_C1,0,sizeof(Line_C1));
	memset(&battery2,0,sizeof(battery2));

	/**********************************************************************************************************/
		//注：字符型图形只有大写
		// 1920* 1080  左下角为(0,0)
		for(int i=0;i<8;i++){
}


	Line_Draw(&Line_0,"mid",UI_Graph_ADD,9,UI_Color_Yellow,2,945,500,995,500);//水平线1
	Line_Draw(&Line_2,"002",UI_Graph_ADD,9,UI_Color_Yellow,2,945,250,945,500);//竖直线
	Line_Draw(&Line_1,"001",UI_Graph_ADD,9,UI_Color_Yellow,2,945,450,985,450);//水平线2	
	Line_Draw(&Line_3,"003",UI_Graph_ADD,9,UI_Color_Yellow,2,945,400,975,400);//水平线3	
	Line_Draw(&Line_4,"004",UI_Graph_ADD,9,UI_Color_Yellow,2,945,350,964,350);//水平线4	
	Line_Draw(&Line_5,"005",UI_Graph_ADD,9,UI_Color_Yellow,2,550,0,750,100);//碰撞线1	
	Line_Draw(&Line_6,"006",UI_Graph_ADD,9,UI_Color_Yellow,2,750,100,1150,100);//碰撞线2	
	Line_Draw(&Line_7,"007",UI_Graph_ADD,9,UI_Color_Yellow,2,1150,100,1350,0);//碰撞线3	
	Circle_Draw(&D_C1,"di1",UI_Graph_ADD,9,UI_Color_Purplish_red,2,40,860,10);
	Circle_Draw(&D_C2,"di2",UI_Graph_ADD,9,UI_Color_Purplish_red,2,65,860,10);
	Circle_Draw(&D_C3,"di3",UI_Graph_ADD,9,UI_Color_Purplish_red,2,90,860,10);
	Circle_Draw(&D_C4,"di4",UI_Graph_ADD,9,UI_Color_Purplish_red,2,115,860,10);
		



	Char_Draw(&Line_C1,"M1",UI_Graph_ADD,8,UI_Color_White,15,2,3,1170,465,"2m");//幂位
	
	

/*	Float_Draw(&num,"Yao",UI_Graph_ADD,6,UI_Color_Purplish_red,15,3,3,300,875,yaw_angle_in);
	这里弃用绘制浮点数的原因是底层代码似乎有bug，所以改用浮点数转化为字符型的方法来绘制*/
	
	
	
	/*for(u8 i=1;i<10;i++)//清空所有图层(其实客户端的清除效果类似，且之前试过一次似乎没有生效？可能是调用方法不当，日后再试)
	
	{
		UI_Delete(UI_Graph_Del,i);
	}
	*/
	
	while(1)  //注意st_UI.c的id与车对应
	{
		Draw();
		vTaskDelay(120);
	}
}






void Draw(void)
{
		UI_ReFresh(1,Line_5);
		UI_ReFresh(1,Line_6);
		UI_ReFresh(1,Line_7);
		UI_ReFresh(5,Line_0,Line_1,Line_2,Line_3,Line_4);
		UI_ReFresh(2,D_C1,D_C2);
		UI_ReFresh(2,D_C3,D_C4);

//		UI_ReFresh(1,Line_5);
//		Char_ReFresh(Line_C1);
//		Char_ReFresh(Line_C2);
//		Char_ReFresh(Line_C3);
//		Char_ReFresh(Line_C4);
//		Char_ReFresh(Line_C5);
//		Char_ReFresh(yaw_angle);
//		Char_ReFresh(yaw);
//		Char_ReFresh(pitch_angle);
//		Char_ReFresh(pitch);
//		Char_ReFresh(dr);
//		Char_ReFresh(battery_Num);
//		UI_ReFresh(1,battery1);
//		UI_ReFresh(1,battery2);
}



void float_to_str(char* str, float num, int precision)
{
    int i;
    int low_lim = 0;
    char* start = str;//使该指针最后可以复位
    int n = 0;
    char ch[20];
    int high_lim = 3;//保留补位设置
    int high;//float_整数部分  
    float low;//float_小数部分 
    int high_F = 0, low_F = 0;
    high = (int)num;
    if (precision == 0)
    {
        if (num >= 0)//输入为正的情况
        {
            while (high > 0) {
                ch[n++] = '0' + high % 10;
                high = high / 10;
                high_F++;
            }
            for (i = 0; i < high_lim - high_F; i++)
            {
                ch[n++] = '0';
            }
            ch[n++] = '+';
        }
        if (num < 0) 
        {
            while (high < 0) {
                ch[n++] = '0' - high % 10;
                high = high / 10;
                high_F++;
            }
            for (i = 0; i < high_lim - high_F; i++)
            {
                ch[n++] = '0';
            }
            ch[n++] = '-';
        }

        for (i = n - 1; i >= 0; i--)//倒序
        {
            *str++ = ch[i];
        }

    }
    if (precision > 0)
    {
        float eps = 0;
        eps = 1;
        low_lim = precision;
        for (i = 0; i < precision; i++)
        {
            eps /= 10;
        }
        low = num - high;
        //printf("整数是：%d\n", high);
        if (num >= 0)//输入为正的情况
        {
            while (high > 0) {
                ch[n++] = '0' + high % 10;
                high = high / 10;
                high_F++;
            }
            for (i = 0; i < high_lim - high_F; i++)
            {
                ch[n++] = '0';
            }
            ch[n++] = '+';
            for (i = n - 1; i >= 0; i--)//倒序
            {
                *str++ = ch[i];
            }
            *str++ = '.';

            num -= (int)num;
            // printf("num=%lf\n", num);
            float tp = 0.1;
            if (num >= eps)
            {
                while (num >= eps) {//精度限制 
                  //printf("此时小数部分为=%lf\n", low);
                    num -= tp * (int)(low * 10);
                    //printf("已经去了一位的num=%lf\n", num);
                    tp /= 10;
                    *str++ = '0' + (int)(low * 10);
                    low = low * 10.0 - (int)(low * 10);
                    low_F++;
                }
                for (i = 0; i < low_lim - low_F; i++)
                {
                    *str++ = '0';
                }
            }
            else
            {
                for (float i = 1; i > eps; i /= 10)
                    *str++ = '0';
            }
        }


        else if (num < 0)//负数情况
        {
            while (high < 0)
            {
                ch[n++] = '0' - high % 10;
                high = high / 10;
                high_F++;
            }
            for (i = 0; i < high_lim - high_F; i++)
            {
                ch[n++] = '0';
            }
            ch[n++] = '-';
            for (i = n - 1; i >= 0; i--)//倒序
            {
                *str++ = ch[i];
            }
            *str++ = '.';

            num -= (int)num;
            num = -num;
            low = -low;
            float tp = 0.1;
            if (num >= eps)
            {
                while (num >= eps) {//精度限制 
   //         printf("此时小数部分为=%lf\n", low);
                    num -= tp * (int)(low * 10);
                    //                  printf("已经去了一位的num=%lf\n", num);
                    tp /= 10;
                    *str++ = '0' + (int)(low * 10);
                    low = low * 10.0 - (int)(low * 10);
                    low_F++;
                }
                for (i = 0; i < low_lim - low_F; i++)
                {
                    *str++ = '0';
                }
            }
            else
            {
                for (float i = 1; i > eps; i /= 10)
                    *str++ = '0';
            }
        }
    }
    *str = '\0';
    str = start;
}


//	/*for(u8 i=1;i<10;i++)//清空所有图层(其实客户端的清除效果类似)
//	{
//		UI_Delete(UI_Graph_Del,i);
//	}*/

//	while(1)
//	{	UI_ReFresh(5,Line_0,Line_1,Line_2,Line_3,Line_4);
//		UI_ReFresh(1,Line_5);
//		Char_ReFresh(Line_C1);
//		Char_ReFresh(Line_C2);
//		Char_ReFresh(Line_C3);
//		Char_ReFresh(Line_C4);
//		Char_ReFresh(Line_C5);
//		Char_ReFresh(Line_ofL);
//		UI_ReFresh(5,D_C1,D_C2,D_C3,D_C4,FS);
//		Char_ReFresh(pitch);
//		Char_ReFresh(yaw);
//		Char_ReFresh(pitch);
//		Char_ReFresh(dr);
//		vTaskDelay(100);
//	}
//}










/*                   //       1920* 1080
ext_client_custom_character_t Line_2;

void UI_task(void const *pvParameters)
{
	memset(&Line_1, 0, sizeof(Line_1));//中心垂线
	memset(&Line_2, 0, sizeof(Line_2));

	float width = 240, y = 610;                              //单位像素
	Line_Draw(&Line_1, "091", UI_Graph_ADD, 9, UI_Color_White, 1, (960 - width * 0.5), y, (960 + width * 0.5), y);               
//	Char_Draw(&Line_2, "092", UI_Graph_Del, 8, UI_Color_White, 14, 2, 1, (960 + width * 0.5) + 5, y, "2m");
//	Line_Draw(&Line_1, "091", UI_Graph_ADD, 9, UI_Color_White, 1, (960 - width * 0.5), y, (960 +width * 0.5), y);               //2m
//	Char_Draw(&Line_2, "092", UI_Graph_ADD, 8, UI_Color_White, 14, 2, 1, (960 + width * 0.5)+5, y, "2m");

	width = 180; y = 680;
//	Line_Draw(&Line_1, "091", UI_Graph_Del, 9, UI_Color_White, 1, (960 - width * 0.5), y, (960 + width * 0.5), y);
//	Char_Draw(&Line_2, "092", UI_Graph_Del, 8, UI_Color_White, 14, 2, 1, (960 + width * 0.5) + 5, y, "4m");
//	Line_Draw(&Line_1, "091", UI_Graph_ADD, 9, UI_Color_White, 1, (960 - width * 0.5), y, (960 + width * 0.5), y);               //4m
//	Char_Draw(&Line_2, "092", UI_Graph_ADD, 8, UI_Color_White, 14, 2, 1, (960 + width * 0.5)+5, y, "4m");

//	width = 120; y = 750;
//	Line_Draw(&Line_1, "091", UI_Graph_Del, 9, UI_Color_White, 1, (960 - width * 0.5), y, (960 + width * 0.5), y);
//	Char_Draw(&Line_2, "092", UI_Graph_Del, 8, UI_Color_White, 14, 2, 1, (960 + width * 0.5) + 5, y, "6m");
//    Line_Draw(&Line_1, "091", UI_Graph_ADD, 9, UI_Color_White, 1, (960 - width * 0.5), y, (960 + width * 0.5), y);               //6m
//	Char_Draw(&Line_2, "092", UI_Graph_ADD, 8, UI_Color_White, 14, 2, 1, (960 + width * 0.5)+5, y, "6m");

//	width = 60; y = 820;
//	Line_Draw(&Line_1, "091", UI_Graph_Del, 9, UI_Color_White, 1, (960 - width * 0.5), y, (960 + width * 0.5), y);
//	Char_Draw(&Line_2, "092", UI_Graph_Del, 8, UI_Color_White, 14, 2, 1, (960 + width * 0.5) + 5, y, "8m");
//	Line_Draw(&Line_1, "091", UI_Graph_ADD, 9, UI_Color_White, 1, (960 - width * 0.5), y, (960 + width * 0.5), y);                //8m
//	Char_Draw(&Line_2, "092", UI_Graph_ADD, 8, UI_Color_White, 14, 2, 1, (960 + width * 0.5)+5, y, "8m");

//	Line_Draw(&Line_1, "091", UI_Graph_Del, 9, UI_Color_White, 1, 960, 580, 960, 580);
//	Line_Draw(&Line_1, "091", UI_Graph_ADD, 9, UI_Color_White, 1, 960, 580, 960, 580);                //竖线

	while(1)
	{
                             //单位像素
	Line_Draw(&Line_1, "091", UI_Graph_ADD, 9, UI_Color_Purplish_red, 1, 960, 330, 960, 620);     
		Char_Draw(&Line_2, "092", UI_Graph_ADD, 8, UI_Color_Purplish_red,  1, 5,2, 900, 300,"3m");

//			Char_Draw(&Line_2, "092", UI_Graph_Del, 8, UI_Color_White, 14, 2, 1, (960 + width * 0.5) + 5, y, "4m");
//		UI_ReFresh(1, Line_1);
//		UI_ReFresh(1, Line_2);
		vTaskDelay(100);		
	}
}
*/






