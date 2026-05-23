#include <REGX52.H>
#include <stdio.h>
#include "Delay.h"
#include "UART.h"
#include "XPT2046.h"

#define MAX_num 40
char putchar(char c)
{
	SBUF=c;
	while(!TI);
	TI=0;
	return c;
}

void main()
{
	unsigned char rx_buf[MAX_num];
	unsigned int adj,ntc,rg;
	UART_init();
	while(1)
	{
		adj=XPT2046_readAD(XPT2046_XP_8);
		ntc=XPT2046_readAD(XPT2046_YP_8);
		rg=XPT2046_readAD(XPT2046_VBAT_8);
		printf("%u,%u,%u\n",adj,ntc,rg);
		Delay(10);
	}
}

void UART_Routine() interrupt 4
{
	if(RI==1)
	{
		if()
	}
}