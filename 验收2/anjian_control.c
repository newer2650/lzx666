#include "STC89C5xRC.h"
#include "menushow.h"
#include "jiegouti.h"
#include "time.h"
#include "anjian_control.h"
#include "oled.h"
#include <stdio.h>

xdata keystate key_state[P3_num];       
xdata unsigned char key_tick[P3_num];   
xdata unsigned char key_flag[P3_num];

unsigned char strcmp1(const char *a, const char *b) 
{
	while (*a && *b && *a == *b) 
	{
		a++;
		b++;
	}
    return (*a == *b);
}

void P3_init()	//先将P3的状态机初始化
{
	xdata unsigned char i;
	for(i=0;i<P3_num;i++)
	{
		key_state[i]=KEY_IDLE;	//初始化为空闲状态
		key_tick[i]=0;			//初始化各按键的时间
		key_flag[i]=0;			//初始化按键的状态 0代表没按下，1代表按下了
	}
}
void P3_control(void)
{
	xdata unsigned char i;
	xdata unsigned char key_pin;
	for(i=0;i<P3_num;i++)
	{
		switch(i)	//通过循环不断去扫描各按键状态
		{
			case 0:key_pin=P3_0;break;
			case 1:key_pin=P3_1;break;
			case 2:key_pin=P3_2;break;
			case 3:key_pin=P3_3;break;
		}
		switch(key_state[i])
		{
			case KEY_IDLE:
				if(key_pin==0)
				{
					key_tick[i]=sys_ms;			//记录时间
					key_state[i]=KEY_PRESS_DEB;	//改变状态到按下消抖
				}
				break;
			case KEY_PRESS_DEB:
				if(sys_ms-key_tick[i]>=20)		//判断时间是否大于20ms
				{
					key_state[i]=KEY_PRESSED;	//改变状态到检测松开手
				}
				break;
			case KEY_PRESSED:
				if(key_pin==1)
				{
					key_tick[i]=sys_ms;			//记录时间
					key_state[i]=KEY_RELEASE_DEB;//改变状态到松开消抖
				}
				break;
			case KEY_RELEASE_DEB:
				if(sys_ms-key_tick[i]>=20)		//判断时间
				{
					key_state[i]=KEY_IDLE;		//回到初始状态
					key_flag[i]=1;				//改变标志位，代表按下按键了
				}
				break;
		}
	}	
}

unsigned char P3_doing(Menu**menu_now1,unsigned char gongneng_flag)
{
	Menu*menu_now=*menu_now1;					//读取我的结构体
	if(key_flag[0]&&gongneng_flag==0)								//下移我的箭头
	{
		key_flag[0]=0;
		OLED_ShowString(0,*(menu_now->current)%8,"  ");	//先擦除现有的->
		if(*(menu_now->current)%8==7||*(menu_now->current)==menu_now->count-1)//要翻页了达到最大限度
		{
			OLED_Clear();		//先清屏
			*(menu_now->current)=(*(menu_now->current)+1)%menu_now->count;	//更新箭头的位置
			menushow(menu_now->items,menu_now->count,menu_now->current);	//在更新菜单
		}
		else
		{
			*(menu_now->current)+=1;//正常+1
		}
		OLED_ShowString(0,*(menu_now->current)%8,"->");	//更新箭头
	}
	if(key_flag[1]&&gongneng_flag==0)								//上移我的箭头
	{
		key_flag[1]=0;							
		OLED_ShowString(0,*(menu_now->current)%8,"  ");			//先擦除现有的->
		if(*(menu_now->current)%8==0||*(menu_now->current)==0)	//要翻页了达到最大限度
		{
			OLED_Clear();		//先清屏
			*(menu_now->current)=(*(menu_now->current)-1+menu_now->count)%menu_now->count;	//更新箭头的位置
			menushow(menu_now->items,menu_now->count,menu_now->current);					//在更新菜单
		}
		else
		{
			*(menu_now->current)-=1;//正常-1
		}
		OLED_ShowString(0,*(menu_now->current)%8,"->");
	}
	if(key_flag[2])			//进入子菜单
	{
		key_flag[2]=0;		
		if(menu_now->next[*(menu_now->current)]!=NULL)	//如果对应的子节点存在
		{
			OLED_Clear();
			*menu_now1=menu_now->next[*(menu_now->current)];//对应的地址改变
			menu_now=*menu_now1;							//更新运行的地址
			OLED_ShowString(0,*(menu_now->current)%8,"->");	//进入子菜单更新箭头位置
			menushow(menu_now->items,menu_now->count,menu_now->current);//显示菜单
		}
		else if(gongneng_flag==0)//还有一种情况，我进入的是实现功能，查看对应的菜单名，返回对应的功能
		{
			if(strcmp1(menu_now->items[*(menu_now->current)],"calculator")){return calculator;}
			if(strcmp1(menu_now->items[*(menu_now->current)],"quadratic function")){return quadratic;}
			if(strcmp1(menu_now->items[*(menu_now->current)],"cubic function")){return cubic;}
		}
	}
	if(key_flag[3])
	{
		key_flag[3]=0;
		if(menu_now->back!=NULL)//父母节点不为0
		{
			OLED_Clear();
			*(menu_now->current)=0;
			*menu_now1=menu_now->back;
			menu_now=*menu_now1;
			OLED_ShowString(0,*(menu_now->current)%8,"->");
			menushow(menu_now->items,menu_now->count,menu_now->current);
		}
		else if(gongneng_flag!=0)//如果已经进入功能函数，需要回到菜单
		{
			OLED_Clear();
			OLED_ShowString(0,*(menu_now->current)%8,"->");
			menushow(menu_now->items,menu_now->count,menu_now->current);
			return tuichu;		//推出的标志位
		}
	}
	return 0;	//正常的菜单不需要返回值，只是要实现功能而添加的
}

