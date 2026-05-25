#include "battery.h"

BattCapacity gbattCap;
BattCapacity *pbattCap=&gbattCap;


BattCapacity::BattCapacity()
{
}

/**************************************************************************************
	1.函数：Init
	2.功能：初始化成员变员
	3.变量说明：
	4.返回值：代表当前状态+异常
****************************************************************************************/


void BattCapacity::Init(ModuleManage &pmodulemange)
{


//SOC = 10000;					//电池剩余容量 0.01%
LastChargeState = 0;
reSetCap=0;
TotalDisChagerTime=0;	
LastDisChagerTime=0;
BattCurrentLast = 0;	//上一轮容量计算时的电池电流 0.1A
	
//Capacity =(int64_t)gSetBattC *10*3600*1000 ;//gSetBattC Ah= gSetBattC *10(0.1Ah) = gSetBattC * 10 *3600 (0.1As) = gSetBattC * 10 *3600 *1000 (0.1Ams)
	 pSOC=&(*pmodulemange.ppsysData)->battSoc;
	*pSOC= 10000;	
psetBattC=&(*pmodulemange.ppsysPara)->gSetBattC;
pI=&(*pmodulemange.ppsysData)->battTtotalI;
preBattC=*psetBattC;//	保存初始电池容量
Capacity =(int64_t)*psetBattC*3600; //注为计算百分比方便少乘10000
CapacityNow = Capacity*10000;		//算法属性：当前保有电量 (0.1Ams) 
	
totaldisChargeCap=0;

TimeStamp1 = 0;	//时间属性：时间戳，单位：ms
IntervalTime = 0;	//时间属性：记录主控函数被调用时间间隔，单位：ms


   (*pmodulemange.ppBattManage)->preSetCap=&reSetCap;
   (*pmodulemange.ppBattManage)->pdisChargeCap=&totaldisChargeCap16;         //上次放电电量
   (*pmodulemange.ppBattManage)->pdisChargeTime=&TotalDisChagerTime;         //上次放电时间
	 (*pmodulemange.ppBattManage)->ptotalpdisChargeCap=&totaldisChargeCap32;   //累计放电电量
	 (*pmodulemange.ppBattManage)->ptotalpdisChargeCap=&TotalDisChagerTime_min;//累计放电时间

   hadbatt=&(*pmodulemange.ppsysData)->ghadBattFlagStatus;
    
}


BattCapacity::~BattCapacity()
{
}


/**************************************************************************************
	1.函数：Control
	2.功能：主控制函数，供系统定时/不定时访问
	3.变量说明：
	4.返回值：代表当前状态+异常
****************************************************************************************/
char BattCapacity::Update()
{
	u8 CurrChargeState;
	

	
	if(*hadbatt!=2){ *pSOC=0; return 0;}//发现电池不存在，不计算容量
	
		if(*psetBattC<=0) return 0;
	
  if((	reSetCap==1)||(preBattC!=*psetBattC))
	{  
		 preBattC=*psetBattC;
		  reSetCap=0;
		 //Capacity =(int64_t)gSetBattC *10*3600*1000 ;//gSetBattC Ah= gSetBattC *10(0.1Ah) = gSetBattC * 10 *3600 (0.1As) = gSetBattC * 10 *3600 *1000 (0.1Ams)
		 Capacity =(int64_t)*psetBattC*3600; //注为计算百分比方便少乘10000
     CapacityNow = Capacity *10000;		//算法属性：当前保有电量 (0.1Ams)
	}
  	//u32 TaskTick
	u32 TimeStamp =xTaskGetTickCount();
	if (TimeStamp >= TimeStamp1)
	{
		IntervalTime = TimeStamp - TimeStamp1;	//读取时间戳
		TimeStamp1 = TimeStamp;
	}
	else//处理计数器溢出
	{
	
		 IntervalTime = 0xFFFFFFFF- TimeStamp1+TimeStamp+1;
		 TimeStamp1 = TimeStamp;
	}
	
	   It=(s32) ((*pI + BattCurrentLast) / 2 * IntervalTime);
	   CapacityNow += It;
	
			if(CapacityNow<0) CapacityNow=0;
	    if((CapacityNow/10000)>Capacity) CapacityNow=Capacity*10000;
      *pSOC = CapacityNow/Capacity;//Capacity少乘10000
	     if( It<0)
			 {
				 It*=-1;
				 totaldisChargeCap+=It;
				 
				 totaldisChargeCap16=(u32)(totaldisChargeCap/(360*10000));//0.1AH
				 
				 
			 }
	
	
	
	  if(*pI>0)
		{CurrChargeState=BATT_IN;}//充电状态
	  else
		{CurrChargeState=BATT_OUT;}//放电状态
	  
           if(CurrChargeState==BATT_OUT)//当前为放电状态
					 {						
								LastDisChagerTime+=IntervalTime;//单位为ms，累加单次放电时长
					 }
					 else if(CurrChargeState==BATT_IN)//当前为充电状态
					 {
						    if(LastChargeState==BATT_OUT)//上一统计为充电状态
								{
									
									
										totaldisChargeCap32+=totaldisChargeCap16;
									
									  totaldisChargeCap=0;
									  
									  TotalDisChagerTime_min+=LastDisChagerTime/60000;
									
									if(LastDisChagerTime>=300000)//若上次放电时长大于等于5分钟
									{ 
										
									  TotalDisChagerTime+=LastDisChagerTime;//累加总放电时长
									}
									
								
									
									
									   LastDisChagerTime=0;
								}
					 }
					 
	         
	
		   
	
	
	
	
	
	
	  BattCurrentLast=*pI;
		LastChargeState=CurrChargeState;


return 0;
}


void BattCapacity::ClearTotatleDisChagerTime(void)
{
	   LastDisChagerTime=0;
	   TotalDisChagerTime=0;
}

void BattCapacity::ReSetCap(void)
{
	  reSetCap=1;
	  ClearTotatleDisChagerTime();
}


