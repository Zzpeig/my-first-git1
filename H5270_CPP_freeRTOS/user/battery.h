#ifndef __BATTERY_H
#define __BATTERY_H
#include "myqueue.h"
#include "commondata.h"
#include <stdio.h>

//#define RatedCapacity	(u32)50	//设置属性，电池标称容量，默认500AH
#define BatteryCount	24	//设置属性，电池个数，系统为48v时为24，24v时为12，默认24个

#define BATT_IN    3
#define BATT_OUT   1


class BattCapacity
{
public:
	
	
	
 


  int64_t Capacity;				//电池实际有效容量 0.1Ams

	int64_t CapacityNow;		//算法属性：当前保有电量 0.1Ams

  int64_t totaldisChargeCap;//上一次放电时量

  u16     totaldisChargeCap16;//上一次放电电量
  s32 It;       //
  u32     totaldisChargeCap32;//累计放电电量
  
  

	u8 LastChargeState;    //上一轮电量计算充放电状态
  u8 reSetCap;           //重设容量标去

  u16 * pSOC;								//计算属性：电池健康状态 0.01%
  s16 BattCurrentLast;
  
	u16 preBattC;
  u16 * psetBattC;
	u8 *hadbatt;
  s16 *pI;

	u32 TimeStamp1;	//时间属性：时间戳，单位：ms


   
	u32 TotalDisChagerTime_min;//总放电时长  单位 分
  u32 TotalDisChagerTime; //总放电时长  单位 ms//上一次放电时
  u32 LastDisChagerTime;  //总放电时长  单位 ms
  u16 IntervalTime;	//时间属性：记录主控函数被调用时间间隔，单位：ms
  char Update();
  void ClearTotatleDisChagerTime(void);
	void ReSetCap(void);
  void Init(ModuleManage &pmodulemange);
  BattCapacity();
 ~BattCapacity();


};

//extern BattCapacity *pbattCap;
#endif
