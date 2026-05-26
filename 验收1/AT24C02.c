#include "STC89C5xRC.h"
#include "I2C.h"
#include "delay.h"

#define AT24C02_ADDRESS 0xA0
void AT24C02_WriteByte(unsigned char WordAddress,unsigned char Data)
{	
	I2C_Start();
	I2C_SendByte(AT24C02_ADDRESS);
	I2C_ReceiveAck();
	I2C_SendByte(WordAddress);
	I2C_ReceiveAck();
	I2C_SendByte(Data);
	I2C_ReceiveAck();
	I2C_Stop();
}

unsigned char AT24C02_ReadByte(unsigned char WordAddress)
{
	unsigned char Data;
	I2C_Start();
	I2C_SendByte(AT24C02_ADDRESS);
	I2C_ReceiveAck();
	I2C_SendByte(WordAddress);
	I2C_ReceiveAck();
	I2C_Start();
	I2C_SendByte(AT24C02_ADDRESS|0x01);
	I2C_ReceiveAck();
	Data=I2C_ReceiveByte();
	I2C_SendAck(1);
	I2C_Stop();
	return Data;
}

void AT24C02_WriteInt(unsigned char WordAddress,int num)
{
	unsigned char *p=(unsigned char*)&num;
	AT24C02_WriteByte(WordAddress,p[0]);
	delay(5);
	AT24C02_WriteByte(WordAddress+1,p[1]);
	delay(5);
}

int AT24C02_ReadInt(unsigned char WordAddress)
{
	int num;
	unsigned char *p=(unsigned char*)&num;
	p[0]=AT24C02_ReadByte(WordAddress);
	p[1]=AT24C02_ReadByte(WordAddress+1);
	return num;
}

void AT24C02_WriteFloat(unsigned char WordAddress,float num)
{
	unsigned char *p=(unsigned char*)&num;
	AT24C02_WriteByte(WordAddress,p[0]);
	delay(5);
	AT24C02_WriteByte(WordAddress+1,p[1]);
	delay(5);
	AT24C02_WriteByte(WordAddress+2,p[2]);
	delay(5);
	AT24C02_WriteByte(WordAddress+3,p[3]);
	delay(5);
}

float AT24C02_ReadFloat(unsigned char WordAddress)
{
	float num;
	unsigned char *p=(unsigned char*)&num;
	p[0]=AT24C02_ReadByte(WordAddress);
	p[1]=AT24C02_ReadByte(WordAddress+1);
	p[2]=AT24C02_ReadByte(WordAddress+2);
	p[3]=AT24C02_ReadByte(WordAddress+3);
	return num;
}