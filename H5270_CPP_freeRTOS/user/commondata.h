#ifndef  __MODULE_DATA_H
#define  __MODULE_DATA_H

#include "stm32f10x.h"

#define VOLTAGE  0
#define CURRENT        VOLTAGE+2
#define VOLTAGE_AC     CURRENT+2
#define CURRENT_AC     VOLTAGE_AC+2
#define FREQUENCY      CURRENT_AC+2
#define TEMP           FREQUENCY+2
#define LIMITCURRENT   TEMP+2
//后面为单字节
#define WRANNING          LIMITCURRENT+2
#define LIMIT_CURR_STATUS WRANNING+1
#define PHASEPOSITION     LIMIT_CURR_STATUS+1
#define ONOFF             PHASEPOSITION+1
#define MODULETYPE        ONOFF+1
#define MODULE_RATE_I     MODULETYPE+1
#define MODULE_EFFICIEN   MODULE_RATE_I+1
#define MODULE_TP         MODULE_EFFICIEN+1


#define _GETDATA(x,y) getData((u8 *)m_pmoduledata,x,y,sizeof(ModuleData),MODULE_NUM)
#define _SETDATA(x,y,z) setData((u8 *)m_pmoduledata,x,y,sizeof(ModuleData),MODULE_NUM,z)
#define _GETBUFFADDR(x,y) getDataAddr((u8 *)m_pmoduledata,x,y,sizeof(ModuleData),MODULE_NUM)
	
#define _GETBUF16(x)   *(u16 *)& x

#define GETDATA(x,y) getData((u8 *)gmoduledata,x,y,sizeof(ModuleData),MODULE_NUM)
#define SETDATA(x,y,z) setData((u8 *)gmoduledata,x,y,sizeof(ModuleData),MODULE_NUM,z)
#define GETBUFFADDR(x,y) getDataAddr((u8 *)gmoduledata,x,y,sizeof(ModuleData),MODULE_NUM)

typedef enum
{
   FLOAT_MOD=0,        //浮充
   EQUAL_MOD,      //均充
   TEST_MOD,   //测试
	 MOD_NONE,   //无
	 BAT_DET, //电池监测
	 PEAK_MOD,
	// MOD_NONE  //无
} MonitorStatus ;

typedef enum
{
	JG = 0,
	TY
} SmartSwitchType;

//系统参数定义
#pragma pack(push,2)
typedef struct
{
  //双字节参数
		u16 gSetfloatV;            //浮充电压              54V
	  u16 gSetequalV;            //均充电压              56V
	  u16 gtestV;                //测试电压
		u16 gsafedisV;             //错峰安全放电电压      48V
//		u16 galarmRecordMax;       //告警记录达最大数        0
//		u16 genergyDateRecordMax;  //电量抄表记录达最大数    0
//		u16 gdisBattRecordMax;     //电池记录达最大数        0
//		u16 genergyDateRecord90Max; //电量天记录达最大数     0
		u16 gRateCurr;              //模块限流点            110
	  u16 gtmpFactor16;           //温度保偿系数          52    mv/C
	  u16 gSetBattC  ;             //电池容量              300  AH
	  u16 gSetStartBRI  ;          //均充起系数             5  分钟
	  u16 gSetEndBRI   ;           //均充结束系数           1  分钟
	  u16 gequalTimeMax ;          //均充最大时长           12小时    
    u16 gSetBattLimitPerC;        //电池限流系数
    u16 gsleepBattTestPeriod;      //电池休眠测试周期     1800s
	  u16 gInOwrVLimit;              //输入欠压（交流）
	  u16 gInOverVLimit;             //输入过压
	  u16 gInOverILimit;//输入过载
	  u16 gOutOwrVLimit;//输出低压
		u16 gOutOverVLimit;//输出过压
		u16 gOverFLimit;//频率过低
		u16 gOwrFLimit;//频率过
		u16 ghtemp;//温度过高
		u16 gltemp;//温度过低
		//u16 goutPutOwrV;//电池过压
		u16 gBattOwrV;//电池过压
		u16 gdiverter;   //分流器量程
		u16 gdownV0;
		u16 gdownV1;
		u16 gdownV2;
		u16 gdownV3;
		u16 gdownV4;
		u16 gdownV5;
		u16 gdownV6;
		u16 gdownT0;
		u16 gdownT1;
		u16 gdownT2;
		u16 gdownT3;
		u16 gdownT4;
		u16 gdownT5;
		u16 gdownT6;
		u16 gdiverterV;//分流器电压
		u16 gGain[4];
		u16 gBase[2];
		u16 gyHac;
		u16 gyLac;		
		
	//u16 gMaxModuleCurr;
	
		////单字节参数
		u8  gAutoBootEnable;       //自动均充使能      禁能
	  u8  gtestPeriodEnable;     //周其测试使能      禁能
		u8  gPeakShaveOnoff;       //削峰使能        禁能
	  u8  gWorkShiftMode  ;       //错峰使能       禁能
		u8  gSleepOnoff;            //休眠使能       否
	
	  u8  genableTP      ;       //模块防盗使能    否
	  u8  gAutoPeriod    ;       //设置周期均充    180天
	  u8  gtestPeriod     ;      //设置周期测试    180天
		u8  gsleepTurnPeriod ;     //休眠轮换周期    24小时
	  u8  gtmpCompEn ;           //温度补偿使能    否
		u8  gstartdelay ;          //均充启动延时    2分钟
		u8  genddelay;             //均充结束延时    1分钟
		u8  gtestTimeout;          //测试时长        10不时
		u8  gbootDisDelayt;        //均充启动前必须放电的放电时长 6分钟
	  u8  gsleepMinCount;         //最小模块数
		u8  gsleepLoadRate;        //休眠带载率
    u8	gsleepWakeupLoadRate ;   //唤醒带载率
		u8  gbattGroud;              //电池组数
	//	u8  gsleepWait;              //休眠暂停
		u8  gGetEnergyDay;            //抄表日
		u8  gcheckBatt;              //电池在线检测位
		u8  gmonitorAddr;             //上行口通信地址
		u8  gbeeEnable;               // 峰鸣器使能
		u8  gSinglePhase   ;       //单相模块        否
		u8  gdownmodle0;
		u8  gdownmodle1;
		u8  gdownmodle2;
		u8  gdownmodle3;
		u8  gdownmodle4;
		u8  gdownmodle5;
		u8  gdownmodle6;
		u8  gxhac[4];
		u8  gxlac[4];
		SmartSwitchType  switchType; //开关类型
		u8  End_Data;
}SysPara;
#pragma pack(pop)
//交流瓶数据
typedef struct 
{
	s16 st_Ua;  //0
	s16 st_Ub;  //1
	s16 st_Uc;  //2
	u16 st_Frq; //3
	u32 st_energy1; //4,5
	u32 st_energy2; //6,7
	u32 st_energy3;  //8,9
	u16 st_Ia;//10//A电流
	u16 st_Ib;//11//B电流
	u16 st_Ic;//12//C电流
	u16 st_Pa;//13
	u16 st_Pb;//14
	u16 st_Pc;//15
	u32 st_totalenergy;//16,17
}ACdistribution;
//标志位定义
typedef struct
{
	u32 gtestSaveFlag:1;//电池测试参数保存标志
	u32 ghadbattflag:1; //电池存在标志
	u32 setPowerLimitFlag:1;//设置模
	u32 genableTimeFlag:1 ; //启动延时
	u32 gsleepSucceedFlag:1;//休眠成功标志
	u32 gAcFlag:1;//有交流电
}MonitorFlag;


//typedef struct
//{
//	u32 ac_aL:1; //0
//	u32 ac_bL:1; //1
//	u32 ac_cL:1; //2
//	u32 ac_aH:1; //3
//	u32 ac_bH:1; //4
//	u32 ac_cH:1; //5
//	
//}WarnFlag;




//监控数据
typedef struct
{
	u16 dcvotage; //0
	u16 moduI;    //2
	s16 battI1;   //4
	s16 battI2;   //6
	u16 loadI;
	s16 battTtotalI;//8
	u16 battSoc;//10
	s16 temp;//12
	u16 humi;//14
	u16 workstatus;//16
	u16 smrI;//18
	u16 scrI;//20
	u32 dischargeTimer;
	MonitorFlag mflag;
	s16 gSetLimitI;
	u16 gMaxModuleCurr;
	s16 acV;
	u8 gcourrentWorkStatus;
	u8 ghadBattFlagStatus;
	u8 gsleepWait;
	u8 gSupplyMod;
	
	//------------------系统信息共38个字节---------------------
	u8 csn[17];//监控序列号
	u8 ssn[17];//系统序列号
	u16 softwareVer;  //软件版本
	u16 hardwareVer;  //硬件版本
}MonitorData;
//模块数据
typedef struct
{
	//---------------------------
	u16 _Vo;//输出电压 0
	u16 _Io;//输出电流 2
	u16 _Va;//输入电压 4
	u16 _Ii;//输入电流 6
	u16 _frq;//交流频率 8
	u16 _Temp;//模块温度 10
	u16 _limitI;//模块限流12
	//-------------------------
	u8 _warnning;//告警 14
	u8 _currlimitstatus;//限流状态 15
	u8 _phyaddr;//物理地址 16
	u8 _swstatus;//开关状态 17
	u8 _type;//模块类型 18
	u8 _RateI;// 模块客定电流 19
	u8 _efficien;//效率 20
	u8 _TPstatus;//绑定状态 21
}ModuleData;

//模块信息
typedef struct
{
	u32 ModuleCommStatus;
//	u32 romveModuleMasklist;
	u32 ModuleFaultFlag;
	u32 ModuleCommFaultFlag;
	u8 MoudleCount;//更新模块实时数量
	u8 MoudleMaxCount;//已获取模块最大数数量	
	u8 smrCount;
	u8 scrCount;
	u8 phaseAcount;
	u8 phaseBcount;
  u8 phaseCcount;
	u8 moduleCap;
	
}ModuleInfo;
//模块控制
typedef struct
{
	u32 floatV       ;//浮充电压
  u32 equalV       ;//均充电压
  u32 testV        ;//测试电压
  u32 smrlimitI    ;//整流模块限流电流
  u32 scrlimitI    ;//光伏模块限流电流
	//u32 *pmflag       ;//状态标志位
	
	u32 setData;
	s8 isCmd;
	u8 setAddr;
	s8 setCmd;
	MonitorStatus MStatus;
	
	
	
	
	
		
}ModuleCtrl;
//电池容量计算
typedef struct
{
	u8  * preSetCap;
	//u8  *pClr;
	u32 *pdisChargeTime;
  u16 *pdisChargeCap;
	u32 *ptotalpdisChargeTime;
	u32 *ptotalpdisChargeCap;
	
} BattCapManage;



//监控数据管理
typedef struct
{
	ModuleInfo      **ppMInfo;//模块在位信息
	ModuleCtrl      **ppMCtrl;//模块控制
	ModuleData      **ppMdata;//模块数据
	MonitorData     **ppsysData;//系统数据
	SysPara         **ppsysPara;
	BattCapManage   **ppBattManage;//电池容量管理
	ACdistribution  **ppAcdata;
	
	u16  *palarmtable;//实时告警记录
	u8  **pprfreshdata;//显示数据刷新
	u8  *_ponLineInfo;//在线信息
	void *m_pAlarmRecord;
	u8 *pAlarmTableCtr;
	u8  pworkstatus;//工作状态
	u8  psetflag;//设置标志
	u32 wflag;
	u16 *pinputalarm;
	u16 *poutputCtrl;
}ModuleManage;




typedef struct{
u16 min;
u16 max;
}paralimit16;

typedef struct{
u8 min;
u8 max;
}paralimit8;

//显示使用
#pragma pack(push,1)
typedef struct{

u32 st_pContext;	//项目显示内容
void * st_plink;//项目跳转指针   指向位置可以是下一屏项目指针，可以是数据列表	
u8 * st_pParalist;//参数列表
u8 st_CtrlType ; //所指向屏幕的项目数   0~15  0：不可修改参数  1：指向一屏  2：可修改参数
u8 dec;
void *st_pParaLimit;
}Item;



typedef struct{

Item ** st_ppPreItem;//上一屏指针的地址
Item ** st_ppItem;   //当前屏指针的地址
	u8 st_coursItem ; //
	u8 st_LayerHead ; //
	
}LayerData;


typedef struct
{
	
	u16 end    :1;
	u16 devType:3;
	u16 warnType:4;
	u16 nb:5;
	u16 inputType:3; 
	
	
	
}WarnStruct;
#pragma pack(pop)

typedef struct
{
	u16  *pscor;
	u16  *pdist;
	u8   _flag;
	WarnStruct _record;
}WarnCtrl;





typedef enum
{
	 RUNNULL=0 ,     //未定义
	 SpikeMode,     //尖峰模式
	 PeakMode,        //高峰模式
	 NormalMode,      //正常模式  
   TroughMode      //低谷模式        
}SpeakFlag;

typedef enum {
    USER_TYPE_UNDEFINED = 0,
    USER_TYPE_MOBILE_5G,
    USER_TYPE_MOBILE_ELSE,
    USER_TYPE_UNICOM,
    USER_TYPE_UNICOM_ELSE,
    USER_TYPE_TELECOM_5G,
    USER_TYPE_TELECOM_ELSE,
    USER_TYPE_BROADCASTING_NETWORK_5G,
    USER_TYPE_BROADCASTING_NETWORK_ELSE,
    USER_TYPE_TOWER,
    USER_TYPE_OUTSIDE,
    USER_TYPE_BATTERY,
	USER_TYPE_NUM
} UserType;

typedef enum {
    USER_GROUP_ALL = 0,        // 全部
    USER_GROUP_MOBILE,         // 移动
    USER_GROUP_UNICOM,         // 联通
    USER_GROUP_TELECOM,        // 电信
    USER_GROUP_BROADCAST,      // 广电
    USER_GROUP_OUTSIDE,        // 行业外
    USER_GROUP_TOWER,          // 铁塔
    USER_GROUP_BATTERY_BRANCH, // 电池分路
	USER_GROUP_NUM
} UserGroupType;

typedef enum {
    SWITCH_OFFLINE = 0,
    SWITCH_ONLINE = 1
} SwitchStatus;

typedef struct {
    s16 current;       // 电流，单位：A
    u32 energy1;       // 电量，单位：KWH
    u16 percentage;    // 百分比，单位：%
    float energy2;       // 电量2，单位：KWH
} PowerData;

extern SpeakFlag ACRunMode;
//extern u16 * palarmtable;//实时告警缓冲指针
extern ModuleData *gmoduledata;
extern ModuleInfo *gmoduleinfo;
extern ModuleCtrl *gmodulctrl;
extern ModuleManage gmodulemange;
extern u8 ModuleOnlineMessage[6];
extern SysPara *pgSysPara;
extern SysPara gSysParaDefult;
extern MonitorData *gpSysData;
extern ACdistribution * pgACmointor;

extern void *WarnList[];
extern u8 warnString[20];

//extern const u8 *warnStringAC[];
//extern const u8 *warnStringModule[];
extern void *WarnTypeList[];
u16 getData(u8*data,u8 type,u8 nb,u8 l1,u8 l2);
void setData(u8 *data,u8 type,u8 nb,u8 l1,u8 l2,u16 val);
u8 * getDataAddr(u8*data,u8 type,u8 nb,u8 l1,u8 l2);
u8 getAlarmHappen(u8 n);
u8 getModuleCommFault(u8 n);
u8 getModuleFault(u8 n);
u8 getInputAlarm(u8 n,u8 type);
u8 getOutputCtrl(u8 n);
u8 setOutCtrl(void);
void downOnTick();

u16 bswap_16(u16 x);  
u32 bswap_32(u32 x);

void SavePara(void *paddr);

#define GET_MODULE_DATA(x,y) getData(gmoduledata,x,y,20,30)
#define SET_MODULE_DATA(x,y,z) setData(gmoduledata,x,y,20,30,z)
#define GET_MODULE_DATA_ADDR(x,y) setData(gmoduledata,x,y,20,30)



#define DEV_AC  0 
#define DEV_SMR 1 
#define DEV_DC  2 
// #define DEV_SCR 3  
// #define DEV_DCDC 4 
// #define DEV_BATT 5 
#define DEV_SYS  6 
#define DEV_USER  7 
#define DEV_SWITCH 4
#define SYS_INFO 5

/////AC////////////////////////////

#define AC_V_L 0  //交流电压过低
#define AC_V_H 1  //交流电压过高
#define AC_I_H 2  //频率过高
#define AC_F_H 3  //频率过高
#define AC_F_L 4  //频率过低 
#define AC_FUS 5  //交流熔丝断 
#define AC_SPD 6  //防雷故障
#define OIL_LESS 7 //油机燃料不足
#define AC_STOP 8  //停电
#define OILWAR 9  //油机告警
#define ON_OIL 10  //开油机
#define OFF_OIL 11 //关油机

/////MODULE////////////////////////////
#define SMR_V_L 0
#define SMR_V_H 1
#define SMR_I_H 2
#define SMR_TEMP_H  3
#define SMR_COM_BK  4
#define SMR_PROTECT 5
#define SMR_FAULT  6
#define TUEN_BOOT  7
#define TURN_FLOAT 8
#define TURN_TEST  9


/////DC/DC////////////////////////////
#define DC_V_L     0  //电压过低
#define DC_V_H     1   //电压过高
#define BATT_FUS   2   //电池熔丝告警
#define LOAD_FUS   3   //负载熔丝告警
#define IFT        4    // 绝缘故障
#define BATT_DOWN   5  //电池切断
#define LOAD_DOWN   6  //负载切断
#define BATT_L      7  //电池温度过低
#define BATT_H      8  //电池温度过高

/////SYS////////////////////////////
#define ENV_TEMP_H     0  //环境温度过高
#define ENV_TEMP_L     1  //环境温度过低
#define HUMI_H    2    //相对湿度过高
#define HUMI_L    3    //相对湿度过低
#define DOOR      4    // 门禁告警
#define SMOKE   5      //烟雾告警
#define WARTER  6      //水浸告警
#define AIR_ON  7      //开空调
#define AIR_OFF  8     //关空调


/////USER////////////////////////////
#define ONE_TIMES_DOWN     0  //一次下电
#define BREAKER_OFF        1  //断路器断开


///////////////SWITCH///////////////
#define SWTICH_FAULT 		0 	//开关告警
#define SWITCH_COMM_FAULT 	1 	//开关通信故障
#define SWITCH_OVER_CURRENT 2 	//开关过流告警
#define SWITCH_PROTECT 		3 	//开关保护告警
#define SWITCH_SHORT_FAULT 	4 	//开关短路
#define SWITCHOFF 			5	//开关断开
///////////////SYS_INFO///////////////
#define POWEROFF 			0 	//市电停电
#define SENSOR_FAULT 		1 	//传感器故障
#define NO_SENSOR_OR_FUALT 	2 	//无传感器或传感器故障

#define OIL_1_POWEROFF 		3	//油机1停电告警
#define OIL_1_FAULT 		4	//油机1故障告警
#define NO_OIL_1_OR_FAULT 	5	//无油机1或油机1故障
#define OIL_2_POWEROFF 		6	//油机2停电告警
#define OIL_2_FAULT 		7	//油机2故障告警
#define NO_OIL_2_OR_FAULT 	8	//无油机2或油

#endif







