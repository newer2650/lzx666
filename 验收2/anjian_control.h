#include "jiegouti.h"
#ifndef ___H__
#define ___H__

#define P3_num  4		//P3的按键数
#define calculator 1	//计算器的标志
#define quadratic 2		//二次函数的标志
#define cubic 3			//三次函数的标志
#define tuichu 10		//退出功能的标志
typedef enum{
	KEY_IDLE,        // 无按键
    KEY_PRESS_DEB,   // 按下消抖
    KEY_PRESSED,     // 确认按下
    KEY_RELEASE_DEB  // 松开消抖
}keystate;

extern xdata keystate key_state[P3_num];	//先进行全局变量的声明
extern xdata unsigned char key_tick[P3_num]; 
extern xdata unsigned char key_flag[P3_num];

unsigned char strcmp1(const char *a, const char *b);
void P3_control(void);
unsigned char P3_doing(Menu**menu_now1,unsigned char gongneng_flag);
void P3_init();

#endif
