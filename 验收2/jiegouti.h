#ifndef __JIEGOUTI_H__
#define __JIEGOUTI_H__

typedef struct Menu Menu;
struct Menu{
	char**items; 				//菜单的名称
	unsigned char count;		//菜单项数
	Menu*next[6];				//子树
	Menu*back;					//父结点
	unsigned char current_real;	//当前指向
	unsigned char *current;		//指向上面的指针
};

#endif