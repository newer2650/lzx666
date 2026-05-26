#include "AT24C02.h"
#include "menushow.h"
#include "delay.h"
typedef struct 		//菜单项的结构体
{
	int number_int[4];
	float number_float[4];
	
}menu_ce;

xdata menu_ce stu3[4]={
	{
		1,0,100,0, 
		0,0.1,0,3.2
	},
	{
		0,0,0,0,
		0,0,0,0
	},
	{
		0,0,0,0,
		0,0,0,0
	},
	{
		0,0,0,0,
		0,0,0,0
	}
};
int x,y;
menu_ce *st;
void storage_init(void)
{
	st=stu3;
	for(x=0;x<pagecount;x++)
	{
		for(y=0;y<4;y++)
		{
			AT24C02_WriteInt(x*32+y*4,st[x].number_int[y]);
			AT24C02_WriteFloat(x*32+16+y*4,st[x].number_float[y]);
		}
	}
	
}