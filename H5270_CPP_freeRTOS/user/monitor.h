#ifndef  __MONITOR_H
#define  __MONITOR_H


#include "myqueue.h"
#include "commondata.h"
#define I10 10
class Monitor
{
	
public:	
	
u8 m_workMode;
MonitorStatus m_workStatusModeFlag;



 u16 m_battlimit;



  u16 m_starEualI;
  u16 m_stopEualI;


  u16 m_vailDischarge;
  u16 m_saveDischarge;

   BattCapManage * m_pbatt;


  
s8 m_sleephead;
s8 m_sleeptail;
s8 m_addr_down;

	MonitorFlag *m_pflag;




u8 m_limitBattDischargeflag;
u8 m_waitfordalay;	
u8 m_nolimitIflag;

u8 m_sleepLastFlag;

u8 m_sleeponff;

u8 m_sleepBattTest;
u8 m_onoffcount;
u8 m_batttestcount;

u16 m_waitTimeOut;
u16 m_TimeoutCount;

u32 m_Autobootcount;
u32 m_testPeriodCount;
u32 m_sleepTurnPeriodCount; 

u16 m_sleepBattTestTimeCount;
u16 m_sleepPeriodCount;
u16 m_battdeletectcount;

SysPara *m_pSysPara;

MonitorData *m_pSysData;
 ModuleCtrl *m_pModulectrl;//Ä£¿é¿ØÖÆ
 ModuleData *m_pmoduledata;
 ModuleInfo *m_pMinfo;

Monitor();
~Monitor();	
void Init(ModuleManage & rmodulemange);
void MonitorOnTick(void);
void ChargeConversion(void);
void ChargeConversionAndSleepOnSec(void);

void getBattDischageSOC(u32 tick);
void LimitI(void);
void Sleep(void);
void SetVPara(void);

void  SetModuleData(u8 sn,u8 cmd,u32 act);


};





#endif 
