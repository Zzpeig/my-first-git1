#ifndef _RECORD_H
#define _RECORD_H

#include "E2PROM.h"






class record
{
	
u16 m_reCount;//当前记录数
u16 m_reCurrMax;//当前最大记录数

u16 m_BaseAddr;//记录起始地址
u16 m_MaxLen;//最大记录长度
u8  m_reLenth;
	
public:
	

record(){};
~record(){};
void Init(u16 BaseAddr,u8 reLenth,u16 MaxLen);
void savedata(u8 *pbuf);
u8 getdata(u16* order,u8 *pddatabuf);
void clrdata(void);

	
	
	
	
	
};



#endif











