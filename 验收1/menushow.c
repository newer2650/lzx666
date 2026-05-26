#include "STC89C5xRC.h"
#include "delay.h"
#include "oled.h"
#include  <string.h>
#include "data_treat.h"
#include "AT24C02.h"


#define step AT24C02_ReadInt(0)//定义step的位置
#define stepdec AT24C02_ReadFloat(20)

typedef struct //菜单项的结构体
{
	unsigned char name[4][10];
	char data_type[4];
}menu;

code menu stu1[4]= {
    {
        "step","stepdec","int32","test",
        0,		1,		0,		1
    },
	{
        "float32","menu2","menu3","menu4",
        0,0,0,0
    },
    {
        "test1","test2","test3","test4",
        0,0,0,0
    },
	{
        "page1","page2","page3","page4",
        0,0,0,0
    }
};
//a代表的是箭头所指行位置
//page代表的是菜单的当前页码
//state代表是主菜单还是子菜单
//key代表的是按下了什么按键

void menushow(int*a,int page,int state,int key)
{
	int i;        //for循环的i
	menu *stu;
	
	
	stu=stu1;
	if(state==0)//主菜单
	{
		for(i=0;i<4;i++)		//通过for循环显示这一页的菜单项
		{
			OLED_ShowString(20,(i)*2,stu[page].name[i]);
		}
	}
	else if(state==1&&key==2)    //进入子菜单
	{
		OLED_ShowString(20,0,stu[page].name[*a]);
		if(stu[page].data_type[*a]==0)   
		{
			dataint(AT24C02_ReadInt(page*32+(*a)*4));
			OLED_ShowString(20,4,"type:int");
		}
		else
		{
			datadec(AT24C02_ReadFloat(page*32+16+(*a)*4));
			OLED_ShowString(20,4,"type:float");
		}
	}
	
	else if(state==1&&(key==0||key==1))				//通过P31和P30来改变值的大小
	{
		if(strcmp(stu[page].name[*a],"step")==0)	//这是步进值的改变
		{
			if(key==0){AT24C02_WriteInt(page*32+(*a)*4,AT24C02_ReadInt(page*32+(*a)*4)-1);}
			else if(key==1){AT24C02_WriteInt(page*32+(*a)*4,AT24C02_ReadInt(page*32+(*a)*4)+1);}
		}
		else if(strcmp(stu[page].name[*a],"stepdec")==0)
		{
			if(key==0){AT24C02_WriteFloat(page*32+16+(*a)*4,AT24C02_ReadFloat(page*32+16+(*a)*4)-0.1);}
			else if(key==1){AT24C02_WriteFloat(page*32+16+(*a)*4,AT24C02_ReadFloat(page*32+16+(*a)*4)+0.1);}
		}
		
		else if(stu[page].data_type[*a]==0)			//其他菜单项通过step改变值
		{
			if(key==0){AT24C02_WriteInt(page*32+(*a)*4,AT24C02_ReadInt(page*32+(*a)*4)-step);}
			else if(key==1){AT24C02_WriteInt(page*32+(*a)*4,AT24C02_ReadInt(page*32+(*a)*4)+step);}
		}
		else if(stu[page].data_type[*a]==1)
		{
			if(key==0){AT24C02_WriteFloat(page*32+16+(*a)*4,AT24C02_ReadFloat(page*32+16+(*a)*4)-stepdec);}
			else if(key==1){AT24C02_WriteFloat(page*32+16+(*a)*4,AT24C02_ReadFloat(page*32+16+(*a)*4)+stepdec);}
		}
		
		OLED_ShowString(20,0,stu[page].name[*a]);
		if(stu[page].data_type[*a]==0)   
		{
			dataint(AT24C02_ReadInt(page*32+(*a)*4));
			OLED_ShowString(20,4,"type:int");
		}
		else
		{
			datadec(AT24C02_ReadFloat(page*32+16+(*a)*4));
			OLED_ShowString(20,4,"type:float");
		}
	}
	
}