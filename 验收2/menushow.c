#include "STC89C5xRC.h"
#include "oled.h"
#include "menushow.h"
void menushow(char**st1,unsigned char count,unsigned char*current)//查看箭头对应的地方来显示菜单
{
	unsigned char page;
	unsigned char menushow_i;
	page=*current/8;
	for(menushow_i=0;menushow_i<8;menushow_i++)
	{
		if(page*8+menushow_i>=count){break;}
		OLED_ShowString(16,menushow_i,st1[page*8+menushow_i]);
	}
}
