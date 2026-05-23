#include <REGX52.H>
//一毫米模板
void Timer0Init(void)		//100微秒@11.0592MHz
{
	TMOD &= 0xF0;			//设置定时器模式
	TMOD |= 0x01; 			//设置定时器模式
	TL0 = 0xCD;				//设置定时初始值
	TH0 = 0xD4;				//设置定时初始值
	TF0 = 0;				//清除TF0标志
	TR0 = 1;				//定时器0开始计时
	ET0=1; 
}

//1秒
/*
void Timer0_Routine() interrupt 1
{
	static unsigned int t0count=0;
	t0count++;
	TL0 = 0x66;				//设置定时初始值
	TH0 = 0xFC;
	if(t0count==1000)
	{
		t0count=0;
		P2_0=~P2_0;
	}
	
}

*/