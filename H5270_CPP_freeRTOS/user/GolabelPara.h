#ifndef  __GOLA_H
#define  __GOLA_H

#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "timers.h"
#include "rtc.h"
#include <stdio.h>

#include "can.h"
#include "usart.h"
#include "RccConfig.h"
#include "gpio_Config.h"
#include "nvic_config.h"
#include "ADC.h"
#include "oled_display.h"
#include "rtimer.h"
#include "meuItem.h"
#include "Screen.h"
#include "gpio.h"
#include "E2PROM.h"
#include "h5270.h"
#include "canruleln.h"
#include "commondata.h"
#include "module.h"
#include "monitor.h"
#include "battery.h"
#include "AlarmAndRecord.h"
#include "mer048_30.h"
#include "ydt1363.h"



//京硅空开
//void JinGuiOnLineCount(void);
//void JinGuiOutLineCheckCount(void);
void DealWithJinGuiData(void *databuf, u16 dataLenth);
//u8 JinGuiOnTick(void);
//// u8 JinGuiSendCmdData( u8 addr,u8 *sendbuff);
//void JinGuiSendCmdData(const u8 addr, u8 *sendbuff, void *pData);
//u8 GetOnlineSwitch(u8 swnb);
//u8 GetAndSendDataOnTick(void);

void DownElectricty(void);
//void DownOnTicK(void);
void DownCtrl_Task(void * pvParameters);
#define TOTALNB 10

typedef struct{
	
	GPIO_TypeDef* GPIOx;
	uint16_t GPIO_Pin;
	
} SW_TABLE;

// typedef struct {
//     // 按位域大小降序排列，减少填充字节（总位数=12+5+5+4+6=32 bits，正好占满4字节）
//     u32 st_year    : 12;  // 年份 (0-4095)
//     u32 st_day     : 5;   // 日   (1-31)
//     u32 st_hour    : 5;   // 小时 (0-23)
//     u32 st_mon   : 4;   // 月   (1-12)
//     u32 st_min  : 6;   // 分钟 (0-59)
// } Timer;

typedef struct {
    // 按位域大小降序排列，减少填充字节（总位数=12+5+5+4+6=32 bits，正好占满4字节）
    u32 year  : 12;  // 年份 (0-4095)
    u32 day   : 5;   // 日   (1-31)
    u32 hour  : 5;   // 小时 (0-23)
    u32 month : 4;   // 月   (1-12)
    u32 minute: 6;   // 分钟 (0-59)
} Timer;

typedef struct{
	u16  bit_online:1;
	u16  bit_CheckOut:1;
	u16  bit_setCmd:1;	
	u16  bit_setBreak:1;	//是否设置了分闸命令
	u16  bit_ready:1;	
	u16  bit_time0flag:1;	
	u16  bit_time1flag:1;	
	u16  bit_stopTimeout:1;
	
	u16  bit_break:1;//模块是否处于分闸标志
	u16  bit_fuse:1;
	u16  setCmdAsk:1;	//设置命令请求后,屏闭该路下电操作，直到收到下一次数据查询响应为止
	u16  bit_setdown:1;	
	u16  NC13:1;	
	u16  bit_warn:1;	
	u16  overLoad:1;	//过载标志
	u16  bit_broken:1;
	
	
}flagbit;

typedef struct{
	u32 st_Energy;//电能  0.01KWH
	u32 st_BaseEnergy;//电能下电基本值
	
	u16 st_V;//电压
	s16 st_I;//电流
	s32 st_P;//功率
	
	u16 st_delayCheckCount;
	u16  st_stopSupplyCount;//超时计数
	u16  st_detectCount;//在线探查延时计数
	
	flagbit  st_statusflag;//开关状态位
	u8 rateI;
	
	u8 overLoadCount;//过载计数
	u8 overLoadRecoveCount;
	
	u8 overLoadTimes;
	
	u16 stopTime0;
	u16 stopTime1;
	
	u8 authorization;
}SwitchData;

// typedef struct{
// 	                                 //偏移量  //命令码
// 	Timer st_stopTime;//截止日期            0    2

// 	u16 st_downEnery;//下电电能   						4    3
// 	u16 st_downV;//下电电压       						6    4

// 	u16 st_downT;//下电时间      					  8    5
// 	u16 st_recoverV;//恢复电压              10    6

// 	u16 startTime0;//定时下电始             12    7
// 	u16 delay0;//定时下电终              14    8

// 	u16 startTime1;//免责下电始             16    9
// 	u16 delay1;//免责下电终              18    10

// 	u16 st_maxoverLoadI;//最大过载电流	      20   11
// 	u8 st_downMode;//下电模式               22    12
// 	u8 st_userGroud;//用户类型               23   1

// }SwitchPara;
typedef struct {
    // 大尺寸字段优先
    Timer stopTime;                 // 0-3，截止时间
    
    // 32位字段
    uint32_t energyCapacity;       // 4-7，能量容量（单位：0.01KWH）
    
    // 电压相关字段（16位）
    uint16_t powerOffVoltage;       // 8-9，下电电压
    uint16_t recoveryVoltage;       // 10-11，恢复电压
    
    // 时间相关字段（16位）
    uint16_t powerOffTime;          // 12-13，下电时间
    uint16_t powerOffEnergy;        // 14-15，下电电能
    uint16_t scheduledPowerOffStart;// 16-17，定时下电开始时间
    uint16_t scheduledPowerOffEnd;  // 18-19，定时下电结束时间
    uint16_t exemptPowerOffStart;   // 20-21，免责下电开始时间
    uint16_t exemptPowerOffEnd;     // 22-23，免责下电结束时间
    
    // 电流相关字段（16位）
    uint16_t maxOverloadCurrent;    // 24-25，最大过载电流
    
    // 8位字段组
    uint8_t ratedCurrent;           // 26，额定电流
    uint8_t powerOffMode;           // 27，下电模式
    uint8_t userGroup;              // 28，用户组
    uint8_t switchType;             // 29，开关类型
    uint8_t authorizeSet;           // 30，授权
    
    // 控制标志位（8位）
    uint8_t exemptPowerOffEnable;   // 31，免责下电使能
    uint8_t schedulePowerOffEnable; // 32，定时下电使能
} SwitchParameters;

//***智能京硅
extern SwitchData gSwitchData[TOTALNB];
extern SwitchParameters gSwitchPara[TOTALNB];
extern u8 stopPowrSupply;
extern u32 gSwOnlineStatus;
//*******
extern CanPort *pgcan;
extern UartPort *pgRS485_2;
extern UartPort *pgRS485_1;
extern OLED     *pgoled;
extern Screen *pScreen;
extern gpio *pgIO;
extern h52c0 *pgh5270;
extern CanRuleLn* pcanruleln;
extern Module *pModule;
extern Monitor *pMonitor;
extern BattCapacity *pbattCap;
extern AlarmAndRecord *pgAlarmAndRecord;
extern mer048_30 *pMer048_30;

//运行状态
//extern u8 gcourrentWorkStatus;

extern u8 glimitflag;
extern u8 password[4];
extern u8 passwordshow[4];
extern u8 genterflag;
extern Item **passWordToChange;

//extern u8 gsleepSucceedFlag;

extern u8 gmoduleInputLowV;
//extern u16 gMaxModuleCurr;


//显示相关
extern Item * pMainMenu;//主菜单页
extern Item * pDCDMenu;//首页
extern Item * pdisPlayItem;
extern u8 * pdisDisPlayData;
extern u8 * pParaLimitBuff;
//历史记录相关
extern u16 recordAlarmCount;//告警计数
extern u16  EnergyDataWriteConunt;//抄表电能记录数
extern u16  EnergyDataWriteConunt90;//近90天电能记录数
extern u16  gbattTestCount;//电池测试记录数

//extern u16 galarmRecordMax;//最大告警数
//extern u16 genergyDateRecordMax;//最大抄表电能记录数
//extern u16 genergyDateRecord90Max;//最大近90天电能记录数
//extern u16 gdisBattRecordMax;//最大电池测试记录数

//监控信息
extern u8 gmoduleSN[17];



//错峰相关
//extern u16 gsafedisV;

//告警相关
extern u16 alarmtail[6];//交流瓶，直流瓶，模块，系统，用户配电，队列总（尾指针）
extern u16 alarmhead[6];//交流瓶，直流瓶，模块，系统，用户配电，队列总（头指针）

void DeviceInit(void);
void Swtmr1_Callback(void *parameter);
void Swtmr2_Callback(void *parameter);

void SCREEN_Task(void * pvParameters);
void Uart_Task(void * pvParameters);
void CAN_Task(void * pvParameters);
void OnTickSetPara(void *p);

void HexToBCD16(u16& rdat);
void BCDToHex16(u16& rdat);

void HexToBCD8(u8& rdat);
void BCDToHex8(u8& rdat);

u16 getBufData(u8 *buf);
void setBufData(u8 *buf,u16 dat);

//参数
extern u16 gSetfloatV;  
extern u8  gPeakShaveOnoff;//削峰开关





typedef struct
{
	u16* _pReTotal;
	u16* _pReMax;
	u16*_pOrder;
}RecordInfo;





//I2C1
#define AD_PARA0 0x80 
#define AD_PARA  0x0100
#define SYS_PARA_FLAG  0x014A //参数已写入标志
#define SYS_PARA_LEN8  0x014C //单字节数据长
#define SYS_PARA_LEN16 0x014E //双字节数据长
#define SYS_PARA       0x0150 //参数首地址
#define USER_DOWN_PARA 0x0600
#define USER_DOWN_STAMP (USER_DOWN_PARA+280)  //单用户为 8+8+6+6=28 总共10个 280/512

#define ALARM_DATA       0x0800//告警标志    单个告警 6字节时间+2字节信息 8字 
// #define ALARM_DATA_LEN   (ALARM_DATA_FlAG+2) //0x0802//告警长度
// #define ALARM_DATA_STAR  (ALARM_DATA_LEN+2)  //0x0804//第一条告警
// #define ALARM_DATA_HEAD   (0x0804+12*2000)        //各告警的头指针
// #define ALARM_DATA_TAIL   (ALARM_DATA_HEAD+12)    //各告警的尾指针
//#define ENERGY_DATA_FLAG  (ALARM_DATA_TAIL+12)    //电量存取标志
//#define ENERGY_DATA_LEN   (ENERGY_DATA_FLAG+2)
//#define ENERGY_DATA_STAR  (ENERGY_DATA_LEN+2)    //电量存放起始位置 //48条电量抄表记录

//#define TIME_LEN                 6     //时间长度
//#define USER_ENERGY_DATA_LEN     32   //4*8  8个用户电量
//#define AC_ENERGYDATA_LEN        48   //4*12 6个电量记录，6个费用记录
//#define TOTAL_DATA_LEN           (TIME_LEN+USER_ENERGY_DATA_LEN+AC_ENERGYDATA_LEN)  //86
//#define ENERGY_48_DATA_LEN      (((u32)TOTAL_DATA_LEN)*48+4) 

//#define BATT_TEST_DATA_FLAG  (ENERGY_DATA_STAR+ENERGY_48_DATA_LEN)
//#define BATT_TEST_DATA_LEN   (BATT_TEST_DATA_FLAG+2)
//#define BATT_TEST_DATA_STAR  (BATT_TEST_DATA_LEN+2)
#define SWITCH_HISTORY_ADDRESS  20 * 1024 // 历史数据
#define SWITCH_HISTORY__OFFSET  (SWITCH_HISTORY_ADDRESS-2) // 偏移地址
#define SWITCH_PARA_ADDRESS 40*1024

//I2C2
#define ENERGY_90DAY_DATA_FLAG  0x0000 
#define ENERGY_90DAY_DATA_LEN   (ENERGY_90DAY_DATA_FLAG+2)
#define ENERGY_90DAY_DATA_START (ENERGY_90DAY_DATA_LEN+2) //I2C2
//#define TIME_LEN                 6     //时间长度
//#define USER_ENERGY_DATA_LEN     32   //4*8  8个用户电量
//#define AC_ENERGYDATA_LEN        48   //4*12 6个电量记录，6个费用记录

#define ENERGY_90DAY_TOTAL_LEN  (((u32)TOTAL_DATA_LEN)*90+4)  //一条记录包括 记录时间 8个用户电量记示，6个交流电量记录（1个总电能，4个错峰时段电能，1个错峰时段总电能，1个总电费，4个错峰时段电费，1个错峰时段总电费）,50个其它

//租户参数保存
#define USER0_DOWN_DATA ENERGY_90DAY_DATA_FLAG + ENERGY_90DAY_TOTAL_LEN
#define USER_DATA_LEN 2+28//两字节DATA_FLAG 24字节数据
#define USER1_DOWN_DATA USER0_DOWN_DATA + USER_DATA_LEN
#define USER2_DOWN_DATA USER1_DOWN_DATA + USER_DATA_LEN
#define USER3_DOWN_DATA USER2_DOWN_DATA + USER_DATA_LEN
#define USER4_DOWN_DATA USER3_DOWN_DATA + USER_DATA_LEN
#define USER5_DOWN_DATA USER4_DOWN_DATA + USER_DATA_LEN
#define USER6_DOWN_DATA USER5_DOWN_DATA + USER_DATA_LEN
#define USER7_DOWN_DATA USER6_DOWN_DATA + USER_DATA_LEN
#define USER8_DOWN_DATA USER7_DOWN_DATA + USER_DATA_LEN
#define USER9_DOWN_DATA USER7_DOWN_DATA + USER_DATA_LEN
//电能暂存
#define ENERGY_TMP  USER9_DOWN_DATA
#define ENERGY_TMP_LEN 34
//升级日志
#define UPDATA_LOG ENERGY_TMP+ENERGY_TMP_LEN
#define UPDATA_LOG_START UPDATA_LOG+4
#define UPDATA_LOG_LEN 94


#define SYS_INFO_FLAG 63*1024   //监控序列号，系统序列号，MAC,
#define SYS_INFO_START SYS_INFO_FLAG+2

#define PARA_FLAG 0x5A5A


#define LD_STOP_POWER 4
#define ALARM_RECORD_LEN 2000
#define ENERGY_DATE_RECORD_LEN 48
#define ENERGY_DATE_90_RECORD_LEN 90
#define DIS_BATT_RECORD_LEN 10

//#define DCVOLTAGE 0    //系统电压
//#define LOADCURR   2           //负载电流  
//#define BATT_CURR1 4
//#define USER_CURR1 6
//#define USER_CURR2 8
//#define USER_CURR 10
//#define BATT_SOC   12     //电池容量
//#define BATT_CURR2  14 //电池电流2
//#define USER_VOLTAGE    16//用户电压
//#define RECT_CURR 18       //整流模块总电流
//#define SOLAR_CURR 20     //光伏模块总电流
//#define INC_CURR 22      //A相电流
//#define INA_CURR 24     //B相电流
//#define INB_CURR 26      //C相电流
//#define RECT_ENERGY 28     //整流发电量
//#define PV_ENERGY 32     //光伏发电量
//#define WIND_CURR 36  //风机电流
//#define ENV_TEMP 38 //环境温度
//#define HUMIDITY 40 //湿度
//#define WORK_STATUS 42//工作状态
//#define TOTAL_BATTI 43//总电池电流
//#define BATT_FUSE 45//电池熔丝
//#define LOAD_FUSE 46

#define LD_NONE 0
#define LD_VOL  1
#define LD_STOP_V_TIM  2
#define LD_ENR  3





#endif
