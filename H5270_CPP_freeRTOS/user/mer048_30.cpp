#include "mer048_30.h"
#include "GolabelPara.h"


mer048_30 Mer048_30,*pMer048_30=&Mer048_30;

void mer048_30::Init(ModuleManage & rmodulemange)//参数初始化
{
	m_pgmodulemange=&rmodulemange;
	
	  u8 a1,a2,a3,*dat=NULL;
	  a1=sizeof(ModuleInfo);
	  a2=sizeof(ModuleCtrl);
	  a3=sizeof(ModuleData);
	
	  dat=(u8 *)pvPortMalloc (a1+a2+MODULE_NUM*a3);
	  m_pDelayCount=(u8 *)pvPortMalloc(MODULE_NUM);
	  memset(m_pDelayCount,0xff,MODULE_NUM);
	   *rmodulemange.ppMInfo=(ModuleInfo *)dat;
	   *rmodulemange.ppMCtrl=(ModuleCtrl *)&dat[a1];
	   *rmodulemange.ppMdata=(ModuleData *)&dat[a1+a2];
	
	     (*rmodulemange.ppMCtrl)->setAddr=0;
	     (*rmodulemange.ppMCtrl)->setCmd=-1;
	     (*rmodulemange.ppMCtrl)->isCmd=0;
	     (*rmodulemange.ppMCtrl)->setData=0;
	
    m_pmoduledata=  *rmodulemange.ppMdata;
	 (*rmodulemange.ppMInfo)->MoudleMaxCount=MODULE_NUM;
	 
	 
	 for(u8 i=0;i<MODULE_NUM;i++)
	 {
		    _SETDATA(ONOFF,i,1);//将所有模块设为关机
	 }
	 
	  
		
		
		
		
		
	
}



u8 mer048_30::senddata(u8 addr,u8 cmd,u8 *pdat,u8 *buf)//addr指模块地址从1开始，发送模块指令（开关机，设置输出电压,输出限流，查询模块信息）
{
	 //u8 buf[12]={0x7E,0x03,0x01,0x03,0x07,0x0d};
	 buf[0]=0x7E;
	 buf[1]=addr;
	 buf[3]=cmd;
	 
	 if(cmd==3)//查询模块信息
	 {
		  buf[2]=1;
		  buf[4]=buf[1]+buf[2]+buf[3];
		   HexToBCD8(buf[4]);
		  buf[5]=0x0D;
		   return 6;
	 }
	 else if(cmd==4)
	 {
		  buf[2]=3;
		  buf[4]=pdat[0];
		  buf[5]=0;
		  buf[6]=buf[1]+buf[2]+buf[3]+buf[4]+buf[5];
		  HexToBCD8(buf[6]);
		  buf[7]=0x0D;
		    return 8;
	 }
	 else if(cmd==6)
	 {
		  
		  buf[2]=5;
		 setBufData(&buf[4],_GETBUF16(pdat[0]));//电压
		 setBufData(&buf[5],_GETBUF16(pdat[2]));//电流
		  buf[8]=buf[1]+buf[2]+buf[3]+buf[4]+buf[5]+buf[6]+buf[7];
		  HexToBCD8(buf[8]);
		  buf[9]=0x0D;
		    return 10;
	 }
	 return 0;
}



u8 mer048_30::OnTickCmd(u8 *buf)//模块数据轮询
{
	static u16 prsetV=0,prsetI=0,addr=0;
	u16 setV=0,setI=0;
	u8 lenth;
	
    if((*m_pgmodulemange->ppMCtrl)->MStatus==(u8)FLOAT_MOD)
		{
			     setV=(*m_pgmodulemange->ppMCtrl)->floatV;
		}
		else if((*m_pgmodulemange->ppMCtrl)->MStatus==(u8)EQUAL_MOD)
		{
			     setV=(*m_pgmodulemange->ppMCtrl)->equalV;
		}
		else if((*m_pgmodulemange->ppMCtrl)->MStatus==(u8)TEST_MOD)
		{
			      setV=(*m_pgmodulemange->ppMCtrl)->testV;
		}
		else if((*m_pgmodulemange->ppMCtrl)->MStatus==(u8)BAT_DET)
		{
			      setV=48000;
		}
		else if((*m_pgmodulemange->ppMCtrl)->MStatus==(u8)PEAK_MOD)
		{
			      setV=(*m_pgmodulemange->ppsysPara)->gsafedisV*10;
		}
	
		
		    setI=(*m_pgmodulemange->ppMCtrl)->smrlimitI/10;
		
		if((*m_pgmodulemange->ppMCtrl)->isCmd==1)//设置模块开关机
		{
			(*m_pgmodulemange->ppMCtrl)->isCmd=0;
			 if((*m_pgmodulemange->ppMCtrl)->setCmd!=SET_ONOFF) return 0;
			 if((*m_pgmodulemange->ppMCtrl)->setAddr==0) (*m_pgmodulemange->ppMCtrl)->setAddr=0x99;
			 lenth= senddata((*m_pgmodulemange->ppMCtrl)->setAddr,4,(u8 *)&(*m_pgmodulemange->ppMCtrl)->setData,buf);
		}
		else if((setV!=prsetV)||(setI!=prsetI))//设置输出电压及模块限流
		{
			  u8 pdat[4];
		
			  _GETBUF16(pdat[0])=setV/10;
			  _GETBUF16(pdat[2])=setI;
			  //_GETBUF16(pdat[2])=3000;
			
			  lenth= senddata(0x99,6,pdat,buf);//广播设置电压，电流
			
		    prsetV=setV;
			  prsetI=setI;
			
		}
		else//查询模块信息
		{
			
			   DetectModuleOnline(addr);
			
			
			 lenth= senddata(addr+1,3,NULL,buf);
			 addr++;
			if(addr==(*m_pgmodulemange->ppMInfo)->MoudleMaxCount)
				addr=0;
		}
			
		
		return  lenth;
		
	
	
}


void mer048_30::DealWithData(u8 *buf)//接收数据处理
{u16 tmpp;
	   if(buf[0]==0x7e)
		 {  
			    BCDToHex8(buf[2]);
			    BCDToHex8(buf[1]);
			  if(buf[1]>(*m_pgmodulemange->ppMInfo)->MoudleMaxCount) return;//大于模块最大数目
			 if((buf[3]==0x83)&&(buf[16]==0x0D)&&(buf[2]==12))
			 {
				   tmpp=getBufData(&buf[5]);
				  _SETDATA(VOLTAGE,buf[1]-1,tmpp);//取得电压
				 
				    tmpp=getBufData(&buf[7]);
				  _SETDATA(CURRENT,buf[1]-1,tmpp);//取得电流
				 
				 if((buf[13]&0x04)==0x04)
				   _SETDATA(ONOFF,buf[1]-1,1);//模块关机
				 else
					  _SETDATA(ONOFF,buf[1]-1,0);//模块开机
				 
				 
				 	 if((buf[13]&0x01)==0x01)
				   _SETDATA(LIMIT_CURR_STATUS,buf[1]-1,0);//模块限流
				 else
					  _SETDATA(LIMIT_CURR_STATUS,buf[1]-1,1);//模块不限流
				 
				 
				  if((buf[13]&0x70)!=0)
					(*m_pgmodulemange->ppMInfo)->ModuleFaultFlag|=((u32)1<<(buf[1]-1));
				 else
				  (*m_pgmodulemange->ppMInfo)->ModuleFaultFlag&=(~((u32)1<<(buf[1]-1)));
				   
				    _SETDATA(MODULETYPE,buf[1]-1,ACDC);//模块类型
				 
				    _SETDATA(FREQUENCY,buf[1]-1,5000);//模块频率
				 
				    _SETDATA(TEMP,buf[1]-1,2500);//模块温度
				 
				    _SETDATA(MODULE_RATE_I,buf[1]-1,30);//模块最大输出
				 
				  
				    
				 
				   _SETDATA(VOLTAGE_AC,buf[1]-1,(*m_pgmodulemange->ppsysData)->acV);
				 
				   _SETDATA(PHASEPOSITION,buf[1]-1,buf[1]);//写入物理地址
				   
				  if(((*m_pgmodulemange->ppMInfo)->ModuleCommStatus&((u32)1<<(buf[1]-1)))==0)
					{
						(*m_pgmodulemange->ppMInfo)->MoudleCount++;
						
						(*m_pgmodulemange->ppMInfo)->ModuleCommStatus|=((u32)1<<(buf[1]-1));//设置模块通信状态
						
					}
					
					
					  m_pDelayCount[buf[1]-1]=0;
						(*m_pgmodulemange->ppMInfo)->ModuleCommFaultFlag&=(~((u32)1<<(buf[1]-1)));//清通信故障标志
					//ClrCommFault(buf[1]);//清通信故障标志
				 

					
				    
			 }
		 }
}


void mer048_30::DetectModuleOnline(u8 n)//n为模块这序号从0开关,检查模块是否通信息超时
{
	      if(m_pDelayCount[n]<10)
	       m_pDelayCount[n]++;
	    
	      if(m_pDelayCount[n]==10)//模块检测超时
				{
					 m_pDelayCount[n]=0xff;
					if(((*m_pgmodulemange->ppMInfo)->ModuleCommStatus&((u32)1<<n))!=0)
					{
						 (*m_pgmodulemange->ppMInfo)->MoudleCount--;//活动模块数减1
						 (*m_pgmodulemange->ppMInfo)->ModuleCommStatus&=~((u32)1<<(n));//清模块通信状态
						 _SETDATA(VOLTAGE_AC,n,0);//块不在线时，将交流电压清零
						 
						 _SETDATA(PHASEPOSITION,n,0);//清除物理地址
						 _SETDATA(FREQUENCY,n,0);//清除模块频率
						 _SETDATA(TEMP,n,0);//清除模块温度
						 _SETDATA(MODULETYPE,n,0);//模块类型
						  _SETDATA(MODULE_RATE_I,n,0);//模块最大输出
						  _SETDATA(WRANNING,n,0);//模块故障
						  _SETDATA(ONOFF,n,1);//模块设为关机
						
						
						 (*m_pgmodulemange->ppMInfo)->ModuleFaultFlag&=(~((u32)1<<n));//清故障告警
						 (*m_pgmodulemange->ppMInfo)->ModuleCommFaultFlag|=((u32)1<<n);//设置通信故障
					}
					
					
					
					
					
					
					
				
					  
				}
}

//void mer048_30::ClrCommFault(u8 n)
//{
//	   
//		(*m_pgmodulemange->ppMInfo)->ModuleCommFaultFlag&=(~((u32)1<<(n-1)));//清通信故障标志
//	
//}



