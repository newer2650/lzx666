#include "oled.h"
#include "STC89C5xRC.h"
#include "delay.h"
#include "P3.h"
#include "storage.h"


int state=0;
int *a;
int a1=0;
int counter_num;
char an;

void main()
{
    a=&a1;
//	OLED_Init();
	storage_init();
	P3_control(3,state,a);//³õÊ¼
	while(1)
	{
		if(P31==0||P30==0)
		{
			delay(20);
			if(P31==0){an=1;}
			else{an=0;}
			while(P31==0||P30==0)
			{
				counter_num=100;
				P3_control(an,state,a);
				while((P31==0||P30==0)&&counter_num>0)
				{
					delay(1);
					counter_num--;
				}
			}
			delay(20);
		}
		else if(P32==0||P33==0)
		{
			if(P32==0){an=2;state=1;}
			else{an=3;state=0;}
			delay(20);
			while(P32==0||P33==0);
			delay(20);
			P3_control(an,state,a);
		}
	}
}



