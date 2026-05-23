#include <REGX52.H>
#include <stdio.h>
#include "Delay.h"
#include "UART.h"
#include "XPT2046.h"
#include "string.h"
#include "Timer0.h"

#define MAX_num 40
#define num    	3

sbit OUTPUT=P1^0;

unsigned char rx_u;				//SBUF存放
unsigned char rx_buf[MAX_num];	//数组读取
unsigned char rx_dex;			//队列尾
unsigned char rx_flag;			//队列是否读取完标志
xdata unsigned char name[num][10];	//名字的存放
xdata unsigned int name_z[num];		//存放数值
unsigned char i;				//循环
unsigned char cd;				//队列长度
unsigned char cd_flag;			//name和数值分开标志
unsigned int k;				//数值存放

char putchar(char c)
{
	SBUF=c;
	while(!TI);
	TI=0;
	return c;
}

void main()
{
	unsigned int adj,ntc,rg,fangbo;
	strcpy(name[0],"value");
	name_z[0]=100;
	strcpy(name[1],"zhouqi");
	name_z[1]=100;
	strcpy(name[2],"zhanbi");
	name_z[2]=40;
	cd_flag=0;rx_flag=0;k=0;
	UART_Init();
	Timer0Init();
	while(1)
	{
		adj=XPT2046_readAD(XPT2046_XP_8);
		ntc=XPT2046_readAD(XPT2046_YP_8);
		rg=XPT2046_readAD(XPT2046_VBAT_8);
		fangbo=XPT2046_readAD(XPT2046_AUX_8);
		if(rx_flag)
		{
			rx_flag=0;
			cd=strlen(rx_buf);
			for(i=0;i<cd;i++)
			{
				if(rx_buf[i]=='=')
				{rx_buf[i]='\0';cd_flag=1;}
				else if(cd_flag)
				{
					k=rx_buf[i]-'0'+k*10;
				}
			}
			cd_flag=0;
			for(i=0;i<num;i++)
			{
				if(strcmp(rx_buf,name[i])==0)
				{
					name_z[i]=k;
					k=0;
				}
			}
		}
		printf("%u,%u,%u,%u,%u,%u,%u\n",adj,ntc,rg,fangbo,name_z[0],name_z[1],name_z[2]);
		Delay(10);
	}
}

void UART_Routine() interrupt 4
{
	if(RI==1)
	{
		rx_u=SBUF;
		RI=0;
		if(rx_u=='\n')
		{
			rx_buf[rx_dex]='\0';
			rx_dex=0;
			rx_flag=1;
		}
		else
		{
			rx_buf[rx_dex++]=rx_u;
		}
	}
}

void Timer0_Isr() interrupt 1
{
	static unsigned int a=0;
	a++;
	TL0 = 0xCD;
	TH0 = 0xD4;
	if(name_z[1]>a)
	{
		if(name_z[1]*name_z[2]/100.0>a){OUTPUT=1;}
		else{OUTPUT=0;}
	}
	else{a=0;}
}
