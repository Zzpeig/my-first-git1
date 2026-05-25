#ifndef __PROGRAM_UPDATE_H
#define __PROGRAM_UPDATE_H

#include "stm32f10x.h"
#include "stdio.h"
#include "stm32f10x_flash.h"
#include "string.h"
#include "cydt1363.h"
#include "h5270.h"
#include "oled_display.h"

#define UPDATE_TIMEOUT_MAX_COUNT 10
#define DEVICE_TYPE "H52C0"


const char updatahead[]="MNC-EN";
const char CurrVer[]="0.0";
const char updataOK[]="{\"reply\":\"OK\"}";
const char updataErr[]="{\"reply\":\"ERROR\",\"type\":";
const char updataCRCErr[]="\"CheckSum Error\"}";
const char updataLen[]="\"Length Error\"}";
const char updataPacketErr[]="\"Current Packet Error\"}";
const char updataCmdErr[]="\"Command Error\"}";

typedef enum 
{
    UPDATE_NON = 0,
    UPDATE_INIT,
    UPDATE_START,
    UPDATE_DOING,
    UPDATE_STOP,
    UPDATE_ERR
} Update;

typedef struct
{
    u8 NC;
    u8 upcmd;
    u16 tLen;
    u16 tpcount;
    u16 _tpcount;
    u16 cpcount;
    u16 _cpcount;
} UpDateInfo;

typedef struct
{
	u8* dataType;
	u8* version;
	u8* command;
} ReceiveFrame;

class ProgramUpgrade
{
public:
    ProgramUpgrade();
    ~ProgramUpgrade();

		

    u8 upgradeFlag;
    u8 unLockFlashFlag;
    u8 updateTimeOutCount;
		u8 upgradeErrorCount;
		u16 recPackNumber;
		u16 upgradePackLen;
		ReceiveFrame recFrame;
		u32 updateFlashStartaddr;

    u8 *UpdateFlash(u8 *pdat, u16 *_plen, u8 ch);
    void reloadTimer(u8 value);
    void ExitUpgrade(void);
		s8 getInfodata(u8 *str);
		s8 CheckCrc16(u8 *addr,u32 num,u8 *pcrc);
		u8 *ReplyUpData(u8 cmd, u8 *asw, u16 *_plen);
		void SaveDataToFlash(u16 num,u8 *pdata);
		void SoftReset(void);
		void offlineCounter();

private:
};

extern ProgramUpgrade programUpgrade;
extern u8 send1363buf[UPLIN_RECEIVE_DATA_MAX_LENGTH];

#endif
