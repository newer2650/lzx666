#include <intrins.h>
void Delay(unsigned int xms)	//@11.0592MHz
{
	while(xms-->0)
	{
		unsigned char data i, j;

		_nop_();
		i = 2;
		j = 199;
		do
		{
			while (--j);
		} while (--i);
	}
}


