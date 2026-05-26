#include "STC89C5xRC.h"
#include "oled.h"
#include <stdio.h>
#include "time.h"
#include "jiegouti.h"
#include "anjian_control.h"
#include "menushow.h"
#include "gongneng_show.h"

xdata unsigned char gongneng_flag;	//用来存储实现的第几个功能
xdata unsigned char gongneng;		//读取要实现第几个功能
xdata char str[30];					//用来存储计算器输入的东西
xdata unsigned char str_i; 			//
xdata unsigned char st;

code char* mainmenu[] = {"calculator", "draw app"};
xdata Menu main_Menu = {
    mainmenu,
    2,
    {NULL},
    NULL,
    0,
    &main_Menu.current_real
};

code char* function[] = {"quadratic function", "cubic function"};
xdata Menu select_function_Menu = {
    function,
    2,
    {NULL},
    NULL,
    0,
    &select_function_Menu.current_real
};

Menu* now_menu = &main_Menu;

xdata unsigned char last_str_hash;
xdata unsigned char last_str_i;

unsigned char str_hash(unsigned char* s, unsigned char len) {
    xdata unsigned char i;
    xdata unsigned char h = 0;
    for(i = 0; i < len && i < 30; i++) {
        h += s[i];
    }
    return h + len;
}

void main()
{
    gongneng_flag = 0;
    str_i = 0;
    last_str_i = 0;
    last_str_hash = 0;
    str[0] = '\0';
    
    main_Menu.next[1] = &select_function_Menu;
    select_function_Menu.back = &main_Menu;
    
    time_init();		//对于时钟进行初始化
    OLED_Init();		//对于oled初始化
    P3_init();			//对于P3按键进行初始化
    P1_init();			//对于P1进行初始化

    OLED_Clear();		//先清屏
    menushow(now_menu->items, now_menu->count, now_menu->current);		//先初始主菜单
    OLED_ShowString(0, 0, "->");	//初始箭头
    
    while(1)
    {
        P3_control();			//不断去检测P3的按键
        gongneng = P3_doing(&now_menu, gongneng_flag);	//边改变菜单并检测是否进入功能
		
        if(gongneng == calculator && gongneng_flag != calculator) {
            gongneng_flag=calculator;
            OLED_Clear();  
            OLED_ShowString(0, 0, "Input:");
            OLED_ShowString(0, 1, "                ");
            str_i = 0;
            str[0] = '\0';
            last_str_i = 0;
            last_str_hash = 0;
        }
        else if(gongneng == quadratic && gongneng_flag != quadratic) {
            gongneng_flag = quadratic;
            OLED_Clear();  
            OLED_ShowString(0, 0, "Quadratic Fun:");
        }
        else if(gongneng == cubic && gongneng_flag != cubic) {
            gongneng_flag = cubic;
            OLED_Clear();  
            OLED_ShowString(0, 0, "Cubic Fun:");
        }
        else if(gongneng == tuichu && gongneng_flag != 0) {
            gongneng_flag = 0;
            OLED_Clear(); 
            menushow(now_menu->items, now_menu->count, now_menu->current);
            OLED_ShowString(0, 0, "->");
            str_i = 0;
            str[0] = '\0';
        }

        if(gongneng_flag == calculator)
        {
            st=calculator_show();
            if(st != 0)
            {
                if(st == 'c')
                {
                    if(str_i > 0)
                    {
                        OLED_ShowString(0, 3, "            ");
                        jisuan(str);
                    }
                }
                else if(st == 'd' && str_i > 0)
                {
                    str_i--;
                    str[str_i] = '\0';
                    OLED_ShowString(0, 1, "                     ");
					OLED_ShowString(0, 2, "                     ");
                    OLED_ShowString(0, 1, (unsigned char*)str);
                }
                else if(st == '<' || st == '>')
                {
                    str_i = 0;
                    str[0] = '\0';
                    OLED_ShowString(0, 1, "                     ");
					OLED_ShowString(0, 2, "                     ");
                    OLED_ShowString(0, 3, "            ");
                }
                else if(str_i < 29) 
                {
                    str[str_i] = st;
                    str_i++;
                    str[str_i] = '\0';
  
                    OLED_ShowString(0, 1, "                     ");
					OLED_ShowString(0, 2, "                     ");
                    OLED_ShowString(0, 1, (unsigned char*)str);
                }
            }
        }
		else if(gongneng_flag==quadratic)
		{
			
		}
		
    }
}