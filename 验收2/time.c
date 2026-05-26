#include "STC89C5xRC.h"
#include "time.h"
unsigned long sys_ms=0;

//初始化时钟
void time_init(){
	TMOD=TMOD|0x01;
	TH0=0xFC;
	TL0=0x67;
	ET0=1;
	EA=1;
	TR0=1;
}
//中断函数,sys_ms来记录时间
void Timer0_ISR(void) interrupt 1
{
	TH0=0xFC;
	TL0=0x67;
	sys_ms++;
}