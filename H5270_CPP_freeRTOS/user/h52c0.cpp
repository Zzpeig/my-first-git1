#include "h52c0.h"
#include "DiDo.h"
#include "i2c.h"
#include "RTC.h"
#include "user.h"
#include "ParaData.h"

h52c0 *pgh52c0;

u16 m_yh[6];
u16 m_yl[6];
u32 m_xh[6];
u32 m_xl[6];
//u16 m_AD17h[6];
//u16 m_AD17l[6];



h52c0::h52c0(void)
{ 
}


void h52c0::Init(void)
{ u8 i,adflag[2]={0};
	  pgh52c0=this;
		m_do._doData=0;
		m_di._diData=0;
	  m_do._doBit.output8=1;
	  LED2_ON//电源指示灯
	readI2C(AD_PARA, adflag, 2);
	if(*((u16 *)adflag)==0xa5a5)
	{
		 for(i=0;i<6;i++)
			{
			 readI2C(AD_PARA+2+i*12, (u8 *)&m_yh[i], 2);//m_yh[i]=5100;
			 readI2C(AD_PARA+4+i*12, (u8 *)&m_xh[i], 4);//m_xh[i]=2553;
			 readI2C(AD_PARA+8+i*12, (u8 *)&m_yl[i], 2);//m_yl[i]=0;
			 readI2C(AD_PARA+10+i*12, (u8 *)&m_xl[i], 4);//m_xl[i]=1649;

			}
		
	}
	else{
			for(i=0;i<6;i++)
					{
					 m_yh[i]=5350;
					 m_yl[i]=0;
					 m_xh[i]=163826;
					 m_xl[i]=0;
					}
				}
	
//				   m_yh[3]=5350;
//					 m_yl[3]=0;
//					 m_xh[3]=163826;
//					 m_xl[3]=0;
	  AdcInit();
				m_xl[5]=45840;
				m_xh[5]=93230;
				m_yl[5]=0;
				m_yh[5]=3000;
				
	
}


h52c0::~h52c0(void)
{
}

void h52c0:: setdo(INT8 _No)
{INT16 tmp=1;
	m_do._doData=m_do._doData|(tmp<<_No);
}
void h52c0:: clrdo(INT8 _No)
{
	INT16 tmp=1;
	m_do._doData=m_do._doData&(~(tmp<<_No));

}

void h52c0:: portOntick(void)
{  
	
	    if(m_do._doBit.output0)
				OC6_ON
	    else
				OC6_OFF
			
			 if(m_do._doBit.output1)
				OC7_ON
	    else
				OC7_OFF
			
			if(m_do._doBit.output2)
				OC8_ON
	    else
				OC8_OFF
	   
	   if(m_do._doBit.output3)
				OC9_ON
	    else
				OC9_OFF
			
			
			if(m_do._doBit.output4)
				OC10_ON
	    else
				OC10_OFF
	
			
				if(m_do._doBit.output5)
				OC11_ON
	    else
				OC11_OFF
			
			
//			if(m_do._doBit.output7)
//				BEE_ON
//	    else
//				BEE_OFF
			
			
				if(m_do._doBit.output8)
				Relayer0_ON
	    else
				Relayer0_OFF
			
				if(m_do._doBit.output9)
				Relayer1_ON
	    else
				Relayer1_OFF
			
			
				if(m_do._doBit.output10)
				Relayer2_ON
	    else
				Relayer2_OFF
			
				if(m_do._doBit.output11)
				Relayer3_ON
	    else
				Relayer3_OFF
			
			
				if(m_do._doBit.output12)
				Relayer4_ON
	    else
				Relayer4_OFF
			
			
				if(m_do._doBit.output13)
				Relayer5_ON
	    else
				Relayer5_OFF
			
//				if(m_do._doBit.output14)
//				LED1_ON
//	    else
//				LED1_OFF
			
//				if(m_do._doBit.output15)
//				LED2_ON
//	    else
//				LED2_OFF
			
			
			
			
			if(READ_DI0==Bit_SET)
			{
				m_di._diBit.input0=1;
			}
			else{
				m_di._diBit.input0=0;
			}
			
			
			if(READ_DI1==Bit_SET)
			{
				m_di._diBit.input1=1;
			}
			else{
				m_di._diBit.input1=0;
			}
			
			if(READ_DI2==Bit_SET)
			{
				m_di._diBit.input2=1;
			}
			else{
				m_di._diBit.input2=0;
			}
			
			if(READ_DI3==Bit_SET)
			{
				m_di._diBit.input3=1;
			}
			else{
				m_di._diBit.input3=0;
			}
			
				if(READ_DI4==Bit_SET)
			{
				m_di._diBit.input4=1;
			}
			else{
				m_di._diBit.input4=0;
			}
			
			
				if(READ_DI5==Bit_SET)
			{
				m_di._diBit.input5=1;
			}
			else{
				m_di._diBit.input5=0;
			}
			
				if(READ_DI6==Bit_SET)
			{
				m_di._diBit.input6=1;
			}
			else{
				m_di._diBit.input6=0;
			}
	
				if(READ_DI7==Bit_SET)
			{
				m_di._diBit.input7=1;
			}
			else{
				m_di._diBit.input7=0;
			}
			
				if(READ_DI8==Bit_SET)
			{
				m_di._diBit.input8=1;
			}
			else{
				m_di._diBit.input8=0;
			}
			
				if(READ_DI9==Bit_SET)
			{
				m_di._diBit.input9=1;
			}
			else{
				m_di._diBit.input9=0;
			}
			
			
				if(READ_DI10==Bit_SET)
			{
				m_di._diBit.input10=1;
			}
			else{
				m_di._diBit.input10=0;
			}
	
				if(READ_DI11==Bit_SET)
			{
				m_di._diBit.input11=1;
			}
			else{
				m_di._diBit.input11=0;
			}
}


//void h52c0:: AdcInit(void)
//{
//	AdcInit();
//}
//void h52c0:: StartAdc(void)
//{
//		StartAdc();
//}
float b1;
float k;
//float test1;
void h52c0:: ad_calibration(u8 ch)
{
	
	
	if(m_xh[ch] == m_xl[ch])return ;
	k=(float)(m_yh[ch] -m_yl[ch])/(float)(m_xh[ch]-m_xl[ch]);
  b1=m_yh[ch]-k*m_xh[ch];
	
	     //test1=AD_channel[ch]*k+b1;
	     m_result[ch]=AD_channel[ch]*k+b1;
	
	if( m_result[0]<0)m_result[0]=0;
	if( m_result[1]<0)m_result[1]=0;
}


u32 W100ms[2]={0,0};


u8 ghumi;//湿度值 
 
void h52c0::  GetAdc(void)
{u8  i;
	   ReadADCResult();
	for(i=0;i<6;i++)
	ad_calibration(i);
	
	
	if(enableTimeFlag==0) return ;
	
	for(i=0;i<2;i++)
	{
		if(gsetZore[i]==1) continue;//若该通道处于禁用状态，不计算电量，直接跳过
		W100ms[i]+=(m_result[3]*m_result[i]/1000);
		
		  gpEnergy_100Wh[i]+=W100ms[i]/3600000;    //累计满36000 W100ms  WH加1   1WH=36000W100ms=>100WH=100*36000W100ms
		  W100ms[i]=W100ms[i]%3600000;
		

		
	}
	//湿度传感器数据换算
	
//	if((m_result[5]>=885)&&(m_result[5]<1383))
//	{
//		 ghumi=20;
//	}
//	else if((m_result[5]>=1383)&&(m_result[5]<1744))
//	{
//		ghumi=30;
//	}
//	else if((m_result[5]>=1744)&&(m_result[5]<2011))
//	{
//		ghumi=40;
//	}
//	else if((m_result[5]>=2011)&&(m_result[5]<2220))
//	{
//		ghumi=50;
//	}
//	else if((m_result[5]>=2220)&&(m_result[5]<2412))
//	{
//		ghumi=60;
//	}
//  	else if((m_result[5]>=2412)&&(m_result[5]<2589))
//	{
//		ghumi=70;
//	}
//	else if((m_result[5]>=2589)&&(m_result[5]<2771))
//	{
//		ghumi=80;
//	}
//	else if(m_result[5]>=2771)
//	{
//		ghumi=90;
//	}
//	else
//	{
//		ghumi=0;
//	}		

     
	 ghumi=(m_result[5]-885)/27+20;
	 if(ghumi>100) ghumi=60;



}

u8 saveEnergyOnSaveFlag=0;
u16 EnergyWriteConunt=0;
u16 EnergyDayWriteConunt=0;
u8 gGetACEnergy=0;
u8 gGetDCEnergy=0;
//#define ENERGY_DATA_START 0x3800
//#define ENERGY_DATA  ENERGY_DATA_START+4
//#define ENERGY_90DAY_DATA_START 0x0
//#define ENERGY_90DAY_DATA  ENERGY_90DAY_DATA_START+4
//#define BATT_TEST_DATA_START 5120
//#define BATT_TEST_DATA  BATT_TEST_DATA_START+4
extern uTIME gtestStarTimer;
extern uTIME gtestStopTimer;
extern u8 gtestSaveFlag;
u8 gbattTestCount=0;

void h52c0::SaveEnergyOnTick(void)
{
	u16 *ptmp= (u16*)(&gpEnergy_100Wh[0]);
	
	
	BKP_WriteBackupRegister(BKP_DR11,ptmp[0]);
	BKP_WriteBackupRegister(BKP_DR12,ptmp[1]);
	    
    	ptmp= (u16*)(&gpEnergy_100Wh[1]);
	BKP_WriteBackupRegister(BKP_DR13,ptmp[0]);
	BKP_WriteBackupRegister(BKP_DR14,ptmp[1]);
	
	
	
	    if(gtestSaveFlag==1)//电池测试记录共10条
			{u16 flag=0;
				  gtestSaveFlag=0;
				    readI2C2(BATT_TEST_DATA_START,(u8 *)&flag,2);
				     if(flag!=0x5A5A)
							{   flag=0x5A5A;
								  writeI2C2(BATT_TEST_DATA_START,(u8 *)&flag,2);//作第一次记录标记
							}
							
							  writeI2C2(BATT_TEST_DATA +0+gbattTestCount*10,(u8 *)&gtestStarTimer,4);
							  writeI2C2(BATT_TEST_DATA +4+gbattTestCount*10,(u8 *)&gtestStopTimer,4);
							  writeI2C2(BATT_TEST_DATA +8+gbattTestCount*10,(u8 *)&pmonitor->m_vailDischarge2,2);
							     gbattTestCount++;
							   if(gbattTestCount>=10)
									  gbattTestCount=0;
							  writeI2C2(BATT_TEST_DATA_START +2,(u8 *)&gbattTestCount,2);
							
							
			}
	
	
	
	
	
	
	
	
	
	
			if((gTimer.Bits.min==53)&&(gTimer.Bits.hour ==23))
			{
				 gGetACEnergy=1;//去获取交流电量
			}
				if((gTimer.Bits.min==54)&&(gTimer.Bits.hour ==23))
			{
				 gGetDCEnergy=1;//去获取直流电量
			}


			     if(gTimer.Bits.day==gGetEnergyDay)
			     {
						 
						 
						 if((gTimer.Bits.min==56)&&(gTimer.Bits.hour ==23))
							{		
								saveEnergyOnSaveFlag=1;
							}
	
						 
						 if((gTimer.Bits.min==57)&&(gTimer.Bits.hour ==23))
						 {
							 
							 if(saveEnergyOnSaveFlag==1)
							 {  
								 saveEnergyOnSaveFlag=0;
									 u16 flag=0;
										readI2C(ENERGY_DATA_START,(u8 *)&flag,2);
										if(flag!=0x5A5A)
										{   flag=0x5A5A;
												 writeI2C(ENERGY_DATA_START,(u8 *)&flag,2);//作第一次记录标记
										}

												 writeI2C(ENERGY_DATA+0+48*EnergyDayWriteConunt,(u8 *)&gTimer,4);//写入当前时间
												 writeI2C(ENERGY_DATA+4+48*EnergyDayWriteConunt,(u8 *)&pgACmointor->st_totalenergy,4);//写入交流电能
												 writeI2C(ENERGY_DATA+8+48*EnergyDayWriteConunt,(u8 *)&gpEnergy_100Wh[0],40);
							
																		EnergyDayWriteConunt++;
																		if(EnergyDayWriteConunt==48) 
																		{
																			EnergyDayWriteConunt=0;//总共存48个月	
																		}
																	 writeI2C(2+ENERGY_DATA_START,	(u8 *)&EnergyDayWriteConunt,2);
																//BKP_WriteBackupRegister(BKP_DR16, EnergyDayWriteConunt);
								}
																		
																
	
	
            }
					}
 
	
	

	if((gTimer.Bits.min==58)&&(gTimer.Bits.hour ==23))
	{		
		saveEnergyOnSaveFlag=1;
	}
	
	
	
	 if((gTimer.Bits.min==59)&&(gTimer.Bits.hour ==23))
	 {
		   if(saveEnergyOnSaveFlag==1)
			 {
				  saveEnergyOnSaveFlag=0;
				 u16 flag=0;
				 
				 readI2C2(0,(u8 *)&flag,2);
				 if(flag!=0x5A5A)
				 { 
					 flag=0x5A5A;
				   writeI2C2(ENERGY_90DAY_DATA_START,(u8 *)&flag,2);
				 }
				 
				 writeI2C2(ENERGY_90DAY_DATA+EnergyWriteConunt*48+0,(u8 *)&gTimer,4);//写入存诸时间
				 writeI2C2(ENERGY_90DAY_DATA+EnergyWriteConunt*48+4,(u8 *)&pgACmointor->st_totalenergy,4);//写入用户电量
				 writeI2C2(ENERGY_90DAY_DATA+EnergyWriteConunt*48+8,(u8 *)&gpEnergy_100Wh[0],40);
				 
				   EnergyWriteConunt++;
				 if(EnergyWriteConunt==90)  //每天存入24条，共存保存最
				 {
					 EnergyWriteConunt=0;
				 }
				 
		        writeI2C2(ENERGY_90DAY_DATA_START+2,(u8 *)&EnergyWriteConunt,2);//写入位置
         
				    
			 }
	 }
		
}

void h52c0::GetEnergyOnBackupRegister(void)
{
	u16 *ptmp= (u16*)(&gpEnergy_100Wh[0]);
	
	ptmp[0]=BKP_ReadBackupRegister(BKP_DR11);
  ptmp[1]=BKP_ReadBackupRegister(BKP_DR12);
	
	    	ptmp= (u16*)(&gpEnergy_100Wh[1]);
	ptmp[0]=BKP_ReadBackupRegister(BKP_DR13);
	ptmp[1]=BKP_ReadBackupRegister(BKP_DR14);
//	EnergyWriteConunt=BKP_ReadBackupRegister(BKP_DR15);	
//	EnergyDayWriteConunt=BKP_ReadBackupRegister(BKP_DR16);	
}



void h52c0:: writeI2C(u16 nAddr, u8* pDat, u16 nLen)
{
	taskENTER_CRITICAL();
	I2C_24CXX_Write(nAddr, pDat, nLen);
	taskEXIT_CRITICAL();
}
void h52c0:: readI2C(u16 nAddr, u8* pDat, u16 nLen)
{
	taskENTER_CRITICAL();
	I2C_24CXX_Read(nAddr, pDat,  nLen);	
	taskEXIT_CRITICAL();
}


void h52c0:: writeI2C2(u16 nAddr, u8* pDat, u16 nLen)
{
	taskENTER_CRITICAL();
	I2C_24CXX_Write2(nAddr, pDat, nLen);
	taskEXIT_CRITICAL();
}
void h52c0:: readI2C2(u16 nAddr, u8* pDat, u16 nLen)
{
	taskENTER_CRITICAL();
	I2C_24CXX_Read2(nAddr, pDat,  nLen);
  taskEXIT_CRITICAL();	
}


KeyStats h52c0::ScanKey(void)
{
	KeyStats _vkey=KEY_NONE;
	//static u8 keyCount[4]={0};
	static KeyCtrl keyCtrl[4]={0};

if(keyCtrl[0].presskey<1)	
{
	if(GPIO_ReadInputDataBit(GPIOD,GPIO_Pin_11) == 0 )	 //按下OK键
	 {	
	           keyCtrl[0].presskey++;
				
	 }
	 else
	 {
		  keyCtrl[0].presskey=0;
	 }
 }
else
{
	
	if(GPIO_ReadInputDataBit(GPIOD,GPIO_Pin_11) ==1 )	 //释放OK键触发
	 {	
	           _vkey=KEY_ENTER;
		          keyCtrl[0].presskey=0;
				
	 }
	 
	
}

if(keyCtrl[1].presskey<1)	
{
	if(GPIO_ReadInputDataBit(GPIOD,GPIO_Pin_12) == 0 )	 //按下下键
	 {	
	           keyCtrl[1].presskey++;
				
	 }
	 else
	 {
		  keyCtrl[1].presskey=0;
	 }
 }
else
{
	
	if(GPIO_ReadInputDataBit(GPIOD,GPIO_Pin_12) ==1 )	 //释放下键触发
	 {	
	           _vkey=KEY_DOWN;        
				     keyCtrl[1].presskey=0;
	 }
	 
	 			 keyCtrl[1].keyConut++;
			 if(keyCtrl[1].keyConut==10)//按下连继按键触发
			 {
				 _vkey=KEY_DOWN;
				 keyCtrl[1].keyConut=0;
			 }

	 
	
}


if(keyCtrl[2].presskey<1)	
{
	if(GPIO_ReadInputDataBit(GPIOD,GPIO_Pin_13) == 0 )	 //按下上键
	 {	
	           keyCtrl[2].presskey++;
				
	 }
	 else
	 {
		  keyCtrl[2].presskey=0;
	 }
 }
else
{
	
	if(GPIO_ReadInputDataBit(GPIOD,GPIO_Pin_13) ==1 )	 //释放上键触发
	 {	
	           _vkey=KEY_UP;
				     keyCtrl[2].presskey=0;
	 }
	 
			 keyCtrl[2].keyConut++;
			 if(keyCtrl[2].keyConut==10)//按下连继按键触发
			 {
				 _vkey=KEY_UP;
				 keyCtrl[2].keyConut=0;
			 }
	 
	
}


if(keyCtrl[3].presskey<1)	
{
	if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_0) == 0 )	 //按下ESC键
	 {	
	          keyCtrl[3].presskey++;
				
	 }
	 else
	 {
		 keyCtrl[3].presskey=0;
	 }
 }
else
{
	
	if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_0) ==1 )	 //释放ESC键触发
	 {	
	           _vkey=KEY_ESC;
				     keyCtrl[3].presskey=0;
	 }
	 
	
}





	 
	return _vkey;

}









