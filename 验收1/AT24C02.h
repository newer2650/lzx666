#ifndef __AT24C02_H__
#define __AT24C02_H__

void AT24C02_WriteByte(unsigned char WordAddress,unsigned char Data);
unsigned char AT24C02_ReadByte(unsigned char WordAddress);
void AT24C02_WriteInt(unsigned char WordAddress,int num);
int AT24C02_ReadInt(unsigned char WordAddress);
void AT24C02_WriteFloat(unsigned char WordAddress,float num);
float AT24C02_ReadFloat(unsigned char WordAddress);

#endif