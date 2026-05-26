#include "STC89C5xRC.h"
#include "delay.h"
#include "oled.h"
#include "menushow.h"
//key代表按键
//state代表是否进入子菜单
//a表示在第几行
int page=0;
void P3_control(u8 key,u8 state,int*a)
{
	OLED_Clear();
	if(key==1&&state==0)//主菜单的翻页（向下）
	{
		if(*a+1==4)
		{
			page=(page+1)%pagecount;
			*a=0;
		}
		else{*a+=1;}
		OLED_ShowString(0,(*a)*2,"->");
		menushow(a,page,state,1);
	}
	
	
	else if(key==0&&state==0)//主菜单的翻页（向上）
	{
		if((*a+3)%4==3)
		{
			page=(page+2)%pagecount;
			*a=(*a+3)%4;
		}
		else{*a=(*a+3)%4;}
		OLED_ShowString(0,(*a)*2,"->");
		menushow(a,page,state,0);
	}
	
	//改变子菜单的值（加上step）
	else if(key==1&&state==1)
	{
		menushow(a,page,state,1);
	}
	
	//改变子菜单的值（减下step）
	else if(key==0&&state==1)
	{
		menushow(a,page,state,0);
	}
	
	//(进入子菜单)
	else if(key==2)
	{
		menushow(a,page,state,2);
	}
	
	//(退出子菜单)
	else if(key==3)
	{
		OLED_ShowString(0,(*a)*2,"->");
		menushow(a,page,state,3);
	}
	
	
}
