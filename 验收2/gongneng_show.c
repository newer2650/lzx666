#include "STC89C5xRC.h"
#include "gongneng_show.h"
#include "time.h"
#include "anjian_control.h"
#include <stdio.h>
#include <string.h>
#include "oled.h"
#include <intrins.h>

xdata keystate P1key_state[P1_num];
xdata unsigned char P1key_tick[P1_num]; 
xdata unsigned char P1key_flag[P1_num];
unsigned char P1_now;
unsigned char key;

void P1_init(void)//初始化P1按键的各项
{
    xdata unsigned char i;
    for(i=0;i<P1_num;i++)
    {
        P1key_state[i]=KEY_IDLE;
        P1key_tick[i]=0;
        P1key_flag[i]=0;
    }
}

unsigned char P1key_num(void)
{
    static unsigned char step = 0;
    static unsigned long time = 0;
    static unsigned char row = 0;
	
    switch(step)
    {
        case 0:
            P1=0x0f;
            time=sys_ms;
            step=1;
            break;
        case 1:
            if(sys_ms - time>=20)
            {
				P1_now=P1;
                switch(P1_now)
                {
                    case 0x07:row = 1; break;
                    case 0x0b:row = 2; break;
                    case 0x0d:row = 3; break;
                    case 0x0e:row = 4; break;
                    default: row = 0; break;
                }
                if(row)
                {
                    P1=0xf0;
                    time=sys_ms;
                    step=2;
                }
                else
                {
                    step = 0;
                }
            }
            break;
        case 2:
			P1_now=P1;
			switch(P1_now)
			{
				case 0x70: key = row; break;
				case 0xb0: key = row + 4; break;
				case 0xd0: key = row + 8; break;
				case 0xe0: key = row + 12; break;
				default: key = 0; break;
			}
			step = 0;
			return key;
            break;
    }
    return 0;
}

unsigned char calculator_show(void)
{
    xdata unsigned char key_num;
    xdata unsigned char i;
    code char zifu[] = {'1','2','3','4','5','6','7','8','9','0','.',
    '(',')','+','-','*','/','<','>','d','c'};
//我用前5个按键的短按和长按来代表十个数字，后面的就按顺序了
    key_num = P1key_num();	//检测按键
	for(i=0;i<P1_num;i++)
	{
		if(key_num!=0&&key_num-1==i)		//上面的函数只有出现了不为0的情况才会继续检测
		{
			switch(P1key_state[key_num-1])	//判断状态
			{
				case KEY_IDLE:
					P1key_tick[key_num-1] = sys_ms;
					P1key_state[key_num-1] = KEY_PRESS_DEB;
					break;
				case KEY_PRESS_DEB:
					if(sys_ms - P1key_tick[key_num-1]>=20)
					{
						P1key_state[key_num-1]=KEY_PRESSED;
						P1key_tick[key_num-1] = sys_ms;
					}
					break;
				case KEY_PRESSED:
					if(P1key_num()==0)
					{
						if(sys_ms-P1key_tick[i] >= 1000)
							P1key_flag[i] = 2;
						else if(sys_ms - P1key_tick[i] >= 20)
							P1key_flag[i] = 1;
						P1key_state[i] = KEY_RELEASE_DEB;
						P1key_tick[i] = sys_ms;
					}
					break;
				case KEY_RELEASE_DEB:
					if(sys_ms - P1key_tick[key_num-1] >= 20)
					{
						P1key_state[key_num-1] = KEY_IDLE;
					}
					break;
			}
		}
    }
    for(i = 0; i < P1_num; i++)	//再循环flag来找按下了什么健
    {
        if(P1key_flag[i] != 0)
        {
            if(i <= 4)						//是否为前5个按键
            {
                if(P1key_flag[i] == 1)		//判断短按
                {
                    P1key_flag[i] = 0;
                    return zifu[i];
                }
                else if(P1key_flag[i] == 2)	//判断长按
                {
                    P1key_flag[i] = 0;
                    return zifu[i+5];
                }
            }
            else							//其余都是+5来进行
            {
                P1key_flag[i] = 0;
                return zifu[i+5];
            }
        }
    }
    return 0;
}

unsigned char get_priority_fixed(char op) {		//符号的优先级，越低级别越低
    if(op == '+' || op == '-') return 1;		//加减的级别为1
    if(op == '*' || op == '/') return 2;
    return 0;
}

fixed_t apply_op_fixed(fixed_t a, fixed_t b, char op) {	//计算一次的运算
    if(op == '+') return a + b;
    if(op == '-') return a - b;
    if(op == '*') return (a * b) / FIXED_SCALE;
    if(op == '/') {
        if(b == 0) return 0;
        return (a * FIXED_SCALE) / b;
    }
    return 0;
}


fixed_t parse_fixed(const char* str, unsigned char* error) {
    xdata fixed_t result = 0;					//存放整数部分
    xdata fixed_t decimal = 0;					//存放小数部分
    xdata unsigned char i = 0;					//数组的下标
    xdata unsigned char is_negative = 0;		//负数的标志位
    xdata unsigned char is_decimal = 0;			//是否检测到小数点
    xdata unsigned char decimal_digits = 0;		//存放小数有几位
    xdata unsigned char decimal_divisor = 1;	//要除以多少
    
    if(str[0] == '-') {
        is_negative = 1;
        i = 1;
    }
    
    while(str[i]!='\0') {
        if(str[i] >= '0' && str[i] <= '9') {
            if(!is_decimal) {
                result = result * 10 + (str[i] - '0');
            } else {
                decimal = decimal * 10 + (str[i] - '0');
                decimal_digits++;
                decimal_divisor *= 10;
            }
        } 
		else if(str[i] == '.') {
            is_decimal = 1;
        } 
		else {
            *error = 1;
            return 0;
        }
        i++;
    }
    
    result=result*FIXED_SCALE;	//精度，防止小数太多爆仓
    if(decimal_digits > 0) {
        while(decimal_digits < 3) {
            decimal *= 10;
            decimal_digits++;
        }
        if(decimal_digits > 3) {
            decimal /= (decimal_divisor / 1000);
        }
        result += decimal;
    }
    return is_negative ? -result : result;
}


void fixed_to_str(fixed_t num, char* output) {	//修正输出结果的函数
    xdata unsigned char is_negative;			//负数标志位
    xdata unsigned long abs_num;				//加绝对值
    xdata unsigned long integer_part;			//整数部分
    xdata unsigned long fraction_part;			//小数部分					
    xdata unsigned char j;
    xdata unsigned char idx;					//output的下标
    xdata unsigned char temp[12];				//暂时存放数字
    xdata unsigned char d0, d1, d2;
    
    is_negative = 0;
    idx = 0;
    
    if(num < 0) {
        is_negative = 1;
        num = -num;
    }
    
    abs_num = (unsigned long)num;
    integer_part = abs_num / FIXED_SCALE;
    fraction_part = abs_num % FIXED_SCALE;
    
    if(is_negative) {		//是否为负数
        output[idx++]='-';	
    }
    
    if(integer_part == 0) {	//整数位是否为0
        output[idx++]='0';
    } 
	else {
        j = 0;				//先存放各位的数
        while(integer_part > 0) {
            temp[j++] = '0' + (integer_part % 10);
            integer_part/=10;
        }
        while(j>0){			//倒叙输出
            output[idx++]=temp[--j];
        }
    }
    
    if(fraction_part != 0) {	//输出小数部分
        output[idx++] = '.';
        
        d0 = fraction_part / 100;	//精度为1000就不用循环了
        d1 = (fraction_part % 100) / 10;
        d2 = fraction_part % 10;
        
        output[idx++] = '0' + d0;	
        
        if(d1 != 0 || d2 != 0) {
            output[idx++] = '0' + d1;
            if(d2 != 0) {
                output[idx++] = '0' + d2;
            }
        }
    }
    output[idx] = '\0';
}

fixed_t calculate_fixed(const char* expr, unsigned char* error) {
    xdata fixed_t num_stack[15];	//存放数的栈
    xdata char op_stack[15];		//存放符号的栈
    xdata unsigned char num_top;	//数字栈顶
    xdata unsigned char op_top;		//符号栈顶
    xdata unsigned char i;
    xdata char c;					//存放现在遇到的字符
    xdata char top_op;				//存放符号的优先级
    xdata unsigned char top_pri;	
    xdata unsigned char cur_pri;
    xdata fixed_t val;
    xdata fixed_t a,b;
    xdata char op;
    xdata char num_str[12];
    xdata unsigned char j;
    
    num_top = 0;
    op_top = 0;
    i = 0;
    *error = 0;
    
    while(expr[i]!='\0'&&expr[i]!='\n'&&num_top<15&&op_top<15) {
        c = expr[i];
        
        if(c == ' ') {
            i++;
            continue;
        }
        
        if((c >= '0' && c <= '9') || c == '.') {		//检测到数字
            j = 0;
            while(((c >= '0' && c <= '9') || c == '.') && expr[i] != '\0' && j < 11) {
                num_str[j++] = c;
                i++;
                c = expr[i];
            }
            num_str[j]='\0';
            
            num_stack[num_top++]=parse_fixed(num_str,error);	//存放数入栈
            if(*error) return 0;
            continue;
        }
        

        if(c == '(') {		//检测到左括号
            op_stack[op_top++] = c;
            i++;
            continue;
        }
        
        if(c == ')') {		//检测到右括号
            while(op_top > 0 && op_stack[op_top-1] != '(') {	//一直取出站内符号直到遇到左括号
                if(num_top < 2) { *error = 1; return 0; }		//如果数字栈内根本没有两个数字
                b = num_stack[--num_top];
                a = num_stack[--num_top];
                op = op_stack[--op_top];
                num_stack[num_top++] = apply_op_fixed(a, b, op);//取出两个数字和一个符号进行计算
            }
            if(op_top > 0) op_top--;	//取出左括号
            i++;
            continue;
        }
        

        if(c == '+' || c == '-' || c == '*' || c == '/') {	//检测到符号
            if(c == '-' && (i == 0 || expr[i-1] == '(')) {	//两种情况开始的负数或加括号的负数
                i++;
                c=expr[i];
                j=0;
                while(((c >= '0' && c <= '9') || c == '.') && expr[i] != '\0' && j < 11) {
                    num_str[j++] = c;
                    i++;
                    c = expr[i];
                }
                num_str[j] = '\0';
                val=parse_fixed(num_str, error);//计算数字
                if(*error) return 0;
                num_stack[num_top++] = -val;	//存放负数
                continue;
            }
            
            while(op_top > 0 && op_stack[op_top-1] != '(') {
                top_op = op_stack[op_top-1];
                top_pri = get_priority_fixed(top_op);	//栈顶符号的优先级
                cur_pri = get_priority_fixed(c);		//检测到的符号优先级
                
                if(top_pri >= cur_pri) {				//栈顶优先级高进行计算
                    if(num_top < 2) { *error = 1; return 0; }
                    b = num_stack[--num_top];
                    a = num_stack[--num_top];
                    op = op_stack[--op_top];
                    num_stack[num_top++] = apply_op_fixed(a, b, op);
                } else {
                    break;
                }
            }
            op_stack[op_top++] = c;
            i++;
            continue;
        }
        
        *error = 1;
        return 0;
    }
    
    while(op_top>0) {		//计算剩下的
        if(op_stack[op_top-1] == '(') { *error = 1; return 0; }
        if(num_top < 2) { *error = 1; return 0; }
        b = num_stack[--num_top];
        a = num_stack[--num_top];
        op = op_stack[--op_top];
        num_stack[num_top++] = apply_op_fixed(a, b, op);
    }
    
    if(num_top != 1) { *error = 1; return 0; }
    return num_stack[0];
}

void jisuan(const char* str) {
    xdata unsigned char error;
    xdata fixed_t result;
    xdata char result_str[16];
    
    error = 0;

    OLED_ShowString(0,3,"                     ");
    
    if(strlen(str)>30) {
        OLED_ShowString(0, 3, "Too long!       ");
        return;
    }
    result = calculate_fixed(str, &error);
    if(error) {
        OLED_ShowString(0, 3, "ERROR!          ");
    } else {
        fixed_to_str(result, result_str);
        OLED_ShowString(0, 3, "=");
        OLED_ShowString(12, 3,(unsigned char*)result_str);
    }
}