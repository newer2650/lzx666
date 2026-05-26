#include "anjian_control.h"

#ifndef __GONGNENG_SHOW_H__
#define __GONGNENG_SHOW_H__

#define P1_num  16			//按键P1有16个键
#define FIXED_SCALE 1000  	//用来放小数
typedef long fixed_t;     	//

extern xdata keystate P1key_state[P1_num];
extern xdata unsigned char P1key_tick[P1_num]; 
extern xdata unsigned char P1key_flag[P1_num];
extern unsigned char P1_now;
extern unsigned char key;

void P1_init(void);
unsigned char P1key_num(void);
unsigned char calculator_show(void);
void jisuan(const char* str);
#endif