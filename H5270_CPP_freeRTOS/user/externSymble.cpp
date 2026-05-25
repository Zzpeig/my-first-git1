//外部变量引用
#include "stm32f10x.h"




#include"Screen.h"//所引用外部变量
Item * pMainMenu=NULL;//主菜单页
Item * pDCDMenu=NULL;//首页

Item * pdisPlayItem=NULL;
 
 
Item *pPASSWORD;
u8 delayPassWord;
u16 passWord=0x2FBD;
u8 ctrl_bee;
u8 gscreensleep;


//u8 gcourrentWorkStatus;
u8 glimitflag;     //限流标志

//u8 gAcFlag=1;       //交流有电标志

u8 gmoduleInputLowV;  //模块输入低压


u8  TPaddr;//模块解绑地址
u8 gCustom[17];//用户ID
u8 gsSN[17];//系统序列号
u8 gmoduleSN[17];//模块序列号


u16  alarmtail[6]={0xffff,0xffff,0xffff,0xffff,0xffff,0};//交流瓶，直流瓶，系统，模块，用户配电，队列总（尾指针）
u16  alarmhead[6]={0xffff,0xffff,0xffff,0xffff,0xffff,0};//交流瓶，直流瓶，系统，模块，用户配电，队列总（头指针）

u16  recordAlarmCount=0;// 第一个表示当显示告警记示位置，第二个表示E2ROM中，告警最大记示数
u16  EnergyDataWriteConunt=0;
u16  EnergyDataWriteConunt90=0;
u16 gbattTestCount=0;
//u16 gMaxModuleCurr;

//自动加载参数区
//*************************工作参数**********************************


//双字节参数
//u16 gSetfloatV=5350;           //浮充电压        54V
//u16 gsafedisV=4900;           //错峰安全放电电压      48V
//u16 galarmRecordMax=0;
//u16 genergyDateRecordMax=0;
//u16 gdisBattRecordMax=0;
//u16 genergyDateRecord90Max=0;
//u16 gRateCurr=110;              //模块限流点

//////单字节参数
//u8  gAutoBootEnable=0;       //自动均充使能      禁能
//u8  gPeakShaveOnoff=0;         //削峰使能        禁能


u8 EndParaData=0xFF;//参数结束







