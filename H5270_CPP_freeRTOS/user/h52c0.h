#ifndef  __H52C0_H
#define  __H52C0_H


#include "ADC.h"
#include "key.h"

#define LED0 0
#define LED1 1
#define LED2 2
#define LED3 3
#define LED4 4
#define LED5 5
#define LED6 6
#define BEE  7


#define RELAY0 8
#define RELAY1 9
#define RELAY2 10
#define RELAY3 11
#define RELAY4 12
#define RELAY5 13
#define RELAY6 14
#define RELAY7 15

#define STAGGERPEAK_PARA_FLAG        0x00
#define STAGGERPEAK_PARA  STAGGERPEAK_PARA_FLAG+2

//#define LOCAL_DOWN_PARA_FLAG 0x00
//#define LOCAL_DOWN_PARA  
#define AD_PARA  0x0100
#define SYS_PARA_FLAG  0x014A
#define SYS_PARA 0x014C
#define USER_DOWN_PARA 0x0600
#define USER_DOWN_STAMP USER_DOWN_PARA+280  //单用户为 8+8+6+6=28 总共10个 280/512
#define ALARM_DATA_START 0x0800 //单个告警 4字节时间+2字节信息 6字 



typedef u8 INT8;
typedef u16 INT16;



extern  u16 m_yh[6];
extern  u16 m_yl[6];
extern  u32 m_xh[6];
extern  u32 m_xl[6];
//extern  u16 m_AD17h[6];
//extern u16 m_AD17l[6];

typedef struct
{
  INT8 output0:1; 
  INT8 output1:1;
  INT8 output2:1;
  INT8 output3:1;
  INT8 output4:1;
  INT8 output5:1;
  INT8 output6:1;
  INT8 output7:1;
  
  INT8 output8:1;
  INT8 output9 :1;
  INT8 output10:1;
  INT8 output11:1;
  INT8 output12:1;
  INT8 output13:1;
  INT8 output14:1;
  INT8 output15:1;
  

}doBit;

typedef union {
doBit _doBit; 
INT16 _doData;
} h52c0_DO;





typedef struct
{
  INT8 input0:1;
  INT8 input1:1;
  INT8 input2:1;
  INT8 input3:1;
  INT8 input4:1;
  INT8 input5:1;
  INT8 input6:1;
  INT8 input7:1;
  
  INT8 input8:1;
  INT8 input9:1;
  INT8 input10:1;
  INT8 input11:1;
  INT8 input12:1;
  INT8 input13:1;
  INT8 input14:1;
  INT8 input15:1;
  

}diBit;

typedef union {
diBit _diBit; 
INT16 _diData;
} h52c0_DI;


class h52c0
{



public:
	h52c0(void);
	~h52c0(void);
	h52c0_DO m_do;
	h52c0_DI m_di;
//  u16 m_V1;//系统电压1
//  u16 m_V2;//系统电压2
//  u16 m_I1;//传感器1
//  u16 m_I2;//传感器2
//  u16 m_I3;//分流器1
//  u16 m_I4;//分流器2
  
void Init(void);
  s16 m_result[6];

	void setdo(INT8 _No);
	void clrdo(INT8 _No);
  void portOntick(void);

  void GetAdc(void);
	void writeI2C(u16 nAddr, u8* pDat, u16 nLen);
	void readI2C(u16 nAddr, u8* pDat, u16 nLen);
	void writeI2C2(u16 nAddr, u8* pDat, u16 nLen);
	void readI2C2(u16 nAddr, u8* pDat, u16 nLen);
 void ad_calibration(u8 ch);
 void SaveEnergyOnTick(void);
 void GetEnergyOnBackupRegister(void);
 KeyStats ScanKey(void);
};


extern h52c0 *pgh52c0;
extern u16 EnergyWriteConunt;
extern u16 EnergyDayWriteConunt;
#endif


