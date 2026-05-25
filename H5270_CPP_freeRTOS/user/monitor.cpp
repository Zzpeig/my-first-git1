#include "monitor.h"
#include "RTC.h"
#include "battery.h"
#include "GolabelPara.h"
Monitor gMonitor;
Monitor *pMonitor=&gMonitor;


//u8 limitIaddr[30];//记录能够设置单相限流模块的真正地址,初始值应设为-1表示没有有效模块,取值0~29,表示1~30号模块

//u8 limitcount=0;
////s16 gSetLimitI=550/*0.1A*/; 
//u32 powrlimitA;/*A相限流值*/; 
//u32 powrlimitB;/*B相限流值**/; 
//u32 powrlimitC;/*C相限流值**/; 


Monitor::Monitor()
{
	
}

Monitor::~Monitor()
{
	
}


void Monitor::Init(ModuleManage & rmodulemange)
{
	
	m_workMode=MOD_NONE;//设置无手动转换
	m_workStatusModeFlag=FLOAT_MOD;//设置初始状态为浮充
	m_waitfordalay=0;//清除浮/ 均充等待标专
	m_sleepBattTestTimeCount=30;
	
	m_Autobootcount=(*rmodulemange.ppsysPara)->gAutoPeriod*86400;////设置周期均充计时
  m_testPeriodCount=(*rmodulemange.ppsysPara)->gtestPeriod*86400;//设置周期测试计时
	m_sleepTurnPeriodCount=(*rmodulemange.ppsysPara)->gsleepTurnPeriod*3600;


	
	
	   m_pMinfo=*rmodulemange.ppMInfo;
	

	
  m_pSysPara=*rmodulemange.ppsysPara;
	
	m_pSysData=*rmodulemange.ppsysData;



  m_pModulectrl= *rmodulemange.ppMCtrl;

	m_nolimitIflag=1;
	
	m_pflag=&(*rmodulemange.ppsysData)->mflag;
	
	m_pbatt=(*rmodulemange.ppBattManage);
	
	m_pmoduledata=(*rmodulemange.ppMdata);

}

void  Monitor::MonitorOnTick(void)
{
	 	static u8 isfirstar=0;
    static u8 battdetectMod=0;
	  
	   if(isfirstar==0)
		{
			 isfirstar=1;
			 SetModuleData(BROADCAST,SET_ONOFF,0);//第一运行时打开所有模块
		}
	  
		    SetVPara();
	      LimitI();
	      Sleep(); 
	      ChargeConversion();//充电模式转换
		
		   	if(m_sleepBattTest==0)
			{
	       if(m_workStatusModeFlag==FLOAT_MOD)
					{

						 m_pModulectrl->MStatus=FLOAT_MOD;

/*						
							if((m_pSysPara->gWorkShiftMode==1)&&(m_pSysData->mflag.gAcFlag==1))
							{
								if((ACRunMode==PeakMode)||(ACRunMode==SpikeMode))//在高峰，尖峰，平时段都保持最低安全电压
								{
								 if (m_pSysData->dcvotage<m_pSysPara->gsafedisV)//系统电压大于安全放电电压
								 {
									   m_pModulectrl->MStatus=PEAK_MOD;//峰值时段调输出电压
								 }
							  }
							}
*/
     					gpSysData->gcourrentWorkStatus=0;//浮充
						
				
							
							if((gpSysData->battTtotalI<-15)&&(	m_workStatusModeFlag!=2))//电流少于1.5A且不在测试模式
							 { 
								
										gpSysData->gcourrentWorkStatus=3;//放电
							 }	
				 
							if(battdetectMod==1)//上电或在线电池检测
							{
											m_pModulectrl->MStatus=BAT_DET;

									 gpSysData->gcourrentWorkStatus=2;//测试
							}
							
	/////////////////////////////////电池在线检测////////////////////////////////////////////////////	
							if((gpSysData->battTtotalI<0.1*pgSysPara->gSetBattC)&&(gpSysData->battTtotalI>-1*0.1*pgSysPara->gSetBattC)&&(pgSysPara->gcheckBatt==1))//充放电电流在1%以认为无电流，要进行电流在线检测
							 {
										 if(((gpSysData->ghadBattFlagStatus==0)&&(gpSysData->mflag.genableTimeFlag==1))||((m_battdeletectcount==0)&&(pgSysPara->gSetBattC>0)))
										 {
												 m_battdeletectcount=3600;
												 battdetectMod=1;
												 m_batttestcount=20;
												 gpSysData->ghadBattFlagStatus=1;
										 }
							 }
							else
							{
								 gpSysData->ghadBattFlagStatus=2;
								 m_battdeletectcount=3600;
								 gpSysData->mflag.ghadbattflag=1;
								 battdetectMod=0;
							}

							if(gpSysData->ghadBattFlagStatus==1)
							{
									if(m_batttestcount==0)//12
									{
										 if( gpSysData->dcvotage>5000)
										 {
											 gpSysData->ghadBattFlagStatus=2;//有电池
												battdetectMod=0;
												gpSysData->mflag.ghadbattflag=1;
										 }
										 else
										 {
												gpSysData->ghadBattFlagStatus=3;//没电池
												 battdetectMod=0;
												gpSysData->mflag.ghadbattflag=0;
										 }
										
									}
							 }		
				}			
				 else if(m_workStatusModeFlag==EQUAL_MOD)
         {
						
                m_pModulectrl->MStatus=EQUAL_MOD;
				/*		
						if((pgSysPara->gWorkShiftMode==1)&&(gpSysData->mflag.gAcFlag==1))
							{
								if((ACRunMode==PeakMode)||(ACRunMode==SpikeMode))//在高峰，尖峰，平时段都保持最低安全电压
								{
								  if (m_pSysData->dcvotage<m_pSysPara->gsafedisV)//系统电压大于安全放电电压
								 {
									  m_pModulectrl->MStatus=PEAK_MOD;//峰值时段调输出电压
								 }
							  }
							}
						*/

					      gpSysData->gcourrentWorkStatus=1;//均充
					
					}
				else if(m_workStatusModeFlag==TEST_MOD)
				 {
						       m_pModulectrl->MStatus=TEST_MOD;
				/*
						
							if((pgSysPara->gWorkShiftMode==1)&&(gpSysData->mflag.gAcFlag==1))
						{
								 if((ACRunMode==PeakMode)||(ACRunMode==SpikeMode))//在高峰，尖峰，平时段都保持最低安全电压
								{
                   if (m_pSysData->dcvotage<m_pSysPara->gsafedisV)//系统电压大于安全放电电压
									 {
											m_pModulectrl->MStatus=PEAK_MOD;//峰值时段调输出电压
									 }
							  }
							}
       */
				        gpSysData->gcourrentWorkStatus=2;//测试
					}
       }
			else//休眠时的电池测试
			{
				  
				   m_pModulectrl->MStatus=BAT_DET;
				     
					 gpSysData->gcourrentWorkStatus=2;//测试放电
			}
			
		if(gpSysData->ghadBattFlagStatus==3)//在处于无电池状态，检测到有1.5A电流存在，认为有电池
			{
					if((gpSysData->battTtotalI>0.1*pgSysPara->gSetBattC)&& (pgSysPara->gSetBattC>0))
					{gpSysData->ghadBattFlagStatus=2;
						gpSysData->mflag.ghadbattflag=1;
					}
					if((gpSysData->battTtotalI<-1*0.1*pgSysPara->gSetBattC)&& (pgSysPara->gSetBattC>0)) 
					{gpSysData->ghadBattFlagStatus=2;
					 gpSysData->mflag.ghadbattflag=1;
					}
				}				
  
	
	
}


void Monitor::SetVPara(void)
{
//	  static s16 disVtmp=0; 
	
	
	
	      u8  &tempEn=m_pSysPara->gtmpCompEn;
	       s16 &rtemp=m_pSysData->temp;
	  u16 &rSetfloatV=m_pSysPara->gSetfloatV;
	  u16 &rSetequalV=m_pSysPara->gSetequalV;
	 u16 &rTempfactor=m_pSysPara->gtmpFactor16;
	 u16 &rSetTestV=m_pSysPara->gtestV;
	
	               m_pModulectrl->testV=(u32)(rSetTestV*10);
	  
	               m_pModulectrl->floatV=(u32)(rSetfloatV*10);
	               if(tempEn==1)//温度补偿使能,补偿浮充电压
								 {u16 tmpV;
									s16 tmpC;
									 

									        tmpC=rtemp-2500;
									       if(tmpC>2000) tmpC=2000;   //最高保偿不超45度，超过45度按45度
									       if(tmpC<-2000) tmpC=-2000; //最低保偿不低于5度，不低于5度按5度
									 
									    tmpV=rSetfloatV*10-tmpC*rTempfactor/100;
									          m_pModulectrl->floatV=(u32)(tmpV);
								 }
						  
								 
							 
						
						    	m_pModulectrl->equalV=(u32)(rSetequalV*10);		 
								  if(tempEn==1)//温度补偿使能,补偿均充电压
								 {u16 tmpV;
									s16 tmpC;
									 
									 
									     tmpC=rtemp-2500;
									       if(tmpC>2000) tmpC=2000;   //最高保偿不超45度，超过45度按45度
									       if(tmpC<-2000) tmpC=-2000; //最低保偿不低于5度，不低于5度按5度
									 
									    tmpV=rSetequalV*10-tmpC*rTempfactor/100;
									           m_pModulectrl->equalV=(u32)(tmpV);
									 
								 }


}







void  Monitor::SetModuleData(u8 sn,u8 cmd,u32 act)
{
	m_pModulectrl->setAddr=sn;//模块地址
	m_pModulectrl->setCmd=cmd;//控制命令
	m_pModulectrl->isCmd=1;//突发命令使能
	m_pModulectrl->setData=act;//控制数据
}
void Monitor::LimitI(void)
{

/*削峰限功率（未使用）
	
//	 if (m_pSysData->mflag.setPowerLimitFlag==1)//设置单相限流
//	 {  
//		 if(limitIaddr[limitcount]!=0xFF)
//		 {   
//			 
//			       SetModuleData(limitIaddr[limitcount]+1,
//			                            SET_CURRENT_LIMIT,
//			                        _GETDATA(LIMITCURRENT,
//			                     limitIaddr[limitcount]+1));
//			 limitcount++;
//			    return;//设置某一个模块的限流值后，立即返回，准备设置下一个，直流设置完毕
//		 }
//		 else
//		 {
//			 m_pSysData->mflag.setPowerLimitFlag=0;
//			 limitcount=0;
//			 
//		 }
//		 
//	  
//	 }
	 
*/	 
				      
							 
							 //电池限流值为 0.15C C:电池1小时放电量 gSetBattC (50AH /1小时放电量为) 50A* gSetBattLimitI (15 *0.01%)=7.5A 表示为 50*15/10 （0.1A）
							 m_pSysData->gSetLimitI=(m_pSysPara->gSetBattC/1)*(*(s16*)&m_pSysPara->gSetBattLimitPerC)/10;
					     m_nolimitIflag=0;
              if((m_pMinfo->smrCount>0)||(m_pMinfo->scrCount>0))
							{
								m_battlimit=m_pSysData->gSetLimitI+m_pSysData->loadI;
								 u16 tmpSmrbattlimitI=m_battlimit-m_pSysData->scrI;//扣除光伏电流
						static u8 chargeStatus=0;	
								
										if(((tmpSmrbattlimitI>20*m_pMinfo->smrCount)&&(chargeStatus!=2))||((tmpSmrbattlimitI>20*m_pMinfo->smrCount+15)&&(chargeStatus==2)))// 电池量容为0
										{
												chargeStatus=1;//限整流模块电流
										}
										else if((tmpSmrbattlimitI<=20*m_pMinfo->smrCount)&&(m_pMinfo->smrCount>0))
										{
											 chargeStatus=2;//限光伏模块电流
										}
										
										
										
										
																	
												 if(chargeStatus==1)//扣除光伏输出后，不足以支持电池充电电流与负载，设置整流模块限流，光伏全功率输出
												{ 					
															  	   if((m_pSysPara->gSetBattC==0)||(m_pSysData->dcvotage<4500)) m_nolimitIflag=1;	
													
													if((m_nolimitIflag==0)&&(m_pSysData->dcvotage>4500)) //无限流标志为0，可设置限流
							            {
														    m_pModulectrl->smrlimitI=m_battlimit*100/m_pMinfo->smrCount;
														
													}
													else
													{
														   m_pModulectrl->smrlimitI=m_pSysData->gMaxModuleCurr*100;//光伏模块此时不作限流
													}
								 
																	
																m_pModulectrl->scrlimitI=m_pSysData->gMaxModuleCurr*100;//光伏模块此时不作限流
												}				
												else if( chargeStatus==2)//光伏模块此时的输出足以支持系统的所有输出，但单个整流模块最小还能输出2A
												{ 				 
                                 if(m_pSysData->dcvotage>4500)	
																 {																	 
																		m_pModulectrl->smrlimitI=2000;//整流模块最小限流为2A
																		m_pModulectrl->scrlimitI=(m_battlimit*100-2000*m_pMinfo->smrCount)/m_pMinfo->scrCount;//扣除整流模块最小限流值
																 }
																 else
																 {
																	     m_pModulectrl->smrlimitI=m_pSysData->gMaxModuleCurr*100;//光伏模块此时不作限流
																	     m_pModulectrl->scrlimitI=m_pSysData->gMaxModuleCurr*100;//光伏模块此时不作限流
																 }
																
																				
												 }		
										
										
										
										
										

							}


		
}


void Monitor::ChargeConversion(void)
{  
	  static u8 InitSOC=1;

	  m_starEualI=(m_pSysPara->gSetStartBRI*m_pSysPara->gSetBattC/I10);//*10 ;//乘10换算出实电流倍数
	  m_stopEualI=(m_pSysPara->gSetEndBRI*m_pSysPara->gSetBattC/I10);//*10 ;//乘10换算出实电流倍数
	
	if(m_workStatusModeFlag==FLOAT_MOD)//处于浮充状态
	{
		////////////////////自动均充////////////////////////////////
		

		       if(( *m_pbatt->pdisChargeTime/1000)>(m_pSysPara->gbootDisDelayt*60))//gbootBattCap用作放电时长设置，单位取分钟，按秒进行比较
							 InitSOC=1;
		
		  if(((m_pSysPara->gAutoBootEnable==1)&&(m_pSysData->mflag.ghadbattflag==1)&&(m_pSysPara->gWorkShiftMode!=1)&&(InitSOC==1))||   //处于非错峰状态
				((m_pSysPara->gAutoBootEnable==1)&&(m_pSysData->mflag.ghadbattflag==1)&&(m_pSysPara->gWorkShiftMode==1)&&((ACRunMode==TroughMode)||(ACRunMode==NormalMode))&&(InitSOC==1)))//处于错峰状态		
				  {    
                   

					    if(
							     (m_pSysData->battTtotalI>m_starEualI)&&(m_starEualI>0)//&&peakChargeEnable//处于浮充状态时，系统充电电流大于0.7I10而电池容量大于0
							  )
								{   
									 

									 if(m_waitfordalay==0)//处于非延时等待状，则进入延时状等待状态
									 {
										  m_waitfordalay=1;//设置为延时等待
										  m_waitTimeOut=m_pSysPara->gstartdelay*60;//设置浮充延时倒计时
									 }	
									 
									 else{
										     ;//延时等待，不做任何事情
									     }
									 	 
								/////////////////////////延时判定执行///////////////////////////////////////////////////////////


										if(m_waitTimeOut==0)//延时到时
								    {
									    m_workStatusModeFlag=EQUAL_MOD;//进入均充状态
										  m_waitfordalay=0;
										  m_TimeoutCount=m_pSysPara->gequalTimeMax*3600;//设置均充计数时长
											InitSOC=0;
										  return;
									  }
								}
								else if(m_pSysData->battTtotalI<m_starEualI)
								{
											m_waitfordalay=0;//若发现电池电流少于均充启动电流，将等待标志清零，以重新设延时值
								}

	        }
				   else
				  {
					  m_waitfordalay=0;
				  }
					
		/////////////////////周期均充///////////////////////////////		
					if(((m_pSysPara->gAutoPeriod>0)&&(m_pSysData->mflag.ghadbattflag==1)&&(m_pSysPara->gWorkShiftMode!=1)&&(m_pSysPara->gSetBattC>0))||//非错峰
						((m_pSysPara->gAutoPeriod>0)&&(m_pSysData->mflag.ghadbattflag==1)&&(m_pSysPara->gWorkShiftMode==1)&&((ACRunMode==TroughMode)||(ACRunMode==NormalMode))&&(m_pSysPara->gSetBattC>0)&&(InitSOC==1)))//处于错峰下低峰状态
				  {   
						 
					   if(m_Autobootcount==0)
						 {
							        m_workStatusModeFlag=EQUAL_MOD;//进入均充状态
										  m_waitfordalay=0;
							        m_TimeoutCount=m_pSysPara->gequalTimeMax*3600;//设置均充计数时长
							        InitSOC=0;
							        return;
						 }
				  }
				 else
				  {
					  m_waitfordalay=0;
				  }
				 
				 
			/////////////////////周期测试///////////////////////////////				
					if(m_pSysPara->gtestPeriodEnable==1)
					{
						if(m_testPeriodCount==0)//测试周期到期
						{
							m_waitfordalay=0;
				    // m_testFlag=1;
					   m_TimeoutCount=m_pSysPara->gtestTimeout*3600;//设置测时长
					   m_workStatusModeFlag=TEST_MOD;
					   m_workMode=MOD_NONE;
					   gtestStarTimer=gTimer;
							return;
						}
					}
					
					
					
					if(m_workMode==TEST_MOD)//手动转测试
				 {
					  m_waitfordalay=0;
				    // m_testFlag=1;
					   m_TimeoutCount=m_pSysPara->gtestTimeout*3600;//设置测时长
					   m_workStatusModeFlag=TEST_MOD;
					   m_workMode=MOD_NONE;
					   gtestStarTimer=gTimer;
					   return;
				 }
				 else if(m_workMode==EQUAL_MOD)//手动转均充
				 {
					   //tmpMod=m_workMode;
				     m_waitfordalay=0;
					   m_TimeoutCount=m_pSysPara->gequalTimeMax*3600;//设置均充计数时长
				     m_workStatusModeFlag=EQUAL_MOD;
					   m_workMode=MOD_NONE;
					   return;
					 
				 }
				 
	 
	
	}
	else if(m_workStatusModeFlag==EQUAL_MOD)//处于均充状态
	{
		          //m_pSysData->dischargeTimer=0;//将放电时长清零 
		
				     if((m_pSysData->battTtotalI<m_stopEualI)||(m_stopEualI==0))
							{//充电电电流小于均充结束电流，处于均充模式
										
									if(m_waitfordalay==0)//当处于非延时等待
									{
													 m_waitfordalay=1;	//设置为结束等待状态
                           m_waitTimeOut=m_pSysPara->genddelay*60;//	设置均充结束延时											 
												   
								  }
									/////////////////////////延时判定执行///////////////////////////////////////////////////////////		
								
									if((m_waitTimeOut==0)||(m_stopEualI==0))//当均充结束延时到时或电池容量设为0，立即退出均充
								  {
									    m_workStatusModeFlag=FLOAT_MOD;//结束均充状态进入浮充
										   m_waitfordalay=0;
										  m_Autobootcount=86400*m_pSysPara->gAutoPeriod;;//均充转浮充时，重置周期均充计数值
										  *m_pbatt->preSetCap=1;//重置SOC为百分一百,清空放电总时长
										  return ;
									}
										
										  
							}
							else if(m_pSysData->battTtotalI>m_stopEualI)
							{
											m_waitfordalay=0;//若发现电池电流大于均充结束电流，将等待标志清零，以重新设延时值

							}
							
							if(m_TimeoutCount==0)//达到最大均充时长
						  {
									  	 m_workStatusModeFlag=FLOAT_MOD;//结束均充状态进入浮充
													 m_waitfordalay=0;	
											m_Autobootcount=86400*m_pSysPara->gAutoPeriod;//均充转浮充时，重置周期均充计数值
								        *m_pbatt->preSetCap=1;//重置SOC为百分一百,清空放电总时长
								       return ;
							}
					
								 
								 
								 
								  if(m_workMode==FLOAT_MOD)//浮充模式
								{
									    m_workMode=MOD_NONE;
											m_waitfordalay=0;
									    m_workStatusModeFlag=FLOAT_MOD;
									    m_Autobootcount=86400*m_pSysPara->gAutoPeriod;//均充转浮充时，重置周期均充计数值
									    return ;
									
								}
				
				
				
				
	}
	else if(m_workStatusModeFlag==TEST_MOD)//处于测试状态
	{
		
		    	if((m_TimeoutCount==0)||m_pSysData->dcvotage<m_pSysPara->gtestV)//放电测试到时或系统电压少于测试电压
							{
									//	m_testFlag=0;
										m_workMode=MOD_NONE;
										m_workStatusModeFlag= FLOAT_MOD;
								     gtestStopTimer=gTimer;//记录结束时间
								     m_pSysData->mflag.gtestSaveFlag=1;//设置保存标志
								      m_saveDischarge=m_vailDischarge;
 
								     m_testPeriodCount=m_pSysPara->gtestPeriod*86400;//重置周期测试计时
								     return ;
							}
						
						
						 if(m_workMode==FLOAT_MOD)//浮充模式
							{
									    m_workMode=MOD_NONE;
											m_waitfordalay=0;
								    //  m_testFlag=0;
									    m_workStatusModeFlag=FLOAT_MOD;
								      gtestStopTimer=gTimer;//记录结束时间
								      m_pSysData->mflag.gtestSaveFlag=1;//设置保存标志
								        m_saveDischarge=m_vailDischarge;
								      m_testPeriodCount=m_pSysPara->gtestPeriod*86400;//重置周期测试计时
								      return ;
								
							}	
	}
	
	
}



void Monitor::Sleep(void)
{
	u8 mdNum=0;
	
static u16 count=0;
static u8 sleepStatus=0;
static u8 minCount=0;

static u8 sleepAddModuleDalay=0;
static u8 sleepReduceModuleDalay=0;
static u8 sleepdlay;
//static u8 sleepfalse=0;	

u16  loadRate;
u16 loadI=m_pSysData->loadI;
	
	
	//if(ModuleOnlineMessage[2]==0)
	if(m_pMinfo->MoudleMaxCount==0)
	{
		
		m_sleepBattTestTimeCount=0;
		return;
		
	}
	
	if(m_pflag->genableTimeFlag==0)
	{
		//m_sleephead=ModuleOnlineMessage[2]-1;
		m_sleephead=m_pMinfo->MoudleMaxCount-1;
		return;
	}
	
	
	if(m_pSysData->battTtotalI<0)
	{
		loadI-=m_pSysData->battTtotalI;
  }
	
	loadI-=m_pSysData->scrI;//光伏电流不参加负载率计算
	
	
	if((m_pSysPara->gSleepOnoff==1)&&(m_pSysData->mflag.ghadbattflag==1))
	{
		if(m_sleepPeriodCount==0){//电池检测周期到时，可以进行休眠操作
		      if(m_sleepTurnPeriodCount!=0)//正在休眠，未轮换
				  {
/******************统计整流模块数目**********************/

					      for(u8 addr=0;addr<ModuleOnlineMessage[2];addr++)
						                      {   if((((u32)1<<addr)&m_pMinfo->ModuleCommStatus)!=0)//查找有效的模块
																		 {
																			   if( _GETDATA(ONOFF,addr)==0)//查找开关的模块数
																				 {
																					 
																					   if(_GETDATA(MODULETYPE,addr)==ACDC)//只统计整流模块的数量
																					          mdNum++;
																				 }
																		 }
																	 }
		 
					   

     					// mdNum=m_pMinfo->smrCount;
					     loadRate= loadI*1000/(mdNum*m_pMinfo->moduleCap*10);//计算模块当前带载率
					 
					 
					      if(sleepStatus==0){//模块数加减判定
									        //找出最优模块数    
													 if(loadRate<m_pSysPara->gsleepLoadRate*10){//负载率小于休眠率
													 
															 minCount=mdNum-1;
													 }
													 else if(loadRate>m_pSysPara->gsleepWakeupLoadRate*10){//负载率大于唤醒率
													 
																minCount=mdNum+1;
													 }
													 else{//负载率合适
													 
															minCount=mdNum;//当前模块数为最优
															if(m_pMinfo->MoudleCount>1)
															 m_sleepLastFlag=1;
															 return;
													 }
													 
													//加减模块动作准备
													if(minCount>mdNum){//最优模块数小于当前模块

															sleepStatus=1;
															pMonitor->m_sleepTurnPeriodCount=m_pSysPara->gsleepTurnPeriod*3600;
					
															m_sleepLastFlag=0;
															m_sleeponff=0;
															count=50;
															sleepAddModuleDalay=150;	
													}
													else if(minCount<mdNum){//最优模块数大于当前模块
															if(m_pSysPara->gsleepMinCount<=minCount){  //关一个模块
															
																count=0;
																sleepStatus=2;
																pMonitor->m_sleepTurnPeriodCount=m_pSysPara->gsleepTurnPeriod*3600;
																m_sleepLastFlag=0;												
																m_sleeponff=0;
//																if(mdNum>1)
//																{

//																	u32 tmplimitI= m_pModulectrl->smrlimitI;
//																		 tmplimitI=tmplimitI*mdNum/(mdNum-1);//重新调整模块的限流值	
//																		 if(tmplimitI<50000)		
//																		m_pModulectrl->smrlimitI=	tmplimitI	;//发送限流值 			 
//																		
//																}
															}
															else{//少于基数时不作任何操作
															
																m_sleepLastFlag=1;
																return;
															}												
																							 
														
													}
													 
													 
									
								}
								else if(sleepStatus==1){//模块加1个
									       
									          u8 whileCycle=0;
																	
																	 s8 addr=m_sleephead;
																	  while(1)
						                      {  
																		    addr++;
																		if(addr==m_pMinfo->MoudleMaxCount) 
																			{
																					  addr=0;//翻转到队列头部
																			      whileCycle++;
																				   if(whileCycle>1)//翻译转队列次数不超过两次，超过2次(0,1)结束查找	
                                           break;       																					
																			 } 
																		        

																		if((((u32)1<<addr)&m_pMinfo->ModuleCommStatus)!=0)//查找有效的模块
																		 {
																			   if((_GETDATA(ONOFF,addr)==1)&&(_GETDATA(MODULETYPE,addr)==ACDC))//找到一个已关闭的模块,且该模块为整流模块
																				 {

																					      SetModuleData(addr+1,SET_ONOFF,0);//开机
																					 
																					     
    																				   m_pSysData->mflag.gsleepSucceedFlag =1;//设置成功进入休眠标志
																					     sleepStatus=6;//跳到模检测开机状态
																					     m_sleephead=addr;
																					 
																					 
											                          return;
																				 }
																		 }
																		 else
																		 {
																			  if(m_pMinfo->MoudleCount==0)//模块在线数目为0
																					     break; //结束查找
																		 }
																	 }
																	
																	 
			
																	sleepStatus=0;//无合适模块增加休眠失败
																	return ;
									 
								}
								else if(sleepStatus==2){//模块减小为最优,因些查到合适变机的模块
									              
						             if(loadRate>m_pSysPara->gsleepLoadRate*10)//进入休眠减模块过程中，出现负载率大于休眠负载率，
													{
														  sleepStatus=0;  //中止模块减小过程
														   minCount=mdNum;//修正当前模块数
													}		

													count++;
													if(count<50) return;//延迟一段时间，
													
													     u8 whileCycle=0;
                               m_addr_down=m_sleephead;
													
													
													
						                     while(1)
																 {  

 																		if((((u32)1<<m_addr_down)&m_pMinfo->ModuleCommStatus)!=0)//查找有效的模块
																		 {
																			   if((_GETDATA(ONOFF,m_addr_down)==0)&&(_GETDATA(MODULETYPE,m_addr_down)==ACDC))//找到一个正在开机的模块 ,且该模块为整流模块
																				 {
																					 
																					 if(m_pSysData->mflag.gsleepSucceedFlag ==0)//第一次启动进入休眠时，进行电池存在测试
																					 { 
																						 
																						   if(m_pSysData->battTtotalI<-10)//电池放电大于1A时，不执行休眠操作
																							 {
																								   sleepStatus=5;//退出休眠
																                   	return ;
																								 
																							 }
																							 else if(m_pSysData->battTtotalI>10)//有电池充电电流，充电电流大于1A时直接接执行休眠操作
																							 {
																								   m_pSysData->mflag.gsleepSucceedFlag=1;
																							 }
																							 else//充放电在1A以内时，进行一次电池测试
																							 {
																								 if((ACRunMode==PeakMode)||(ACRunMode==SpikeMode))//若处于尖峰或高峰，追综电池电压状态，直接进入休眠
																										{
																											 m_pSysData->mflag.gsleepSucceedFlag=1;
																										}
																									 else
																									 {
																										m_sleepBattTest=1;//设置休眠电流测试
																										m_sleepBattTestTimeCount=30;
																									 }
																							 }
																						  
																					 }
			 
																					 sleepReduceModuleDalay=200;
																					 sleepStatus=3;//进入休眠预备状态
																					 count=0;
																					 return;
																				 }
																		 }
																		 else
																		 {
																			   if(m_pMinfo->MoudleCount==0)
																					   break;
																		 }
																		       m_addr_down--;
																		 
																		     if(m_addr_down<0)
																				{
																							 m_addr_down=m_pMinfo->MoudleMaxCount-1;//转到队尾
																		           whileCycle++;
																				      if(whileCycle>1)//翻译转队列次数不超过两次，超过2次(0,1)结束查找	
                                              break;  
																				}
 
																	 }

																	sleepStatus=5;//无合适模块减少休眠失败,而
																	return ;
								}
								else if(sleepStatus==3){//减模块动作
									
											
    									if(mdNum>1)
											 {        

												 u32 tmplimitI= m_pModulectrl->smrlimitI;
														 tmplimitI=tmplimitI*mdNum/(mdNum-1);//重新调整模块的限流值	
															if(tmplimitI<50000)		
														 m_pModulectrl->smrlimitI=	tmplimitI	;//发送限流值 			
											 }							 
													count++;
														
											 
													if(((m_sleepBattTestTimeCount==0)&&( m_pSysData->mflag.gsleepSucceedFlag==0))||((count==50)&&( m_pSysData->mflag.gsleepSucceedFlag==1)))
													{
														
											

														 if(m_pSysData->dcvotage>=4850)// >4850     系统电压大于48.5V可以关机
														 {
																m_sleepBattTest=0;
																m_pSysData->mflag.gsleepSucceedFlag=1;
															 
															     SetModuleData(m_addr_down+1,SET_ONOFF,1);//关机
															
																	m_sleephead=m_addr_down-1;//更新头指针
																	if(m_sleephead<0)
																		m_sleephead=m_pMinfo->MoudleMaxCount-1;

																 sleepStatus=7;//将当前设为休眠模式
																 count=0;//预备计数清零

																 return;
														 }
														 else
														 {
																m_sleepBattTest=0;
																	sleepStatus=5;
																 return;
															 
														 }
												 }
												 else
												 {
														
														 if(m_pSysData->dcvotage<4850)//若发现在延时时间内，低于48.5V恢愎系统电流，结束当前测试
														 {
																m_sleepBattTest=0;
																m_sleepBattTestTimeCount=0;
																	sleepStatus=5;
														 }
																 return;
												 }
									
								}	
								else if(sleepStatus==4){//等待开关机，计算限流稳定模块输出  100*40ms 等待4s  
									         
									            sleepdlay--;
															if(sleepdlay==0)
															 sleepStatus=0;
															 return;
									
								}
                else if(sleepStatus==5){//休眠条件不满足，不成功，重置测试周期
									
									              m_sleepPeriodCount=m_pSysPara->gsleepBattTestPeriod;//周期检测电池赋值，以再次进入休成				
																	pMonitor->m_sleepTurnPeriodCount=m_pSysPara->gsleepTurnPeriod*3600; 
																	sleepStatus=0;
																	m_sleepLastFlag=0;
																	count=0;
																	minCount=0;
																	 m_sleepBattTest=0;//取消测试电压
															 if(m_pSysData->mflag.gsleepSucceedFlag==1){
																 
																   SetModuleData(BROADCAST,SET_ONOFF,0);//将所有模块全部打开
																 m_pSysData->mflag.gsleepSucceedFlag=0;
															 }
								}
                else if(sleepStatus==6){//检测模块是否成功开启
									
									       if(_GETDATA(ONOFF,m_sleephead)==0)//找到开启的模块
																				 {
																					      sleepdlay=100;
																					      sleepStatus=4;//跳到模检测开机状态
											                          return;
																				 }
																				 else
																				 {
																					     
																					      sleepAddModuleDalay--;
																					      if(sleepAddModuleDalay==0)																						
																								{sleepStatus=0;}	
																					      return;
																				 }
								}
                else if(sleepStatus==7){//检测模块是否成功关闭
									
									      if(_GETDATA(ONOFF,m_sleephead+1)==1)//找到一个已关闭的模块
																				 {
																					      sleepdlay=100;
																					      sleepStatus=4;//将当前设为休眠模式								                        
											                          return;
																				 }
																				 else
																				 {      
																					      //gSecondSleepTimer=0;
																					      sleepReduceModuleDalay--;
																					      if(sleepReduceModuleDalay==0)
																								{sleepStatus=0;}	
																					      return;
																				 }
									
								}										
									
					 
					} 
					else if(m_sleepTurnPeriodCount==0)//轮换
				  {
								        if(m_sleeponff==0)
											 {
		 
																	 									 	 
																	 m_sleeponff=1;
																	return;
													}
                       else if(m_sleeponff==1)	
											 {	
												          m_sleephead++;//开它的下一个
														                if(m_sleephead==m_pMinfo->MoudleMaxCount) m_sleephead=0;
														                 
														                 if(_GETDATA(MODULETYPE,m_sleephead)==ACDC)   
																						{

																							 SetModuleData(m_sleephead+1,SET_ONOFF,0);//开机
																							 m_sleeponff=3;//进入延迟，等待模块开机稳定输出
																               m_onoffcount=254;//等待周期
																						 }
																						 else
																						 {
																							  m_sleeponff=3;//进入延迟，等待模块开机稳定输出
																                m_onoffcount=1;//等待周期
																						 }
														

                               return ;				
											 
							 }
							 	       else if(m_sleeponff==2)
								       {														
														                       if(m_sleeptail==m_sleephead)//关机时头不能等于尾,结束本次休眠
																									 {
																										    m_sleepBattTest=0;
										                                    m_sleepBattTestTimeCount=0;
										                                  	sleepStatus=5;
																												m_sleepTurnPeriodCount=m_pSysPara->gsleepTurnPeriod*3600;
						                                                //休眠轮换赋值,提前进入非轮换状态，以进入sleepStatus5
															                       return ;	
																									 }
                                            if(_GETDATA(MODULETYPE,m_sleeptail)==ACDC)//整流模块才执行操作,否则查找下一个
														                 {
			
																							    SetModuleData(m_sleeptail+1,SET_ONOFF,1);//关机
												                           m_sleeponff=4;
															                     m_onoffcount=50;
																						 }
																						 else
																						 {
																							   m_sleeponff=4;
															                    m_onoffcount=1;
																						 }
															
                               return ;	 
									}
									     else if(m_sleeponff==3)
								       {

											 if(_GETDATA(ONOFF,m_sleephead)==0)//
												{
														
															m_onoffcount--;
													 if(m_onoffcount==0)  
													 { 
														 m_sleeponff=2;//等待开启成功后，将要进入的状态	
													 }																	 
																							 
												}
												else //开启失败，返回1继续开下一下
												{
															m_onoffcount--;
													 if(m_onoffcount==0)  
													 {
															 m_sleeponff=1;
													 }
													
												}
																			 
										 return;
								 } 
					 
					 
					 
					 
					 
		                   else if(m_sleeponff==4)
											 {
												  if(_GETDATA(ONOFF,m_sleeptail)==1)//
															{
																	m_sleeponff=5;//等待结束后，将要进入的状态
																  sleepdlay=150;
															    
                                          if(m_sleeptail==m_pMinfo->MoudleMaxCount-1) 
																						       m_sleeptail=-1;
																       u8 i;
																 
														              for(i=m_sleeptail+1;i<m_pMinfo->MoudleMaxCount;i++)//查找有效的模块
                                           {		

																						 
																							 if((((u32)1<<i)&m_pMinfo->ModuleCommStatus)!=0)
																							 {
																									 if(_GETDATA(ONOFF,i)==0)//找到下一个正在关机的模块
																									 {
																										  m_sleeptail=i;
																											break;
																										
																									 }
																							 }
																						}	
																					  if(i==m_pMinfo->MoudleMaxCount) 
																						{
																							for(i=0;i<m_pMinfo->MoudleMaxCount;i++)//从队列头开始查找
																								 {		

																									 
																										 if((((u32)1<<i)&m_pMinfo->ModuleCommStatus)!=0)
																										 {
																												 if(_GETDATA(ONOFF,i)==0)//找到下一个正在关机的模块
																												 {
																														m_sleeptail=i;
																														break;
																													
																												 }
																										 }
																									}	
																						}
																										 
											        }
															else
															{
																    m_onoffcount--;
																 if(m_onoffcount==0) //关闭失败，超时，返开2继续关下一个 
											           {
																	   m_sleeponff=2;
																	   if(m_sleeptail==m_pMinfo->MoudleMaxCount-1) 
																			          m_sleeptail=-1;
																	          u8 i;
														              for(i=m_sleeptail+1;i<m_pMinfo->MoudleMaxCount;i++)//查找有效的模块
                                           {														
																							 if((((u32)1<<i)&m_pMinfo->ModuleCommStatus)!=0)
																							 {
																									 if(_GETDATA(ONOFF,i)==0)//找到下一个正在关机的模块
																									 {
																										  m_sleeptail=i;
																											break;
																										
																									 }
																							 }
																						}	
                                          if(i==m_pMinfo->MoudleMaxCount) 
																					 {
																							for(i=0;i<m_pMinfo->MoudleMaxCount;i++)//从队列头开始查找
																								 {		

																									 
																										 if((((u32)1<<i)&m_pMinfo->ModuleCommStatus)!=0)
																										 {
																												 if(_GETDATA(ONOFF,i)==0)//找到下一个正在关机的模块
																												 {
																														m_sleeptail=i;
																														break;
																													
																												 }
																										 }
																									}	
																						}																					 
																	 
																	 
																	 
																	
																 }
																
															}
															return ;	
											 }
											else if(m_sleeponff==5)//关闭模块后，等待计算限流，稳定输出
											 {
												     sleepdlay--;
						                if(sleepdlay==0)
														{
															m_sleeponff=1;
															m_sleepTurnPeriodCount=m_pSysPara->gsleepTurnPeriod*3600;
	
												        //休眠轮换赋值,提前进入非轮换状态，以进入sleepStatus5//更新轮换周期
														}
														return ;	
											 }			
				 }
	     }//电池周期检测
	}
  else//gSleepOnoff==0//禁止休眠
	{      
		      m_sleepPeriodCount=0;
		      m_sleephead=ModuleOnlineMessage[2]-1;
		      m_sleeptail=0;
           m_sleepBattTest=0;
		    
		    if(m_pSysData->mflag.gsleepSucceedFlag==1)//休眠成功时
			 {
						 sleepStatus=0;
						 m_pSysData->mflag.gsleepSucceedFlag=0;
				     m_sleepLastFlag=0;
						 count=0;
					  	minCount=0;
				     SetModuleData(BROADCAST,SET_ONOFF,0);//开机
						
					}
	  }
	
}

void Monitor::ChargeConversionAndSleepOnSec(void)//每秒设用本函数一次
{
	static u8 delaystar=5;
	if(delaystar>0)
	 delaystar--;
	else if(delaystar==0)
	{
		m_pflag->genableTimeFlag=1;
	}
		
	
	if(m_workStatusModeFlag==TEST_MOD)
	{
		if(m_TimeoutCount>0)
		 m_TimeoutCount--;//测试时长，以秒为单位,最长计数为65536s
	}
	
	
	if(m_waitfordalay==1)//浮充转均充启动延时，均充转浮充结束延时
	{
		 if(m_waitTimeOut>0)
		  m_waitTimeOut--;//将分钟转秒为计算
	}
	
	
	
	
	if(m_workStatusModeFlag==EQUAL_MOD)
	{
		  if(m_TimeoutCount>0)
			 m_TimeoutCount--;//最大均充延时计数，以s钟为单位
		
		
	}
	
	
	
	if(m_workStatusModeFlag==FLOAT_MOD)
	{
		 if(m_pSysPara->gAutoPeriod>0)//周期均充使能状态下加秒
		 {
			 
			 if(m_Autobootcount>0)
			  m_Autobootcount--;//自动均充周期计数，以秒为单位

		 }

			 
		
	
		 if(m_pSysPara->gtestPeriodEnable==1)//周期测试使能状态下加秒
		 {
    	   if(m_testPeriodCount>0)
				 m_testPeriodCount--;//测试周期计数，以秒为单位
			 
		 }

			 
		
	}
	
		if((m_pSysPara->gSleepOnoff==1)&&(m_pSysData->mflag.ghadbattflag==1))
		{
						if(m_sleepBattTestTimeCount>0)//拉低电压，测试电池是否存计数
							m_sleepBattTestTimeCount--;
			
			     if(m_sleepPeriodCount>0)//休眠测试周期
							{
								m_sleepPeriodCount--;
							}
			
							
			     if(m_sleepLastFlag==1)//达到休眠最优状态
							{
								if(m_sleepTurnPeriodCount>0)
								{
									m_sleepTurnPeriodCount--;//模块休眠周期轮换计数
								}
							}	
							
							
			
			
		}
	

		
		
		if(pgSysPara->gcheckBatt==1)
		{
			   if(m_battdeletectcount>0)
				 {
					 m_battdeletectcount--;
				 }
				 
				 
				 if(m_batttestcount>0)
				 {
					  m_batttestcount--;
				 }
		}
	
	
}
