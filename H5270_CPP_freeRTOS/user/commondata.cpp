#include "GolabelPara.h"
#include "commondata.h"
#define NULL 0

//u16 * palarmtable=NULL;
ModuleData *gmoduledata=NULL;
ModuleInfo *gmoduleinfo=NULL;
ModuleCtrl *gmodulctrl=NULL;
u8 * pdisDisPlayData=NULL;//显示内容缓存
u8 * pParaLimitBuff=NULL;//参数门限值缓存
MonitorData *gpSysData=NULL;
BattCapManage battCapM,*pbattCapm=&battCapM;
u8 ModuleOnlineMessage[6]={1,0,0,0,1,0};;// 0: 1：模志实际在线数 2：已发现模块数 3：开关机状态 4：遍历模块序号 5：整流或光伏数目
SysPara *pgSysPara=NULL;
ACdistribution *pgACmointor = NULL;
ModuleManage gmodulemange={ &gmoduleinfo,
													  &gmodulctrl,
													  &gmoduledata,
	                          &gpSysData,
	                          &pgSysPara,
	                          &pbattCapm,
	                          &pgACmointor,
                             NULL,	
	                          &pdisDisPlayData,                     
													 ModuleOnlineMessage,
													 NULL,NULL,0,0,0,NULL,NULL};

u16 getData(u8 *data,u8 type,u8 nb,u8 l1,u8 l2)
{
  
           if(nb>=l2) nb=0;
	         if(data==NULL) return 0;
	      
	         if(type<WRANNING)
           {
						 return    *(u16 *)&data[l1*nb+type];
					 }
		       else
					 {
						 return  *&data[l1*nb+type];
					 }
}


void setData(u8*data,u8 type,u8 nb,u8 l1,u8 l2,u16 val)
{
	 
	   if(nb>=l2) nb=0;
	    if(data==NULL) return ;
	      
	 if(type<WRANNING)
	 {
		  *(u16 *)&data[l1*nb+type]=val;
	 }
	 else
	 {
		   data[l1*nb+type]=(u8)val;
	 }
	
}


u8 * getDataAddr(u8*data,u8 type,u8 nb,u8 l1,u8 l2)
{
	    //u8 *pbuf= (u8 *)data;
           if(nb>=l2) nb=0;
	          if(data==NULL) return 0;
	 return  &data[l1*nb+type];
}

void SavePara(void *paddr)
{
	u16 offset;
//	u8 datatype;
	
	if(paddr==NULL) return;
	if(paddr<&pgSysPara->gSetfloatV) return;//参数地址无效
	     if(paddr>&pgSysPara->End_Data)  return;//参数地址无效
	
	       if(paddr>=&pgSysPara->gSetfloatV)//保存双字节数据
	     {
				   //datatype=2;//双字节类型
				   offset=(u32)paddr-(u32)&pgSysPara->gSetfloatV;//计算偏移量
				   gEprom.WriteString(SYS_PARA+offset,(u8 *)paddr, 2);
				 
			 }
	
	
}



u8 getAlarmHappen(u8 n)//获取一般告警
{
	  if((((u32)1<<n)&gmodulemange.wflag)!=0)
		{
			  return 1;
		}
		else
		{
			 return 0;
		}
		
}



u8 getModuleCommFault(u8 n)//获取模块通信故障告警
{
	     if((((u32)1<<n)&(*gmodulemange.ppMInfo)->ModuleCommFaultFlag)!=0)
			 {
			  return 1;
				}
				else
				{
					 return 0;
				}
	
	
	
}

u8 getModuleFault(u8 n)//获取模块故障
{
	 if((((u32)1<<n)&(*gmodulemange.ppMInfo)->ModuleFaultFlag)!=0)
			 {
			   return 1;
			 }
			else
			{
					return 0;
			}
}




u8 getInputAlarm(u8 n,u8 type=0)//
{ u16 tmpdata;
	      tmpdata=*gmodulemange.pinputalarm;
	     
	      if(type==0) tmpdata=0xffff-tmpdata;
	     
	     if((((u16)1<<n)&tmpdata)!=0)
			 {
				   return 1;
			 }
			 else
			 {
				  return 0;
			 }

}

u8 getOutputCtrl(u8 n)
{
	 u16 tmpdata;
	      tmpdata=*gmodulemange.poutputCtrl;
	
	     if((((u16)1<<n)&tmpdata)!=0)
			 {
				   return 1;
			 }
			 else
			 {
				  return 0;
			 }
}



u16 downdelay[7]={0,0,0,0,0,0,0};
u8 setOutCtrl(void)
{
	u8 *pmodle=&pgSysPara->gdownmodle0;
	u16 *pdownV=&pgSysPara->gdownV0;
	u16 *pdownT=&pgSysPara->gdownT0;
	
	  for(u8 i=0;i<7;i++)
	{
		    if(pmodle[i]==1)//电压下电
				{
					  if(gpSysData->dcvotage<pdownV[i])
						{
							    if(downdelay[i]==0)
									{
										 downdelay[i]=21;
									}
						}
						else
						{
							  downdelay[i]=0;
									
						}
						
				}
				else  if(pmodle[i]==2)//时间下电
				{
					   
								 if((pgACmointor->st_Ua<5000)&&(pgACmointor->st_Ub<5000)&&(pgACmointor->st_Uc<5000))
								 {
											 if(downdelay[i]==0)
											{
												downdelay[i]=pdownT[i];
											}
								 }
								 else
								 {
									  downdelay[i]=0;
								 }
	
					
					
					
				}
				
				if( downdelay[i]==1)//延时到，下电
				{
					if((*gmodulemange.poutputCtrl&((u16)1<<i))==0)
					    *gmodulemange.poutputCtrl|=((u16)1<<i);
				}
				
				
				
	
				if(gpSysData->dcvotage>pdownV[i]+3)//下电恢复
					{
						if((*gmodulemange.poutputCtrl&((u16)1<<i))!=0)
							*gmodulemange.poutputCtrl&=(~((u16)1<<i));
					}
				
		
	}
	return 0;
}

void downOnTick()
{
	
	 for(u8 i=0;i<7;i++)
	{
		if(downdelay[i]>1)
		{
			  downdelay[i]--;
		}
	}
}








//无符号整型16位  
u16 bswap_16(u16 x)  
{  
    return (((u16)(x) & 0x00ff) << 8) | \
           (((u16)(x) & 0xff00) >> 8) ;  
}  
 
//无符号整型32位
u32 bswap_32(u32 x)  
{  
    return (((u32)(x) & 0xff000000) >> 24) | \
           (((u32)(x) & 0x00ff0000) >> 8) | \
           (((u32)(x) & 0x0000ff00) << 8) | \
           (((u32)(x) & 0x000000ff) << 24) ;  
} 




SysPara gSysParaDefult __attribute__((at(0x08014000)))={
	
    //双字节参数
		5350,          //浮充电压              54V
	  5600,           //均充电压              56V
	  4850,               //测试电压
		4800,             //错峰安全放电电压      48V
		110,              //模块限流点            110
    52 ,         //温度保偿系数          52    mv/C
	  300 ,          //电池容量              300  AH
	  5,          //均充起系数             5  分钟
	  1,         //均充结束系数           1  分钟
	  12,        //均充最大时长           12小时    
    10 ,     //电池限流系数
    1800,     //电池休眠测试周期     1800s
	  18000,             //输入欠压（交流）  0.01V
	  26000,            //输入过压          0.01V
	  6000,             //输入过载          0.01A 
	  4800,               //电池低压        0.01V
		5900,                //输出过压       0.01V
		520,              //频率过低   0.1Hz
		485,              //频率过     0.1Hz
		6000,             //温度过高       60
		1000,             //温度过低       10
		4800,             //输入过压
		200,              //分流器量程
		4250,							//电压下电  42.5V
		4700,							//电压下电  47V
		4700,							//电压下电  47V
		4700,							//电压下电  47V
		4700,							//电压下电  47V
		4700,							//电压下电  47V
		4700,							//电压下电  47V
		120,             //时间下电2分钟
		120,   					 //时间下电2分钟
		120,						 //时间下电2分钟
		120,             //时间下电2分钟
		120,             //时间下电2分钟
		120,             //时间下电2分钟
		120,             //时间下电2分钟
	
		
		////单字节参数
		1,                //自动均充 使能      
	  0,                //周其测试 禁能
		0,                //削峰     禁能
	  0,                //错峰     禁能
		0,                //休眠     禁能
	  0,                //模块防盗 禁能
	  180,               //周期均充   180天
	  180,              //周期测试   180天
		24,                //休眠轮换周期    24小时
	  0,                 //温度补偿使能    否
		2,                 //均充启动延时    2分钟
		1,                 //均充结束延时    1分钟
		10,                //测试时长        10小时
		6,                //均充启动前必须放电的放电时长 6分钟
	  1,                //休眠剩余最小模块数
		40,               //休眠带载率
    85,               //唤醒带载率
		1,                 //电池组数
    1,                //抄表日
    0,                //电池在线检测位
    1,                //上行口通信地址
    0 ,             // 峰鸣器使能
    1,             //单相模块        是
		0,             //电压下电
		0,             //电压下电
		0,             //无
		0,             //无
		0,             //无
		0,             //无
		0,             //无
    0             //		u8  End_Data;
}	;


const u8 *warnStringAC[]={(const u8 *)"",(const u8 *)"电压高",(const u8 *)"电流过大",(const u8 *)"频率过高",
	                        (const u8 *)"频率过低",(const u8 *)"交流熔丝断",(const u8 *)"防雷器异常",(const u8 *)"燃料不足",
                          (const u8 *)"停电",(const u8 *)"异常",(const u8 *)"开",(const u8 *)"机",NULL};
														
													
const u8 *warnStringModule[]={(const u8 *)"输出欠压",(const u8 *)"输出过压",(const u8 *)"输出过流",(const u8 *)"温度过高",
	                        (const u8 *)"通信故障",(const u8 *)"保护",(const u8 *)"故障",(const u8 *)"转均充",
                          (const u8 *)"转浮充",(const u8 *)"转测试",NULL};												

const u8 *warnStringDC[]={(const u8 *)"电压过低",(const u8 *)"电压过高",(const u8 *)"电池熔丝断",(const u8 *)"负载熔丝断",
	                        (const u8 *)"绝缘故障",(const u8 *)"电池下电",(const u8 *)"负载下电",(const u8 *)"电池温度低",
                          (const u8 *)"电池温度高",NULL};		

const u8 *warnStringSys[]={(const u8 *)"环境温度高",(const u8 *)"环境温度低",(const u8 *)"相对湿度高",(const u8 *)"相对湿度低",
	                        (const u8 *)"防雷故障",(const u8 *)"烟雾故障",(const u8 *)"水浸告警",(const u8 *)"开空调",
                          (const u8 *)"关空调",NULL};	

											
const u8 *warnStringUser[]={(const u8 *)"一次下电",(const u8 *)"断路器断",NULL};

const u8 *warnStringSwitch[] = {(const u8 *)"告警", (const u8 *)"通信故障", (const u8*)"过流告警", (const u8*)"过流保护", (const u8*)"短路故障", (const u8*)"断开", NULL};
const u8 *warnStringSysInfo[] = {(const u8 *)"市电停电", (const u8 *)"市电传感器故障", 	(const u8 *)"市电未接入或故障",
								(const u8 *)"油机1停电", (const u8 *)"油机1故障", (const u8 *)"油机1未接入或故障",
								(const u8 *)"油机2停电", (const u8 *)"油机2故障", (const u8 *)"油机2未接入或故障", NULL};

//void *WarnTypeList[]={warnStringAC,warnStringModule,warnStringDC,NULL,NULL,NULL,warnStringSys,warnStringUser};




u8 warnString[20]={""};
u8 *warnlist[]={warnString,NULL};

void *WarnTypeList[]={warnStringAC,warnStringModule,warnStringDC,NULL,warnStringSwitch,warnStringSysInfo,warnStringSys,warnStringUser};
void *WarnList[]={warnlist};






