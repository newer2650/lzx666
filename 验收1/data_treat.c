#include "oled.h"
double kskbl;
void dataint(int num)
{
	OLED_ShowString(20,2,"data");
	if(num>=0) 			//ÏÔÊ¾¸ºÊý
	{OLED_ShowNum(60,2,num,4,16);}
	else
	{
		OLED_ShowString(53,2,"-");
		OLED_ShowNum(60,2,-num,4,16);
	}
}

void datadec(float num)
{
	OLED_ShowString(20,2,"data");
	if(num>=0)
	{
		OLED_ShowNum(60,2,(int)num,4,16);
		OLED_ShowChar(92,2,'.');
		OLED_ShowNum(96,2,(int)((num-(int)num)*10),1,16);
	}
	else
	{
		OLED_ShowString(53,2,"-");
		kskbl=-num;
		OLED_ShowNum(60,2,(int)kskbl,4,16);
		OLED_ShowChar(92,2,'.');
		OLED_ShowNum(96,2,(int)((kskbl-(int)kskbl)*10),1,16);
	}
}