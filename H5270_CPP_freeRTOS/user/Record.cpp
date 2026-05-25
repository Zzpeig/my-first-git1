#include "Record.h"
//



void record::Init(u16 BaseAddr,u8 reLenth,u16 MaxLen)
{
	m_reCount=0;//当前记录数
  m_reCurrMax=0;//当前最大记录数

	m_BaseAddr=BaseAddr;//记录起始地址
	m_MaxLen=MaxLen;//最大记录长度
	m_reLenth=reLenth;//单记录长度
	u16 flag;
	 gEprom.ReadString(m_BaseAddr,(u8 *)&flag,2);
	  if(flag==0xA5A5)//若有记录标志
		{
			 gEprom.ReadString(m_BaseAddr+2,(u8 *)&m_reCount,4);//读取存储记录数（包括当前记录，及最大记录数）
		}
}

void record:: savedata(u8 *pbuf)
{
	u16 flag=0;
	    gEprom.ReadString(m_BaseAddr,(u8 *)&flag,2);
	   
	    	if(flag!=0xA5A5)
										{   flag=0xA5A5;
												 gEprom.WriteString(m_BaseAddr,(u8 *)&flag,2);//作第一次记录标记
										}
										else
										{
												  gEprom.ReadString(m_BaseAddr+2,(u8 *)&m_reCount,4);//非第一次记录，读取存储记录数
										}
	
	                 gEprom.WriteString(m_BaseAddr+6+m_reLenth*m_reCount,(u8 *)pbuf,m_reLenth);//写入记录
										
	                                     m_reCount++;
	                                 if(m_reCount==m_MaxLen) m_reCount=0;//计数达最大最，复位计数
										               if(m_reCurrMax<m_MaxLen) m_reCurrMax++;//当总数未到最大时进行，累加
										
										 gEprom.WriteString(m_BaseAddr+2,(u8 *)&m_reCount,4);   //写入计数值            
	
	
}

u8 record::getdata(u16* order,u8 *pddatabuf)
{
	 s16 getaddr;
	 u16 flag=0;
	         if(* order==0) * order=1;
	         if(* order>m_reCurrMax) * order=m_reCurrMax;//访问内容不能超过当前最大长度
	         * (order+1)=m_reCurrMax;//显示当前最大长度
	
	         gEprom.ReadString(m_BaseAddr,(u8 *)&flag,2);
	           if(flag!=0xA5A5) return 0;//读取数据失败
	      
	         getaddr=m_reCount- (*order);
	
	         if(getaddr<0)
					 {
						  if(m_reCurrMax<m_MaxLen)//访问数据位置达最大值
							{
								   getaddr=0;
								  (*order)=m_reCount;
							}
							else if(m_reCurrMax==m_MaxLen)//计数达最大记录数
							{
								 
								getaddr=getaddr+m_MaxLen;
							}
							else if(m_reCurrMax>m_MaxLen)//此情况，不存在
							{
								getaddr=0;
								(*order)=m_reCount;
							}
					 }
						 
	
	          gEprom.ReadString(m_BaseAddr+6+m_reLenth*getaddr,(u8 *)pddatabuf,m_reLenth);//从E2PROM中读取数据
	
	            return 1;// 读取数据成功
	
}



void record::clrdata(void)
{
	  m_reCount=0;//当前记录数
    m_reCurrMax=0;//当前最大记录数
	  u16 tmpbuf[]={0,0,0,};
	   gEprom.WriteString(m_BaseAddr,(u8 *)&tmpbuf,6);   //清空写标志位,写入计数,最大计数
}
