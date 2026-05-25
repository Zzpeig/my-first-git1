// #include "GolabelPara.h"
#include "JinGui.h"
#include "common.h"
#include "commondata.h"
#include <stddef.h>

typedef struct {
    Item **pItem;
    PTRFUN pItemfun;
    PTRFUN pActivfun;
} ItmManage;

// 参数配置结构体
typedef struct {
    u8 displayIndex;        // 在pdisDisPlayData中的起始位置
    u8 dataSize;            // 数据大小（1=u8, 2=u16, 4=u32）
    u16 boundaryMin;        // 最小值（根据类型使用）
    u16 boundaryMax;        // 最大值
    bool isTimeField;       // 是否为时间字段（HH:MM格式）
    bool needMenuRefresh;   // 是否需要刷新菜单
    // void* (ModuleConfig::*fieldPtr); // 结构体成员指针
    size_t moduleFieldOffset;// ModuleConfig中的字段偏移量
    size_t eepromFieldOffset;// 保存到EEPROM的字段偏移量（通常与moduleFieldOffset相同）
} ParamConfig;

#ifdef USE_TABLE
// 参数配置表
static const ParamConfig paramConfigs[] = {
    // displayIndex | dataSize | boundaryMin | boundaryMax | isTimeField | moduleFieldOffset           | eepromFieldOffset
    {3,  1, 0,   0,    false, false, offsetof(ModuleState, switchType),            offsetof(ModuleState, switchType)}, // 开关类型（无边界检查）
    {4,  1, 0,   0,    false, true, offsetof(ModuleConfig, powerOffMode),         offsetof(ModuleConfig, powerOffMode)},
    {5,  1, 0,   0,    false, false, offsetof(ModuleConfig, branchUser),           offsetof(ModuleConfig, branchUser)},
    {6,  2, 0,   2000, false, false, offsetof(ModuleConfig, maxOverloadCurrent),   offsetof(ModuleConfig, maxOverloadCurrent)},
    {8,  2, 4000,5300, false, false, offsetof(ModuleConfig, powerOffVoltage),      offsetof(ModuleConfig, powerOffVoltage)},
    {10, 2, 4000,5765, false, false, offsetof(ModuleConfig, recoveryVoltage),      offsetof(ModuleConfig, recoveryVoltage)},
    {13, 2, 0,   6000, false, false, offsetof(ModuleConfig, powerOffTime),         offsetof(ModuleConfig, powerOffTime)},
    {15, 2, 0,   10000,    false, false, offsetof(ModuleConfig, powerOffEnergy),       offsetof(ModuleConfig, powerOffEnergy)},
    {17, 1, 0,   0,    false, false, offsetof(ModuleConfig, schedulePowerOffEnable), offsetof(ModuleConfig, schedulePowerOffEnable)},
    {18, 2, 0,   1440,   true,  false, offsetof(ModuleConfig, scheduledPowerOffStart), offsetof(ModuleConfig, scheduledPowerOffStart)}, // 时间字段
    {20, 2, 1,   1440,   false,  false, offsetof(ModuleConfig, scheduledPowerOffDuration), offsetof(ModuleConfig, scheduledPowerOffDuration)},
    {22, 1, 0,   0,    false, false, offsetof(ModuleConfig, exemptPowerOffEnable), offsetof(ModuleConfig, exemptPowerOffEnable)},
    {23, 2, 0,   1440,   true,  false, offsetof(ModuleConfig, exemptPowerOffStart),  offsetof(ModuleConfig, exemptPowerOffStart)},
    {25, 2, 0,   1440,   false,  false, offsetof(ModuleConfig, exemptPowerOffDuration),    offsetof(ModuleConfig, exemptPowerOffDuration)},
    {27, 1, 0,   0,    false, false, offsetof(ModuleConfig, ratedCurrent),         offsetof(ModuleConfig, ratedCurrent)},
    {28, 4, 0,   0,    false, false, offsetof(ModuleConfig, energyCapacity),       offsetof(ModuleConfig, energyCapacity)},
};
#endif

//**************************************界面条目指针****************************************************************
// Item *pSYSMenu;
Item *pSetPara       = NULL;
Item *pBranchInfoMenu     = NULL; // 分路信息页
Item *pSensorInfoMenu     = NULL; // 传感器信息页
Item *pSWITCHEnMenu  = NULL; // 开关使能页
Item *pALARMMenu     = NULL; // 告警页
Item *pSMRMenu       = NULL; // 整流模块页
Item *pSCRMenu       = NULL; // 光伏模块页
Item *pACDMenu       = NULL; // 交流配电页
Item *pUSRMenu       = NULL;
Item *pUSR2Menu      = NULL;
Item *pRECORDMenu    = NULL; // 事件记录页

Item *pHisRECORDMenu = NULL;
Item* pSystemHistoryMenu = NULL;
Item* pSwitchHistoryMenu = NULL;
Item* pUserHistoryMenu = NULL;

Item *pPOWERRATEMenu = NULL;
Item *pSYSMenu       = NULL;
// Item *pSysParaSetMenu=NULL;
Item *pFactorySettingMenu  = NULL; // 工厂设置
Item *pClrRecordMenu       = NULL; // 清除记录
Item *pSYSINFO             = NULL;
Item *pBattMenu            = NULL;
Item *pBattParaSetMenu     = NULL;
Item *pBattBootSetMenu     = NULL;
Item *pBattTestSetMenu     = NULL;
Item *pSavePowrSetMenu     = NULL;
Item *pSleepSetMenu        = NULL; // 休眠参数页
Item *pAlarmSetMenu        = NULL; ////告警设置
Item *pAlarmParaSetMenu    = NULL; // 告警参数设置
Item *pAlarmRecordMenu     = NULL; // 告警记录
Item *pPowerOffSettingMenu     = NULL; // 下电设置
Item *pSetBranchParaMenu   = NULL; // 分路设置
Item *pDownParaSetCtrlMenu = NULL; // 下电操作设置
Item *pFactoryRecover      = NULL; // 恢复出厂设置
Item *pClrAlarmRecord      = NULL; // 清除告警记录
Item *pTimeMenu            = NULL;
Item *pCalibrationMenu     = NULL; // 电流校准设置页
Item *pCalibrationVMenu    = NULL; // 压校准设置页
/************************************界面列表定义**************************************************************/
const u8 *onofflist[] = {(const u8 *)"否", (const u8 *)"是", NULL};
void *OnOffLis[]      = {onofflist};
/************************************空开类型定义**************************************************************/
const u8 *switchTypelist[] = {(const u8 *)"JG", (const u8 *)"TY", NULL};
void *SwitchTypelist[]      = {switchTypelist};

/*************************************工作模式********************************************************************/
const u8 *Work_AC_Mode_Cur_List[] = {(const u8 *)"    ", (const u8 *)"尖峰", (const u8 *)"高峰", (const u8 *)"平段", (const u8 *)"低谷", NULL};

const u8 *workModList[]  = {(const u8 *)"浮充", (const u8 *)"均充", (const u8 *)"测试", (const u8 *)"放电", (const u8 *)"停电", NULL};
const u8 *workModList2[] = {(const u8 *)"    ", (const u8 *)"削峰", NULL};
const u8 *workModList3[] = {(const u8 *)"  ", (const u8 *)"CL", NULL};
const u8 *workModList4[] = {(const u8 *)"  ", (const u8 *)"SL", NULL};
void *Worklis[]          = {workModList, Work_AC_Mode_Cur_List, workModList2, workModList3, workModList4};

const u8 *swlist[]      = {(const u8 *)"休眠", (const u8 *)"开机", (const u8 *)"关机", (const u8 *)"--", NULL};
const u8 *limtCurlist[] = {(const u8 *)"限流", (const u8 *)"正常", (const u8 *)"故障", (const u8 *)"--", NULL};
void *Workstatuslist[]  = {limtCurlist, swlist};
void *SwitchModule[]    = {&swlist[1]};

const u8 *powerTypeList[] = {(const u8 *)"市电", (const u8 *)"交流油机", (const u8 *)"直流发电", (const u8 *)"电池供电", NULL};
void *PowerTypeList[] = {powerTypeList};

const u8 *PassWordList[] = {
    (const u8 *)"0",
    (const u8 *)"1",
    (const u8 *)"2",
    (const u8 *)"3",
    (const u8 *)"4",
    (const u8 *)"5",
    (const u8 *)"6",
    (const u8 *)"7",
    (const u8 *)"8",
    (const u8 *)"9",
    (const u8 *)"*",
    (const u8 *)"*",
    NULL,

};

void *PassList[] = {PassWordList, PassWordList, PassWordList, PassWordList};

const u8 *changemodlist[] = {(const u8 *)"浮充", (const u8 *)"均充", (const u8 *)"测试", (const u8 *)"无", NULL};
void *ChangeModList[]     = {changemodlist};

const u8 *threeandonephlist[] = {(const u8 *)"三相", (const u8 *)"单相", NULL};
void *ThreeAndOnephlist[]     = {threeandonephlist};

const u8 *downElist[] = {(const u8 *)"无", (const u8 *)"电压下电", (const u8 *)"时间下电", (const u8 *)"无", NULL};
void *DownElist[]     = {downElist};

const u8 *switchtypelist[]={(const u8 *)"已断开",(const u8 *)"单向",(const u8 *)"双向",NULL};
void *SwitchTypeList[]={switchtypelist};

const u8 * userDownList2[]={(const u8 *)"时间下电",(const u8 *)"电量下电", (const u8 *)"电压下电", NULL};
void *userDownlis2[]={userDownList2};

// const u8 * userlist2[]={ (const u8 *)"全部",(const u8 *)"移动",(const u8 *)"联通",(const u8 *)"电信",
//                         (const u8 *)"广电",(const u8 *)"铁塔",(const u8 *)"行业外",NULL};
const u8 * userlist2[]={ (const u8 *)"移动租户",(const u8 *)"联通租户",(const u8 *)"电信租户",
                        (const u8 *)"广电租户",(const u8 *)"行业外租户", (const u8 *)"铁塔自用", 
                        (const u8 *)"光伏", NULL};
void *UserListMenu2[]={userlist2};

// const u8 * userlist[]={ (const u8 *)"未定义",
// (const u8 *)"移动5G",(const u8 *)"移动其它",
// (const u8 *)"联通5G",(const u8 *)"联通其它",
// (const u8 *)"电信5G",(const u8 *)"电信其它",
// (const u8 *)"广电5G",(const u8 *)"广电其它",	
// (const u8 *)"铁塔"  ,(const u8 *)"行业外",
// NULL};	
const u8 *userlist[] = {
    (const u8 *)"无",(const u8 *)"移动5G",(const u8 *)"联通5G",(const u8 *)"电信5G",
    (const u8 *)"广电5G",(const u8 *)"移动其它",(const u8 *)"联通其它",(const u8 *)"电信其它",(const u8 *)"广电其它",
    (const u8 *)"行业外",(const u8 *)"包干型",(const u8 *)"计量型",(const u8 *)"移动2G",(const u8 *)"移动3G",
    (const u8 *)"移动4G",(const u8 *)"移动微波",(const u8 *)"移动传输",(const u8 *)"移动专网",(const u8 *)"联通2G",
    (const u8 *)"联通3G",(const u8 *)"联通4G",(const u8 *)"联通微波",(const u8 *)"联通传输",(const u8 *)"联通专网",
    (const u8 *)"电信2G",(const u8 *)"电信3G",(const u8 *)"电信4G",(const u8 *)"电信微波",(const u8 *)"电信传输",
    (const u8 *)"电信专网",(const u8 *)"广电2G",(const u8 *)"广电3G",(const u8 *)"广电4G",(const u8 *)"广电微波",
    (const u8 *)"广电传输",(const u8 *)"广电专网",(const u8 *)"FSU",(const u8 *)"地震仪",(const u8 *)"IDU",
    (const u8 *)"公安厅",(const u8 *)"公安局",(const u8 *)"海事局",(const u8 *)"中海油",(const u8 *)"无人机仓库",(const u8 *)"应急局",
    (const u8 *)"海兰信",(const u8 *)"六分科技",(const u8 *)"军民融合办",(const u8 *)"有线电视",(const u8 *)"交警监控",
    (const u8 *)"千寻网络",(const u8 *)"航标处",(const u8 *)"光伏",(const u8 *)"自定义",NULL
};			
void *UserListMenu[]={userlist};

const BranchUserType enums[] = {
        NO_NETWORK, MOBILE_5G, UNION_5G, TELECOM_5G, BROADCAST_5G,
        MOBILE_OTHER, UNION_OTHER, TELECOM_OTHER, BROADCAST_OTHER,
        OUT_INDUSTRY, FLAT_RATE, METERED, MOBILE_2G, MOBILE_3G,
        MOBILE_4G, MOBILE_MICROWAVE, MOBILE_TRANSMISSION, MOBILE_PRIVATE_NETWORK,
        UNION_2G, UNION_3G, UNION_4G, UNION_MICROWAVE, UNION_TRANSMISSION,
        UNION_PRIVATE_NETWORK, TELECOM_2G, TELECOM_3G, TELECOM_4G,
        TELECOM_MICROWAVE, TELECOM_TRANSMISSION, TELECOM_PRIVATE_NETWORK,
        BROADCAST_2G, BROADCAST_3G, BROADCAST_4G, BROADCAST_MICROWAVE,
        BROADCAST_TRANSMISSION, BROADCAST_PRIVATE_NETWORK, FSU, SEISMOGRAPH,
        IDU, PUBLIC_SECURITY_HALL, PUBLIC_SECURITY_BUREAU, MARITIME_BUREAU,
        CHINA_OIL, DRONE_WAREHOUSE, EMERGENCY_BUREAU, HAILANXIN,
        SIXTH_DIVISION_TECHNOLOGY, MILITARY_CIVIL_INTEGRATION_OFFICE,
        CABLE_TV, TRAFFIC_POLICE_MONITORING, QIANXUN_NETWORK, BUOY_SERVICE,
        PHOTOVOLTAIC, CUSTOM
};

// 全局变量
const u8 enumToOrder[0x3D] = {
    0,  0, 1,  2,  3,  4,  5,  6,  7,  8,  0, 0, 0, 0, 0, 0, 9,  10, 11, 12, 13,
    14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33,
    34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53
};

u8 *ssnList[]={gpSysData->ssn,NULL};
void *SSNList[]={ssnList};
u8 *csnList[]={gpSysData->csn,NULL};
void *CSNList[]={csnList};

const u8 *SensorStatusList[] = {
    (const u8 *)"未接入",
    (const u8 *)"正常",
    (const u8 *)"故障",
    NULL
};
void *SensorStatusListMenu[] = {SensorStatusList};

/*********************************************************************************************************************/
u8 CheckParaBoundary(u16 *para,s16 l,s16 h)
{
    if(*(s16 *)para>h)
    { 
        *(s16 *)para=h;  
        return 1;
    }//上限 
    if(*(s16 *)para<l)
    { 
        *(s16 *)para=l;   
        return 2;
    }//下限
    return 0;
}


u8 CheckParaBoundary8(u8 *para,u8 l,u8 h)
{
    if(*para>h)
    {
        *para=h;
        return 1;
    }//上限 
    if(*para<l)
    {
        *para=l;   
        return 2;
    }//下限
    return 0;
}

// 通用边界检查
static void CheckBoundary(void* data, u8 dataSize, u16 minVal, u16 maxVal) {
    if (dataSize == 1) {
        u8* val = (u8*)data;
        *val = (*val < minVal) ? minVal : (*val > maxVal) ? maxVal : *val;
    } else if (dataSize == 2) {
        u16* val = (u16*)data;
        *val = (*val < minVal) ? minVal : (*val > maxVal) ? maxVal : *val;
    }
}

void *SetLimit(u8 type, u16 min = 0, u16 max = 0) // 门限值设置函数
{
    static u8 _addr = 0;
    void *p         = NULL;

    if (type == 0) {

        _addr = 0;
    } else if (type == 1) {

        ((paralimit16 *)&pParaLimitBuff[_addr])->min = min;
        ((paralimit16 *)&pParaLimitBuff[_addr])->max = max;
        p                                            = &pParaLimitBuff[_addr];
        _addr += 4;

    } else if (type == 2) {

        ((paralimit8 *)&pParaLimitBuff[_addr])->min = (u8)min;
        ((paralimit8 *)&pParaLimitBuff[_addr])->max = (u8)max;
        p                                           = &pParaLimitBuff[_addr];
        _addr += 2;
    }

    return p;
}

void NbtoString(u8 dat, u8 *pbuff) // 两位数转字符串函数
{
    pbuff[0] = 0x30 + dat / 10;
    if (pbuff[0] < 0x31) pbuff[0] = ' ';
    pbuff[1] = 0x30 + dat % 10;
}

char *warnDisplay(u16 dat) // 生警字符串生成函数
{
    WarnStruct *pdat = (WarnStruct *)&dat;
    u32 *ptmp;

    ptmp = (u32 *)WarnTypeList[pdat->devType];

    /*
    if (pdat->devType == DEV_AC) {
        if (pdat->nb == 1) {
            strcat((char *)warnString, (const char *)"A相");
        } else if (pdat->nb == 2) {

            strcat((char *)warnString, (const char *)"B相");
        }

        else if (pdat->nb == 3) {
            strcat((char *)warnString, (const char *)"C相");
        }

        if (pdat->inputType == 0) {
            strcat((char *)warnString, (const char *)"输出");
        } else if (pdat->inputType == 1) {
            strcat((char *)warnString, (const char *)"市电");
        } else if (pdat->inputType == 2) {
            strcat((char *)warnString, (const char *)"油机");
        }
    } else if (pdat->devType == DEV_SMR) {
        u8 tmp[3] = {0, 0, 0};
        strcat((char *)warnString, (const char *)"模块");
        NbtoString(pdat->nb, tmp);
        strcat((char *)warnString, (const char *)tmp);

    } else if (pdat->devType == DEV_DC) {

        if (pdat->inputType == 1) {
            strcat((char *)warnString, (const char *)"电池组");
        } else if (pdat->inputType == 2) {
            strcat((char *)warnString, (const char *)"分路");
        }

        if (pdat->nb > 0) {
            u8 tmp[3] = {0, 0, 0};
            NbtoString(pdat->nb, tmp);
            strcat((char *)warnString, (const char *)tmp);
        }

    } else 
    */
    if (pdat->devType == DEV_SYS) {
        if (pdat->nb > 0) {
            u8 tmp[3] = {0, 0, 0};
            strcat((char *)warnString, (const char *)"第");
            NbtoString(pdat->nb, tmp);
            strcat((char *)warnString, (const char *)tmp);
            strcat((char *)warnString, (const char *)"通道");
        }
    } else if (pdat->devType == DEV_USER) {
    } else if (pdat->devType == DEV_SWITCH) {
        if (pdat->nb > 0) {
            u8 tmp[3] = {0, 0, 0};
            strcat((char *)warnString, (const char *)"第");
            NbtoString(pdat->nb, tmp);
            strcat((char *)warnString, (const char *)tmp);
            strcat((char *)warnString, (const char *)"分路");
        }
    }

    strcat((char *)warnString, (const char *)ptmp[pdat->warnType]);

    if (pdat->end == 1) {
        strcat((char *)warnString, (const char *)" 恢复");
    }
    return 0;
}

//*******************************************界面显示函数*******************************************************
u8 SetScreenItem(Item *pItem, u8 *pContext = NULL, void *plink = NULL, u8 *pParalist = NULL, u8 CtrlType = 0, void *pPqraLimit = NULL)
{
    static Item *pset = NULL;
    if (pItem != NULL) {
        pset = pItem;
    }
    if (pset == NULL) return 0;
    pset->st_pContext  = (u32)pContext;
    pset->st_plink     = plink;
    pset->st_pParalist = pParalist;
    pset->st_CtrlType  = CtrlType;

    pset->st_pParaLimit = pPqraLimit;
    pItem->dec          = 0;
    pset++;
    return 1;
}

void SetScreenItemSelectFirst(Item *pItem)
{
    pItem->dec = 1; // 设置进入界面后即为选择翻页
}

//**********************************************零级菜单*****************************************
u8 ItemPassWord(void *p) // 密码界面
{
    pPASSWORD = pdisPlayItem;

    SetScreenItem(pPASSWORD, (u8 *)"密码: %x%x%x%x", PassList, passwordshow, MODIFI_PARA);
    SetScreenItem(NULL); // 结束
    return 0;
}
u8 ItemDCDMenu(void *p) // 主界面
{
    pDCDMenu                       = pdisPlayItem;

    // SetScreenItem(pDCDMenu, (u8 *)"%l  %l %l %l %l", Worklis, pdisDisPlayData, NONE_DO);
    SetScreenItem(pDCDMenu, (u8 *)"供电类型    %l", PowerTypeList, (u8*)&switchModule.powerSource, NONE_DO);
    SetScreenItem(NULL,     (u8 *)"输入电压       %F.2V", &switchModule.systemVoltage , 0, SCREEN_FOUR_BYTE);
    // SetScreenItem(NULL,     (u8 *)"输入电压       %F.2V", &gpSysData->dcvotage , 0, SCREEN_FOUR_BYTE);
    SetScreenItem(NULL,     (u8 *)"输出总电流     %F.2A", &switchModule.totalCurrent, 0, SCREEN_FOUR_BYTE);
    SetScreenItem(NULL,     (u8 *)"总功率        %F.2kW", &switchModule.totalPower, 0, SCREEN_FOUR_BYTE);
    SetScreenItem(NULL); // 结束
    return 0;
}

u8 DCDActiv(void *p)
{
    return 0;
}

//***********************************************一级菜单*****************************************
u8 ItemMainMenu(void *p) // 主菜单
{
    pMainMenu = pdisPlayItem;
    SetScreenItem(pMainMenu, (u8 *)"设置", &passWord, (u8 *)(&pSetPara), NEXT_SCREEN);
    SetScreenItem(NULL,      (u8 *)"实时告警", NULL, (u8 *)(&pALARMMenu), NEXT_SCREEN);
    SetScreenItem(NULL,      (u8 *)"分路信息", NULL, (u8 *)(&pBranchInfoMenu), NEXT_SCREEN);
    SetScreenItem(NULL,      (u8 *)"传感器信息", NULL, (u8 *)(&pSensorInfoMenu), NEXT_SCREEN);
    SetScreenItem(NULL,      (u8 *)"用户信息", NULL, (u8 *)(&pUSR2Menu), NEXT_SCREEN);
    SetScreenItem(NULL,      (u8 *)"历史记录", NULL, (u8 *)(&pRECORDMenu), NEXT_SCREEN);
    // SetScreenItem(NULL,        (u8 *)"配电信息"  ,NULL,(u8 *)(&pUSRMenu),NEXT_SCREEN);
    // SetScreenItem(NULL,        (u8 *)"电费测算"  ,NULL,(u8 *)(&pPOWERRATEMenu),NEXT_SCREEN);
    SetScreenItem(NULL); // 结束

    return 0;
}
//***********************************************二级菜单*****************************************
u8 ItemSetPara(void *p) // 设置
{
    pSetPara = pdisPlayItem;
    // SetScreenItem(pSetPara, (u8 *)"参数设置", NULL, (u8 *)(&pSYSMenu), NEXT_SCREEN);
    SetScreenItem(pSetPara, (u8 *)"下电设置", NULL, (u8 *)(&pPowerOffSettingMenu), NEXT_SCREEN);
    SetScreenItem(NULL, (u8 *)"工厂设置 ", NULL, (u8 *)(&pFactorySettingMenu), NEXT_SCREEN); //
    SetScreenItem(NULL, (u8 *)"清除记录 ", NULL, (u8 *)(&pClrRecordMenu), NEXT_SCREEN);
    SetScreenItem(NULL, (u8 *)"系统信息 ", NULL, (u8 *)(&pSYSINFO), NEXT_SCREEN);
    SetScreenItem(NULL); // 结束//14
    return 0;
}

u8 ItempSysInfoMenu(void *p)                            //系统信息
{
    ssnList[0]=gpSysData->ssn;
    csnList[0]=gpSysData->csn;
	pdisDisPlayData[0]=0;
	
	pSYSINFO=pdisPlayItem;
	SetScreenItem(pSYSINFO,    (u8 *)"硬件版本 %F.2"  ,&gpSysData->hardwareVer,NULL,SCREEN_TWO_BYTE);	
	SetScreenItem(NULL,        (u8 *)"软件版本 %F.2"  ,&gpSysData->softwareVer,NULL,SCREEN_TWO_BYTE);	
	SetScreenItem(NULL,        (u8 *)"字库版本 1.0"  ,NULL,NULL,NONE_DO);	
	SetScreenItem(NULL,        (u8 *)"C/SN:%l"  ,CSNList,pdisDisPlayData,NONE_DO);	
	SetScreenItem(NULL,        (u8 *)"S/SN:%l"  ,SSNList,pdisDisPlayData,NONE_DO);	
	SetScreenItem(NULL);//结束
	return 0;
}

u8 PowerOffSettingMenu(void *p)
{
    pPowerOffSettingMenu = pdisPlayItem;
	pdisDisPlayData[0] = switchModule.powerOffEnabled;
    SetScreenItem(pPowerOffSettingMenu, (u8 *)"下电使能     %l" , OnOffLis, &pdisDisPlayData[0], MODIFI_PARA);
    SetScreenItem(NULL, (u8 *)"分路设置", NULL, (u8 *)(&pSetBranchParaMenu), NEXT_SCREEN);
    SetScreenItem(NULL);
    return 0;
}

u8 PowerOffSettingActiv(void *p)
{
    Screen *pCurrentScreen = (Screen *)p;
    if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist == &pdisDisPlayData[0])
    {
        if(genterflag==1)
        {         
            genterflag=0;
            switchModule.powerOffEnabled = pdisDisPlayData[0];
            pgh5270->writeI2C(SWITCH_PARA_ADDRESS - 1, (u8*)&switchModule.powerOffEnabled, sizeof(switchModule.powerOffEnabled));
        }
    }
    if(pCurrentScreen->m_EnterStatus == 0)
	{
        pdisDisPlayData[0] = switchModule.powerOffEnabled;
    }
    return 0;
}

u8 ItemALARMMenu(void *p) // 实时告警
{
    pALARMMenu=pdisPlayItem;
    pdisDisPlayData[0]=0;
    SetScreenItem(pALARMMenu,(u8 *)"告警数 :%O/$O"  ,gmodulemange.pAlarmTableCtr,NULL,MODIFI_PARA);
    SetScreenItem(NULL, (u8 *)"%l"   ,WarnList, pdisDisPlayData,0);
    SetScreenItem(NULL);//结束
    return 0;
}

// gmodulemange.pAlarmTableCtr[0]: 当前告警表的读取指针。
// gmodulemange.pAlarmTableCtr[1]: 当前告警表的最大有效索引。
// gmodulemange.palarmtable[]: 告警表数组，存储具体的告警代码。
// warnString[]: 用于存储格式化的告警字符串。
// warnDisplay(u16 alarmCode): 显示告警信息的函数。

u8 WarnMenuActiv(void *p) // 实时告警显示刷新
{
    static u8 precount = 0;
    u16 tmp            = 0;

    if (gmodulemange.pAlarmTableCtr[0] > gmodulemange.pAlarmTableCtr[1]) {
        gmodulemange.pAlarmTableCtr[0] = gmodulemange.pAlarmTableCtr[1];
    }
    if (gmodulemange.pAlarmTableCtr[0] == 0) {
        gmodulemange.pAlarmTableCtr[0] = 1;
    }

    if (gmodulemange.pAlarmTableCtr[1] == 0) {
        gmodulemange.pAlarmTableCtr[0] = 0;
        memset(warnString, 0, 20);
    }

    if (precount == gmodulemange.pAlarmTableCtr[0]) return 0; // 如果当前读取指针与上次处理的指针相同，说明没有新的告警，直接返回。

    tmp = gmodulemange.palarmtable[gmodulemange.pAlarmTableCtr[0] - 1]; // 实时告警记录
    if (tmp == 0) return 0;

    memset(warnString, 0, 20); // 清空告警字符串
    warnDisplay(tmp);

    precount = gmodulemange.pAlarmTableCtr[0]; // 更新上次处理的指针
    return 0;
}

u8 ItemSensorInfoMenu(void *p) // 传感器信息
{
    pSensorInfoMenu = pdisPlayItem;
    pdisDisPlayData[0] = 0; // 传感器索引
    SetScreenItem(pSensorInfoMenu, (u8 *)"市电传感器 %l",SensorStatusListMenu, &pdisDisPlayData[0], SCREEN_ONE_BYTE);
    SetScreenItem(NULL, (u8 *)"油机1传感器 %l", SensorStatusListMenu, &pdisDisPlayData[1], SCREEN_ONE_BYTE);
    SetScreenItem(NULL, (u8 *)"油机2传感器 %l", SensorStatusListMenu, &pdisDisPlayData[2], SCREEN_ONE_BYTE);
    SetScreenItem(NULL); // 结束
    return 0;
}

u8 SensorInfoActiv(void *p)
{
    if(sensorWarning.noSensor_AI1_Or_Fault)
    {
        pdisDisPlayData[0] = 0; // 市电传感器未接入或故障
    }
    else
    {
        pdisDisPlayData[0] = sensorWarning.sensor_AI1_Fault ? 2 : 1; // 市电传感器状态
    }
    if(sensorWarning.noSensor_AI2_Or_Fault)
    {
        pdisDisPlayData[1] = 0; // 油机1传感器未接入或故障
    }
    else
    {
        pdisDisPlayData[1] = sensorWarning.sensor_AI2_Fault ? 2 : 1; // 油机1传感器状态
    }
    if(sensorWarning.noSensor_AI3_Or_Fault)
    {
        pdisDisPlayData[2] = 0; // 油机2传感器未接入或故障
    }
    else
    {
        pdisDisPlayData[2] = sensorWarning.sensor_AI3_Fault ? 2 : 1; // 油机2传感器状态
    }
    return 0;
}

u8 ItemBranchInfoMenu(void *p) // 分路信息
{
    pBranchInfoMenu = pdisPlayItem;
    pdisDisPlayData[1] = MAX_MODULES;
    pdisDisPlayData[0] = 1;
    SetScreenItem(pBranchInfoMenu, (u8 *)"%O/$O  分路:$O", &pdisDisPlayData[0], NULL, MODIFI_PARA);
    SetScreenItem(NULL, (u8 *)"开关类型    %l" ,      SwitchTypeList ,&pdisDisPlayData[19],NONE_DO);
    // SetScreenItem(NULL, (u8 *)" %l", SwitchModule, &pdisDisPlayData[12], MODIFI_PARA); // 0 1
    SetScreenItem(NULL, (u8 *)"电压       %F.2V", &pdisDisPlayData[3], 0, SCREEN_FOUR_BYTE);
    SetScreenItem(NULL, (u8 *)"电流       %F.2A", &pdisDisPlayData[7], 0, SCREEN_FOUR_BYTE);
    SetScreenItem(NULL, (u8 *)"功率      %F.2kW", &pdisDisPlayData[11], 0, SCREEN_FOUR_BYTE);
    SetScreenItem(NULL, (u8 *)"电量     %G.2kWh",   &pdisDisPlayData[15],0,SCREEN_FOUR_BYTE);
    SetScreenItem(NULL); // 结束
    return 0;
}

u8 GetOnlineModuleAddr(u8 displayIndex) {
    if(displayIndex >= switchModule.onlineCount) return 0;
    return switchModule.onlineIndexMap[displayIndex];
}

u8 BranchInfoActiv(void *p)
{
    u8& displayIndex = pdisDisPlayData[0];
    u8& moduleCount = pdisDisPlayData[1];
    moduleCount = switchModule.onlineCount;
    if(moduleCount == 0)
    {
        return 1;
    }

    if(displayIndex > moduleCount)
    {
        displayIndex = 1;
    }
    if(displayIndex < 1)
    {
        displayIndex = moduleCount;
    }

	// u8 moduleIndex = GetOnlineModuleAddr(displayIndex - 1) - 1;
    u8 moduleIndex = displayIndex - 1;
    // pdisDisPlayData[2] = moduleIndex + 1; // 显示地址
    u8 slotAddress = switchModule.onlineIndexMap[moduleIndex];
    pdisDisPlayData[2] = slotAddress; // 显示地址
    ModuleState& state = switchModule.moduleStates[slotAddress - 1];
	*(u32*)&pdisDisPlayData[3] = state.voltage;
	*(s32*)&pdisDisPlayData[7] = state.current;
	*(s32*)&pdisDisPlayData[11] = state.power;
	*(u32*)&pdisDisPlayData[15] = state.energyOut;
    pdisDisPlayData[19] = state.switchType;
	return 0;
}

u8 ItemUserInfoMenu(void *p) // 用户信息
{
    pdisDisPlayData[0] = USER_GROUP_ALL;    //选择分路
    pdisDisPlayData[1] = USER_GROUP_TOWER;  // 分路总数 range: USER_GROUP_MOBILE ~ USER_GROUP_TOWER

    pUSR2Menu=pdisPlayItem;
    if(pUSR2Menu!=NULL)
    {
        SetScreenItem(pUSR2Menu,   (u8 *)"租户  %l" ,      UserListMenu2 , &pdisDisPlayData[0], MODIFI_PARA);
        SetScreenItem(NULL,        (u8 *)"电流  %F.2A",    &pdisDisPlayData[2], 0, SCREEN_TWO_BYTE); 	
        SetScreenItem(NULL,        (u8 *)"电量  %G.2kWh",  &pdisDisPlayData[4], 0, SCREEN_FOUR_BYTE); 
        SetScreenItem(NULL,        (u8 *)"百分比 %G.1%",   &pdisDisPlayData[8], 0, SCREEN_TWO_BYTE); 
        // SetScreenItem(NULL,        (u8 *)"百分比 %d%",   &pdisDisPlayData[8], 0, SCREEN_TWO_BYTE); 
        // SetScreenItem(NULL,        (u8 *)"电量2  %G.1KWH", &pdisDisPlayData[10],0,SCREEN_FOUR_BYTE);
        SetScreenItem(NULL);
        SetScreenItemSelectFirst(pUSR2Menu);
        return 1;
    }
    else 
        return 0;
}

u8 UserInfoActiv(void *p)
{
    u8& displayIndex = pdisDisPlayData[0];

    TenantStats& state = switchModule.tenantStats[displayIndex];
    *(u16*)&pdisDisPlayData[2] = state.currentSum;
	*(u32*)&pdisDisPlayData[4] = state.energySum;
	*(u16*)&pdisDisPlayData[8] = state.percentage;
    return 0;
}

u8 ItemHistoryRecordMenu(void *p) // 历史记录
{
    pHisRECORDMenu = pdisPlayItem;
    if(pdisDisPlayData[0] > HIS_RECORD_NUM)
        pdisDisPlayData[0] = 1; // 记录索引
    pdisDisPlayData[1] = HIS_RECORD_NUM; // 记录总数
    pdisDisPlayData[22] = 1;
    pdisDisPlayData[46] = 0;
    SetScreenItem(pHisRECORDMenu, (u8 *)"历史记录 %O/$O", &pdisDisPlayData[0], NULL, MODIFI_PARA);
    // 具备计量设备整体及各分户(路)的电压、电流、功率、电能功能，并具备统计设备整体及各分户(路)的功率、电量功能。
    SetScreenItem(NULL, (u8 *)"%d/%D/%D %D:%D:%D", &pdisDisPlayData[2], 0, 0);
    SetScreenItem(NULL, (u8 *)"系统数据", NULL, (u8*)&pSystemHistoryMenu, NEXT_SCREEN);
    // SetScreenItem(NULL, (u8 *)"系统电压 %F.2V", &pdisDisPlayData[2], 0, SCREEN_FOUR_BYTE);
    // SetScreenItem(NULL, (u8 *)"系统电流 %F.2A", &pdisDisPlayData[6], 0, SCREEN_FOUR_BYTE);
    // SetScreenItem(NULL, (u8 *)"系统功率 %F.2kW", &pdisDisPlayData[10], 0, SCREEN_FOUR_BYTE);
    // SetScreenItem(NULL, (u8 *)"系统电量 %G.2kWh", &pdisDisPlayData[14], 0, SCREEN_FOUR_BYTE);
    SetScreenItem(NULL, (u8 *)"分路数据", NULL, (u8*)&pSwitchHistoryMenu, NEXT_SCREEN);
    // SetScreenItem(NULL, (u8 *)"分路记录 %O/$O 槽位 $O", &pdisDisPlayData[22], NULL, MODIFI_PARA);
    // SetScreenItem(NULL, (u8 *)"分路电压 %F.2V", &pdisDisPlayData[26], 0, SCREEN_FOUR_BYTE);
    // SetScreenItem(NULL, (u8 *)"分路电流 %F.2A", &pdisDisPlayData[30], 0, SCREEN_FOUR_BYTE);
    // SetScreenItem(NULL, (u8 *)"分路功率 %F.2kW", &pdisDisPlayData[34], 0, SCREEN_FOUR_BYTE);
    // SetScreenItem(NULL, (u8 *)"分路电量 %G.2kWh", &pdisDisPlayData[38], 0, SCREEN_FOUR_BYTE);
    SetScreenItem(NULL, (u8 *)"租户数据", NULL, (u8*)&pUserHistoryMenu, NEXT_SCREEN);
    // SetScreenItem(NULL, (u8 *)"租户 %l", UserListMenu2, &pdisDisPlayData[46], MODIFI_PARA);
    // SetScreenItem(NULL, (u8 *)"租户电流 %F.2A", &pdisDisPlayData[50], 0, SCREEN_TWO_BYTE);
    // SetScreenItem(NULL, (u8 *)"租户功率 %F.2A", &pdisDisPlayData[52], 0, SCREEN_TWO_BYTE);
    // SetScreenItem(NULL, (u8 *)"租户电量 %G.2kWh", &pdisDisPlayData[56], 0, SCREEN_FOUR_BYTE);

    SetScreenItem(NULL); // 结束
    return 0;
}

extern u8 historyIndexMapping[HIS_RECORD_NUM];
extern u8 historyValidDataNum;
// 获取对应历史记录的实际索引号
int getHistoricalRecordIndex(u8 displayIndex) {
    if (displayIndex < 1 || displayIndex > HIS_RECORD_NUM) {
        return -1; // 索引越界，返回错误
    }

    u8 actualIndex = historyIndexMapping[displayIndex - 1];
    if (actualIndex >= HIS_RECORD_NUM) {
        return -1; // 索引越界，返回错误
    }

    return actualIndex; // 返回对应的实际索引号
}

u8 HistoryRecordActiv(void *p)
{
    // Screen *pCurrentScreen=(Screen *)p;

    u8& displayIndex = pdisDisPlayData[0];
    u8& recordCount = pdisDisPlayData[1];
    recordCount = historyValidDataNum; // 有效记录数量
    if (recordCount == 0) {
        return 1; // 没有记录
    }
    if (displayIndex > recordCount) {
        displayIndex = 1; // 超出范围，重置为1
    }
    if (displayIndex < 1) {
        displayIndex = recordCount; // 小于1，重置为最大记录数
    }

    // 获取记录索引
    u8 recordIndex = getHistoricalRecordIndex(displayIndex); // 索引从0开始

    // 获取记录数据
    if (recordIndex >= HIS_RECORD_NUM) {
        return 1; // 索引越界，返回错误
    }

    SystemHistory& systemRecord = switchModule.systemHistory[recordIndex];
    // *(u32*)&pdisDisPlayData[2] = systemRecord.systemVoltage; // 系统电压
    // *(s32*)&pdisDisPlayData[6] = systemRecord.totalCurrent; // 系统电流
    // *(s32*)&pdisDisPlayData[10] = systemRecord.totalPower; // 系统功率
    // *(u32*)&pdisDisPlayData[14] = systemRecord.totalEnergyOut; // 系统电量
    *(u16*)&pdisDisPlayData[2] = systemRecord.UpdateTimeYear; // 记录时间
    pdisDisPlayData[4] = systemRecord.UpdateTimeMonth; // 记录时间
    pdisDisPlayData[5] = systemRecord.UpdateTimeDay; // 记录时间
    pdisDisPlayData[6] = systemRecord.UpdateTimeHour;
    pdisDisPlayData[7] = systemRecord.UpdateTimeMinute;
    pdisDisPlayData[8] = systemRecord.UpdateTimeSecond;

    // u8& branchIndex = pdisDisPlayData[22]; // 分路记录索引
    // u8& branchCount = pdisDisPlayData[23]; // 分路记录总数
    // branchCount = systemRecord.onlineCount;

    // if (branchCount == 0) {
    //     branchIndex = 0; // 没有分路记录，重置为1
    // } else if (branchIndex > branchCount) {
    //     branchIndex = 1; // 超出范围，重置为1
    // } else if (branchIndex < 1) {
    //     branchIndex = branchCount; // 小于1，重置为最大分路数
    // }

    // 获取分路记录索引
    // u8 branchRecordIndex = branchIndex - 1; // 索引从0开始
    // SwitchHistory& historyData = systemRecord.switchHistory[branchRecordIndex];
    // pdisDisPlayData[24] = systemRecord.switchHistory[branchRecordIndex].slotAddr; // 分路地址

    // *(u32*)&pdisDisPlayData[26] = historyData.switchVoltage; // 分路电压
    // *(s32*)&pdisDisPlayData[30] = historyData.switchCurrent; // 分路电流
    // *(s32*)&pdisDisPlayData[34] = historyData.switchPower; // 分路功率
    // *(u32*)&pdisDisPlayData[38] = historyData.switchEnergyOut; // 分路电量

    // u8& tenantIndex = pdisDisPlayData[46]; // 租户记录索引
    // pdisDisPlayData[47] = MAX_TENANTS; // 租户记录总数
    // if (tenantIndex > MAX_TENANTS) {
    //     tenantIndex = 1; // 超出范围，重置为1
    // } else if (tenantIndex < 1) {
    //     tenantIndex = MAX_TENANTS; // 小于1，重置为最大租户数
    // }

    // UserHistory& userData = systemRecord.userHistory[tenantIndex];
    // *(u16*)&pdisDisPlayData[50] = userData.userCurrent; // 租户电流
    // *(s32*)&pdisDisPlayData[52] = userData.userPower; // 租户功率
    // *(u32*)&pdisDisPlayData[56] = userData.userEnergyOut; // 租户电量

    return 0;
}

u8 ItemSystemHistoryMenu(void* p) // 系统记录
{
    pSystemHistoryMenu = pdisPlayItem;
    SetScreenItem(pSystemHistoryMenu, (u8 *)"系统电压 %F.2V", &pdisDisPlayData[2], 0, SCREEN_FOUR_BYTE);
    SetScreenItem(NULL, (u8 *)"系统电流 %F.2A", &pdisDisPlayData[6], 0, SCREEN_FOUR_BYTE);
    SetScreenItem(NULL, (u8 *)"系统功率 %F.2kW", &pdisDisPlayData[10], 0, SCREEN_FOUR_BYTE);
    SetScreenItem(NULL, (u8 *)"系统电量 %G.2kWh", &pdisDisPlayData[14], 0, SCREEN_FOUR_BYTE);
    SetScreenItem(NULL); // 结束
    return 0;
}

u8 ItemSystemHistoryActive(void* p)
{
    // Screen *pCurrentScreen=(Screen *)p;
    u8& displayIndex = pdisDisPlayData[0];
    // 获取记录索引
    u8 recordIndex = getHistoricalRecordIndex(displayIndex); // 索引从0开始
    // 获取记录数据
    if (recordIndex >= HIS_RECORD_NUM) {
        return 1; // 索引越界，返回错误
    }
    
    SystemHistory& systemRecord = switchModule.systemHistory[recordIndex];
    *(u32*)&pdisDisPlayData[2] = systemRecord.systemVoltage; // 系统电压
    *(s32*)&pdisDisPlayData[6] = systemRecord.totalCurrent; // 系统电流
    *(s32*)&pdisDisPlayData[10] = systemRecord.totalPower; // 系统功率
    *(u32*)&pdisDisPlayData[14] = systemRecord.totalEnergyOut; // 系统电量
	
	return 0;
}

u8 ItemSwitchHistoryMenu(void* p) // 分路记录
{
    pSwitchHistoryMenu = pdisPlayItem;
    pdisDisPlayData[1] = 1;
    SetScreenItem(pSwitchHistoryMenu, (u8 *)"分路 %O/$O 槽位 $O", &pdisDisPlayData[2], NULL, MODIFI_PARA);
    SetScreenItem(NULL, (u8 *)"电压 %F.2V", &pdisDisPlayData[6], 0, SCREEN_FOUR_BYTE);
    SetScreenItem(NULL, (u8 *)"电流 %F.2A", &pdisDisPlayData[10], 0, SCREEN_FOUR_BYTE);
    SetScreenItem(NULL, (u8 *)"功率 %F.2kW", &pdisDisPlayData[14], 0, SCREEN_FOUR_BYTE);
    SetScreenItem(NULL, (u8 *)"电量 %G.2kWh", &pdisDisPlayData[18], 0, SCREEN_FOUR_BYTE);
    SetScreenItem(NULL); // 结束
    return 0;
}

u8 ItemSwitchHistoryActive(void* p)
{
    // Screen *pCurrentScreen=(Screen *)p;
    u8& displayIndex = pdisDisPlayData[0];
    // 获取记录索引
    u8 recordIndex = getHistoricalRecordIndex(displayIndex); // 索引从0开始
    // 获取记录数据
    if (recordIndex >= HIS_RECORD_NUM) {
        return 1; // 索引越界，返回错误
    }
    SystemHistory& systemRecord = switchModule.systemHistory[recordIndex];

    u8& branchIndex = pdisDisPlayData[2]; // 分路记录索引
    u8& branchCount = pdisDisPlayData[3]; // 分路记录总数
    branchCount = systemRecord.onlineCount;

    if (branchCount == 0) {
        branchIndex = 0; // 没有分路记录，重置为1
    } else if (branchIndex > branchCount) {
        branchIndex = 1; // 超出范围，重置为1
    } else if (branchIndex < 1) {
        branchIndex = branchCount; // 小于1，重置为最大分路数
    }
    // 获取分路记录索引
    u8 branchRecordIndex = branchIndex - 1; // 索引从0开始
    SwitchHistory& historyData = systemRecord.switchHistory[branchRecordIndex];
    pdisDisPlayData[4] = systemRecord.switchHistory[branchRecordIndex].slotAddr; // 分路地址

    *(u32*)&pdisDisPlayData[6] = historyData.switchVoltage; // 分路电压
    *(s32*)&pdisDisPlayData[10] = historyData.switchCurrent; // 分路电流
    *(s32*)&pdisDisPlayData[14] = historyData.switchPower; // 分路功率
    *(u32*)&pdisDisPlayData[18] = historyData.switchEnergyOut; // 分路电量

    return 0;
}

u8 ItemUserHistoryMenu(void* p) // 租户记录
{
    pUserHistoryMenu = pdisPlayItem;
    pdisDisPlayData[2] = 0;
    SetScreenItem(pUserHistoryMenu, (u8 *)"租户 %l", UserListMenu2, &pdisDisPlayData[2], MODIFI_PARA);
    SetScreenItem(NULL, (u8 *)"电流 %F.2A", &pdisDisPlayData[3], 0, SCREEN_TWO_BYTE);
    SetScreenItem(NULL, (u8 *)"功率 %F.2kW", &pdisDisPlayData[5], 0, SCREEN_FOUR_BYTE);
    SetScreenItem(NULL, (u8 *)"电量 %G.2kWh", &pdisDisPlayData[9], 0, SCREEN_FOUR_BYTE);
    SetScreenItem(NULL); // 结束
    return 0;
}

u8 ItemUserHistoryActive(void* p)
{
    // Screen *pCurrentScreen=(Screen *)p;
    u8& displayIndex = pdisDisPlayData[0];
    // 获取记录索引
    u8 recordIndex = getHistoricalRecordIndex(displayIndex); // 索引从0开始
    // 获取记录数据
    if (recordIndex >= HIS_RECORD_NUM) {
        return 1; // 索引越界，返回错误
    }
    SystemHistory& systemRecord = switchModule.systemHistory[recordIndex];
    u8& tenantIndex = pdisDisPlayData[2]; // 租户记录索引

    UserHistory& userData = systemRecord.userHistory[tenantIndex];
    *(u16*)&pdisDisPlayData[3] = userData.userCurrent; // 租户电流
    *(s32*)&pdisDisPlayData[5] = userData.userPower; // 租户功率
    *(u32*)&pdisDisPlayData[9] = userData.userEnergyOut; // 租户电量

    return 0;
}

u8 ItemRECORDMenu(void *p) // 告警记录
{
    pRECORDMenu = pdisPlayItem;
    SetScreenItem(pRECORDMenu, (u8 *)"告警记录", NULL, (u8 *)(&pAlarmRecordMenu), NEXT_SCREEN);
    SetScreenItem(NULL, (u8 *)"历史数据记录", NULL, (u8 *)(&pHisRECORDMenu), NEXT_SCREEN);
    SetScreenItem(NULL); // 结束
    return 1;
}

//***********************************************三级菜单*****************************************
u8 ItemSYSMenu(void *p) // 参数设置
{
    pSYSMenu = pdisPlayItem;
    // SetScreenItem(pSYSMenu, (u8 *)"电池设置", NULL, (u8 *)(&pBattMenu), NEXT_SCREEN);
    //SetScreenItem(NULL, (u8 *)"节能设置 ", NULL, (u8 *)&pSavePowrSetMenu, NEXT_SCREEN); //
    SetScreenItem(NULL, (u8 *)"告警设置 ", NULL, (u8 *)&pAlarmSetMenu, NEXT_SCREEN);
    // SetScreenItem(NULL, (u8 *)"下电设置", NULL, (u8 *)&pDownParaSetMenu, NEXT_SCREEN);
    SetScreenItem(NULL); // 结束//14
    return 0;
}

u8 ItemFactorySet(void *p) // 工厂设置
{
    pdisDisPlayData[0]            = pgSysPara->gGetEnergyDay;
    pdisDisPlayData[1]            = pgSysPara->gmonitorAddr;
    (*(u16 *)&pdisDisPlayData[2]) = pgSysPara->gRateCurr;
    (*(u16 *)&pdisDisPlayData[4]) = pgSysPara->gdiverter;
    pdisDisPlayData[6]            = pgSysPara->gbeeEnable;
    pdisDisPlayData[7]            = pgSysPara->gSinglePhase;
    pdisDisPlayData[8]            = pgSysPara->gcheckBatt;

    pFactorySettingMenu = pdisPlayItem;
    SetScreenItem(pFactorySettingMenu, (u8 *)"时间设置        ", NULL, (u8 *)(&pTimeMenu), NEXT_SCREEN);
    // SetScreenItem(NULL, (u8 *)"电流校准       ", NULL, (u8 *)(&pCalibrationMenu), NEXT_SCREEN);
    SetScreenItem(NULL, (u8 *)"电压校准      ", NULL, (u8 *)(&pCalibrationVMenu), NEXT_SCREEN); //
    // SetScreenItem(NULL, (u8 *)"交流校准      ", NULL,(u8 *)(&pCalibrationACMenu),NEXT_SCREEN);
    // SetScreenItem(NULL, (u8 *)"抄表日       %D日", &pdisDisPlayData[0], &pgSysPara->gGetEnergyDay, MODIFI_PARA);
    // SetScreenItem(NULL, (u8 *)"通信地址      %D", &pdisDisPlayData[1], &pgSysPara->gmonitorAddr, MODIFI_PARA);
    // SetScreenItem(NULL, (u8 *)"模块限流点    %d%", &pdisDisPlayData[2], (u8 *)&pgSysPara->gRateCurr, MODIFI_PARA | SCREEN_TWO_BYTE);
    // SetScreenItem(NULL, (u8 *)"分流器量程    %dA", &pdisDisPlayData[4], (u8 *)&pgSysPara->gdiverter, MODIFI_PARA | SCREEN_TWO_BYTE); //

    SetScreenItem(NULL, (u8 *)"启用蜂鸣器    %l", OnOffLis, &pgSysPara->gbeeEnable, MODIFI_PARA);
		SetScreenItem(NULL, (u8 *)"空开类型    %l", SwitchTypelist, (u8*)&pgSysPara->switchType, MODIFI_PARA);
    // SetScreenItem(NULL, (u8 *)"相位模式      %l", ThreeAndOnephlist, &pgSysPara->gSinglePhase, MODIFI_PARA);
    // SetScreenItem(NULL, (u8 *)"电池在线检测  %l", OnOffLis, &pgSysPara->gcheckBatt, MODIFI_PARA);

    SetScreenItem(NULL); // 结束
    return 0;
}

u8 ItemCalibrationVMenu(void *p)                      //电压校准
{
    u16 *para16=(u16 *)pdisDisPlayData;
    para16[0]=pgSysPara->gGain[3];

    pCalibrationVMenu=pdisPlayItem;
    SetScreenItem(pCalibrationVMenu,   (u8 *)"电压    %F.2V",    &gpSysData->dcvotage, 0,SCREEN_TWO_BYTE);//
    SetScreenItem(NULL,                (u8 *)"增益    %F.3 ", &para16[0], (u8*)&pgSysPara->gGain[3], MODIFI_PARA|SCREEN_TWO_BYTE, SetLimit(1,500,1500));//

    SetScreenItem(NULL);//结束//14
            
    return 0;
}

// u8 ItemCalibrationACMenu(void *p)                     //交流电压校准
// {
//     u16 *para16=(u16 *)pdisDisPlayData;
//     para16[0]=pgSysPara->gyHac;
//     para16[2]=pgSysPara->gyLac;

//     pCalibrationACMenu=pdisPlayItem;
//     SetScreenItem(pCalibrationACMenu,   (u8 *)"高点电压    %F.2V",    &para16[0],(u8*)&pgSysPara->gyHac,MODIFI_PARA|SCREEN_TWO_BYTE,SetLimit(1,15000,28000));//
//     SetScreenItem(NULL,                ( u8 *)"低点电压    %F.2V",    &para16[2],(u8*)&pgSysPara->gyLac,MODIFI_PARA|SCREEN_TWO_BYTE,SetLimit(1,15000,28000));//

//     SetScreenItem(NULL);//结束//14
            
//     return 0;
// }

u8 ItemCalibrationI1Menu(void *p)                     //电池电流1校准
{
    u16 *para16=(u16 *)pdisDisPlayData;
    para16[0]=pgSysPara->gGain[0];

    pdisDisPlayData[2]=0;
    pdisDisPlayData[3]=0;
    pdisDisPlayData[4]=0;

    pCalibrationMenu=pdisPlayItem;
    SetScreenItem(pCalibrationMenu,   (u8 *)"电流    %F.1A"     ,    &gpSysData->battI1       , 0,SCREEN_TWO_BYTE);//
    SetScreenItem(NULL,              (u8 *)"增益    %F.3 "     ,    &para16[0]               ,(u8*)&pgSysPara->gGain[0],MODIFI_PARA|SCREEN_TWO_BYTE,SetLimit(1,0,1500));//
    SetScreenItem(NULL,              (u8 *)"零点    %F.4V "    ,   (u8*)&pgSysPara->gBase[0] ,NULL,SCREEN_TWO_BYTE);
    SetScreenItem(NULL,              (u8 *)"置零    %l "       ,    OnOffLis                 ,(u8*)& pdisDisPlayData[2],MODIFI_PARA);
    SetScreenItem(NULL,              (u8 *)"实测电流    %F.1A ",    &pdisDisPlayData[3]      ,NULL,MODIFI_PARA|SCREEN_TWO_BYTE);
    SetScreenItem(NULL);//结束//14
            
    return 0;
}

u8 CalibrationI1Activ(void *p)											//电池1电流校准
{
	
    Screen *pCurrentScreen=(Screen *)p;

    if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==&pdisDisPlayData[2])
    {	
        if(genterflag==1)
        {  genterflag=0;
            if(pdisDisPlayData[2]==1)
            {
                pdisDisPlayData[2]=0;
            
                pgSysPara->gBase[0]=(AD_channel[0]/NUMOFADCBUF)*8.05;//放大10倍，取到0.1mV
                pgh5270->savePara(&pgSysPara->gBase[0]);//
            }
        }
    }
    else if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[3])
    {
        if(genterflag==1)
        {
            genterflag=0;
            pgSysPara->gBase[0]=pgh5270->reCalibrationBase(*(s16 *)&pdisDisPlayData[3]);
            pgh5270->savePara(&pgSysPara->gBase[0]);//
        }
    }
	return 0;
}

u8 TimeSettingMenu(void *p) // 时间设置界面
{
    pTimeMenu = pdisPlayItem;
    
    SetScreenItem(pTimeMenu, (u8 *)"%d年%d月%d日 ", pdisDisPlayData, NULL, MODIFI_PARA);
    SetScreenItem(NULL, (u8 *)"%d时%d分%d秒 ", &pdisDisPlayData[6], NULL, MODIFI_PARA);
    SetScreenItem(NULL); // 结束
    return 0;
}

u8 SetTimePara(void *p) // 时间设置
{
    Screen *pCurrentScreen = (Screen *)p;
	if (genterflag == 0)
	{
		if (pCurrentScreen->m_EnterStatus != 3) // 处于非编辑状态时
		{
			*((u16 *)(&pdisDisPlayData[0])) = gTimer.year;
			*((u16 *)(&pdisDisPlayData[2])) = gTimer.mon;
			*((u16 *)(&pdisDisPlayData[4])) = gTimer.day;

			*((u16 *)(&pdisDisPlayData[6])) = gTimer.hour;
			*((u16 *)(&pdisDisPlayData[8])) = gTimer.min;
			*((u16 *)(&pdisDisPlayData[10])) = gTimer.sec;
		}
		else
		{
			if ((pCurrentScreen->m_pItem[pCurrentScreen->m_head + pCurrentScreen->m_coursItem]).st_plink == &pdisDisPlayData[0])
			{
				CheckParaBoundary((u16 *)&pdisDisPlayData[0], 2021, 2098);
				CheckParaBoundary((u16 *)&pdisDisPlayData[2], 1, 12);
				CheckParaBoundary((u16 *)&pdisDisPlayData[4], 1, 31);
			}
			else if ((pCurrentScreen->m_pItem[pCurrentScreen->m_head + pCurrentScreen->m_coursItem]).st_plink == &pdisDisPlayData[6])
			{
				CheckParaBoundary((u16 *)&pdisDisPlayData[6], 0, 23);
				CheckParaBoundary((u16 *)&pdisDisPlayData[8], 0, 59);
				CheckParaBoundary((u16 *)&pdisDisPlayData[10], 0, 59);
			}
		}
	}
	else
	{
        RTC_Set(*((u16 *)(&pdisDisPlayData[0])),
        *((u16 *)(&pdisDisPlayData[2])),
        *((u16 *)(&pdisDisPlayData[4])),
        *((u16 *)(&pdisDisPlayData[6])),
        *((u16 *)(&pdisDisPlayData[8])),
        *((u16 *)(&pdisDisPlayData[10])));
		genterflag = 0;
	}
	return 0;
}

u8 ItemClrSet(void *p)
{
    pClrRecordMenu = pdisPlayItem;

    SetScreenItem(pClrRecordMenu, (u8 *)"恢复出厂设置", NULL, (u8 *)(&pFactoryRecover), NEXT_SCREEN);
    SetScreenItem(NULL, (u8 *)"清除告警 ", NULL, (u8 *)(&pClrAlarmRecord), NEXT_SCREEN); //
    SetScreenItem(NULL);                                                                 // 结束//14
    return 0;
}

u8 ItemAlarmRecordMenu(void *p)
{
    pAlarmRecordMenu = pdisPlayItem;

    for (u8 i = 0; i < 28; i++)
        pdisDisPlayData[i] = 0;
    ((record *)gmodulemange.m_pAlarmRecord)->getdata((u16 *)&pdisDisPlayData[0], &pdisDisPlayData[4]);

    *(u16 *)&pdisDisPlayData[26] = *(u16 *)&pdisDisPlayData[0]; // 26 27储存上一次的查找值
                                                                // 0 1储存查找值 2 储存最大记录数
    *(u16 *)&pdisDisPlayData[12] = ((P_uTIME)&pdisDisPlayData[4])->year;
    *(u16 *)&pdisDisPlayData[14] = ((P_uTIME)&pdisDisPlayData[4])->mon;
    *(u16 *)&pdisDisPlayData[16] = ((P_uTIME)&pdisDisPlayData[4])->day;
    *(u16 *)&pdisDisPlayData[18] = ((P_uTIME)&pdisDisPlayData[4])->hour;
    *(u16 *)&pdisDisPlayData[20] = ((P_uTIME)&pdisDisPlayData[4])->min;
    *(u16 *)&pdisDisPlayData[22] = ((P_uTIME)&pdisDisPlayData[4])->sec; // 时间数据储存在于4 5 6 7 8 9位置

    memset(warnString, 0, 20);
    warnDisplay(*(u16 *)&pdisDisPlayData[10]); // 告警数据储存于10 11位置

    SetScreenItem(pAlarmRecordMenu, (u8 *)"当前记录    %o/$o", pdisDisPlayData, NULL, MODIFI_PARA); // 3告警记录条目控制 0123
    SetScreenItem(NULL, (u8 *)"%d/%d/%d %d:%d:%d", &pdisDisPlayData[12], NULL, 0);                  // 4告警记录日期时间456789 10 11
    SetScreenItem(NULL, (u8 *)"%l", WarnList, &pdisDisPlayData[24], 0);

    SetScreenItem(NULL);                        // 结束//6
    SetScreenItemSelectFirst(pAlarmRecordMenu); // 设置为选择翻页

    SetScreenItem(NULL); // 结束
    return 1;
}
//***********************************************四级菜单*****************************************

u8 ItemAlarmSet(void *p) // 告警设置
{
    pAlarmSetMenu = pdisPlayItem;
    SetScreenItem(pAlarmSetMenu, (u8 *)"告警参数设置", NULL, (u8 *)(&pAlarmParaSetMenu), NEXT_SCREEN);
    // SetScreenItem(NULL,(u8 *)"输入告警设置 ",NULL,(u8 *)(&pSetDIMenu),NEXT_SCREEN);
    // SetScreenItem(NULL,(u8 *)"输出告警设置 ",NULL,(u8 *)(&pSetDOMenu),NEXT_SCREEN);
    SetScreenItem(NULL); // 结束//14
    return 0;
}

u8 indexChange = 0;
u8 setSpecialParaFlag=0;
u8 modeChange = 0;
u8 ItemDownESet(void *p) // 分路设置
{
    if(modeChange == 0){
        pdisDisPlayData[0] = 1; // 默认显示分路1
		pdisDisPlayData[32] = 1; // 默认时间段选择为1
    }
    else{
        modeChange = 0;
    }

    u8 moduleIndex = pdisDisPlayData[0] - 1;
    u8 slotAddress = switchModule.onlineIndexMap[moduleIndex]; // 获取分路的实际地址

    pSetBranchParaMenu = pdisPlayItem;
    SetScreenItem(pSetBranchParaMenu,    (u8 *)"%O/$O  分路:$O", &pdisDisPlayData[0],NULL,MODIFI_PARA);
    
    SetScreenItem(NULL,   (u8 *)"下电模式    %l" ,      userDownlis2 ,&pdisDisPlayData[4],MODIFI_PARA);
    switch(switchModule.moduleConfig[slotAddress - 1].powerOffMode)
    {
        case POWEROFF_VOLTAGE:
            SetScreenItem(NULL,   (u8 *)"下电电压    %F.2V" ,    &pdisDisPlayData[8] ,0,SCREEN_TWO_BYTE|MODIFI_PARA);
            SetScreenItem(NULL,   (u8 *)"恢复电压    %F.2V" ,    &pdisDisPlayData[10],0,SCREEN_TWO_BYTE|MODIFI_PARA);
            break;
        case POWEROFF_TIME:
            SetScreenItem(NULL,   (u8 *)"下电时间    %dmin" ,     &pdisDisPlayData[13],0,SCREEN_TWO_BYTE|MODIFI_PARA);
            break;
        case POWEROFF_ENERGY:
            SetScreenItem(NULL,   (u8 *)"下电电量    %G.2KWH" ,     &pdisDisPlayData[15],0,SCREEN_TWO_BYTE|MODIFI_PARA);
            break;
        default:
            SetScreenItem(NULL,   (u8 *)"下电电压    %F.2V" ,    &pdisDisPlayData[8] ,0,SCREEN_TWO_BYTE|MODIFI_PARA);
            SetScreenItem(NULL,   (u8 *)"恢复电压    %F.2V" ,    &pdisDisPlayData[10],0,SCREEN_TWO_BYTE|MODIFI_PARA);	
            break;
    }
    SetScreenItem(NULL,   (u8 *)"分路用户  %l" ,    UserListMenu ,  &pdisDisPlayData[5],MODIFI_PARA);
    SetScreenItem(NULL,   (u8 *)"过载电流    %F.2A" ,    &pdisDisPlayData[6] ,0,SCREEN_TWO_BYTE|MODIFI_PARA);
    SetScreenItem(NULL,   (u8 *)"授权        %l"   ,     &OnOffLis   ,&pdisDisPlayData[12], MODIFI_PARA);
    
    // SetScreenItem(NULL,   (u8 *)"开始定时    %D:%D" ,     &pdisDisPlayData[18],0,MODIFI_PARA);
    // SetScreenItem(NULL,   (u8 *)"定时时长    %dmin" ,     &pdisDisPlayData[20],0,MODIFI_PARA);
    SetScreenItem(NULL,   (u8 *)"时间段选择   %D/5", &pdisDisPlayData[32], NULL, MODIFI_PARA);
    SetScreenItem(NULL,   (u8 *)"定时下电使能     %l" ,   OnOffLis,  &pdisDisPlayData[17],MODIFI_PARA);
    // 将"开始定时"改为"起始时间"
    SetScreenItem(NULL,   (u8 *)"起始时间    %D:%D" ,     &pdisDisPlayData[18],0, SCREEN_TWO_BYTE|MODIFI_PARA);
    // 将"定时时长"改为"结束时间"
    SetScreenItem(NULL,   (u8 *)"结束时间    %D:%D" ,     &pdisDisPlayData[20],0, SCREEN_TWO_BYTE|MODIFI_PARA);

    SetScreenItem(NULL,   (u8 *)"时间段选择   %D/5", &pdisDisPlayData[34], NULL, MODIFI_PARA);
    SetScreenItem(NULL,   (u8 *)"免责使能        %l" ,    OnOffLis,&pdisDisPlayData[22],MODIFI_PARA);	 
    // SetScreenItem(NULL,   (u8 *)"开始免责    %D:%D" ,  &pdisDisPlayData[23],0,MODIFI_PARA);
    // SetScreenItem(NULL,   (u8 *)"免责时长    %dmin" ,  &pdisDisPlayData[25],0,MODIFI_PARA);
    // 将"开始定时"改为"起始时间"
    SetScreenItem(NULL,   (u8 *)"起始时间    %D:%D" ,     &pdisDisPlayData[23],0, SCREEN_TWO_BYTE|MODIFI_PARA);
    // 将"定时时长"改为"结束时间"
    SetScreenItem(NULL,   (u8 *)"结束时间    %D:%D" ,     &pdisDisPlayData[25],0, SCREEN_TWO_BYTE|MODIFI_PARA);

    SetScreenItem(NULL,   (u8 *)"额定电流    %DA" ,    &pdisDisPlayData[27] ,0, SCREEN_ONE_BYTE);
    SetScreenItem(NULL,   (u8 *)"电量  %G.2KWH" ,    &pdisDisPlayData[28] ,0, SCREEN_FOUR_BYTE|MODIFI_PARA);
    SetScreenItem(NULL,   (u8 *)"清除告警        %l"   ,     &OnOffLis   ,&pdisDisPlayData[33], MODIFI_PARA);
    SetScreenItem(NULL); // 结束//14
    return 0;
}
#if 0
u8 SetBranchParaMenu(void* p) {
    u8& displayIndex = pdisDisPlayData[0];
    u8& moduleCount = pdisDisPlayData[1];
    moduleCount = switchModule.onlineCount;

    u8 moduleIndex = GetOnlineModuleAddr(displayIndex - 1) - 1;
    pdisDisPlayData[2] = moduleIndex + 1;
    
    ModuleConfig& moduleSetting = switchModule.modules[moduleIndex];
    Screen* pCurrentScreen = (Screen*)p;

    // 处理参数保存
    if (genterflag == 1) {
        genterflag = 0;
        Item& currentItem = pCurrentScreen->m_pItem[pCurrentScreen->m_head + pCurrentScreen->m_coursItem];
        
        // 获取当前操作的参数地址
        void* currentParam = currentItem.st_pParalist ? 
            currentItem.st_pParalist : currentItem.st_plink;
        
        if (currentParam) {
            u8 paramIndex = (u8)((u8*)currentParam - pdisDisPlayData);
            
            // 查找匹配的参数配置
            for (u8 i = 0; i < sizeof(paramConfigs)/sizeof(paramConfigs[0]); i++) {
                const ParamConfig* cfg = &paramConfigs[i];
                if (cfg->displayIndex == paramIndex) {
                    // 边界检查
                    if (cfg->boundaryMin != cfg->boundaryMax) {
                        if(!cfg->isTimeField)
                        {
                            CheckBoundary(currentParam, cfg->dataSize, cfg->boundaryMin, cfg->boundaryMax);
                        }
                        else
                        {
                            u8* pHour = (u8*)currentParam;
                            u8* pMinute = pHour + 1;
                            CheckBoundary(pHour, 1, 0, 23);    // 限制小时0-23
                            CheckBoundary(pMinute, 1, 0, 59);  // 限制分钟0-59
                        }
                    }
                    
                    // 时间字段特殊处理（HH:MM → minutes）
                    if (cfg->isTimeField) {
                        u8* dataPtr = (u8*)currentParam;
                        u16 minutes = dataPtr[0] * 60 + dataPtr[1];
                        memcpy((u8*)&moduleSetting + cfg->moduleFieldOffset, &minutes, sizeof(u16));
                    } else {
                        memcpy((u8*)&moduleSetting + cfg->moduleFieldOffset, currentParam, cfg->dataSize);
                    }

                    if(cfg->needMenuRefresh) {
						modeChange = 1;
                        setMenu(&pSetBranchParaMenu);
                    }
                    
                    // 保存到EEPROM
                    // pgh5270->savePara((u8*)&moduleSetting + cfg->eepromFieldOffset);
                    break;
                }
            }
        }
    }
	
    static u8 lastIndex = 1; // 使上次的索引无效
    static u8 lastPowerOffMode = 0;         // 上次的下电模式
    u8 currentIndex = pdisDisPlayData[0];
    u8 currentPowerOffMode = moduleSetting.powerOffMode;
    if(currentIndex != lastIndex)
    {
		lastIndex = currentIndex;
		indexChange = 1;
        if(lastPowerOffMode != currentPowerOffMode) {
            lastPowerOffMode = currentPowerOffMode;
            modeChange = 1;
        }
    }

    if(indexChange)
    {
        indexChange = 0;
        if(modeChange)
        {
            setMenu(&pSetBranchParaMenu);
        }

        for (const auto& cfg : paramConfigs) {
            if (cfg.isTimeField) {
                u16 minutes;
                memcpy(&minutes, (u8*)&moduleSetting + cfg.moduleFieldOffset, sizeof(u16));
                pdisDisPlayData[cfg.displayIndex]     = minutes / 60;
                pdisDisPlayData[cfg.displayIndex + 1] = minutes % 60;
            } else {
                memcpy(&pdisDisPlayData[cfg.displayIndex], (u8*)&moduleSetting + cfg.moduleFieldOffset, cfg.dataSize);
            }
        }
    }

    return 0;
}
#else
u8 SetBranchParaMenu(void *p)
{
    u8& displayIndex = pdisDisPlayData[0];
    u8& moduleCount = pdisDisPlayData[1];
// #define __STATIC_MODULES
#ifdef __STATIC_MODULES
    moduleCount = MAX_MODULES;
#else
    moduleCount = switchModule.onlineCount;
#endif
    if(moduleCount == 0)
    {
        return 1;
    }

    if(displayIndex > moduleCount)
    {
        displayIndex = 1;
    }
    if(displayIndex < 1)
    {
        displayIndex = moduleCount;
    }
#ifdef __STATIC_MODULES
    static u8 moduleIndex = 0;
    if(moduleIndex != displayIndex - 1)
    {
        moduleIndex = displayIndex - 1;
		modeChange = 1;
        setMenu(&pSetBranchParaMenu);
		genterflag = 0;
    }
#else
    static u8 moduleIndex = 0;
    u8 slotAddr = switchModule.onlineIndexMap[displayIndex - 1];
    if(moduleIndex != slotAddr - 1)
    {
        moduleIndex = slotAddr - 1;
        modeChange = 1;
        setMenu(&pSetBranchParaMenu);
        genterflag = 0;
    }
#endif
    ModuleConfig& moduleSetting = switchModule.moduleConfig[moduleIndex];

    Screen *pCurrentScreen = (Screen *)p;
    //槽位号
#ifdef __STATIC_MODULES
    pdisDisPlayData[2] = switchModule.moduleStates[moduleIndex].slotAddr;
#else
    pdisDisPlayData[2] = moduleIndex + 1; // 显示槽位号从1开始
#endif
    //开关类型
#ifdef __STATIC_MODULES
    pdisDisPlayData[3] = switchModule.moduleStates[moduleIndex].switchType;
#else
    pdisDisPlayData[3] = switchModule.moduleStates[moduleIndex].switchType;
#endif
    //下电模式  
    if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==&pdisDisPlayData[4])&&(genterflag==1))//下电模式
    {
        genterflag=0;
        if(moduleSetting.powerOffMode != (PoweroffMode)pdisDisPlayData[4])
        {
            moduleSetting.powerOffMode = (PoweroffMode)pdisDisPlayData[4];
			modeChange = 1;
            setMenu(&pSetBranchParaMenu);
            size_t offset = MODULE_CONFIG_OFFSET(moduleIndex, powerOffMode);
            pgh5270->writeI2C(SWITCH_PARA_ADDRESS + offset, (u8*)&moduleSetting.powerOffMode, sizeof(moduleSetting.powerOffMode));
        }
        
    }  
    //分路用户  
    else if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==&pdisDisPlayData[5])&&(genterflag==1))//分路用户
    {
        genterflag=0;
        moduleSetting.branchUser = enums[pdisDisPlayData[5]];
        size_t offset = MODULE_CONFIG_OFFSET(moduleIndex, branchUser);
        pgh5270->writeI2C(SWITCH_PARA_ADDRESS + offset, (u8*)&moduleSetting.branchUser, sizeof(moduleSetting.branchUser));
    }  
    //过载电流  
    else if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[6])//过载电流
    {
        SwitchType switchType = switchModule.moduleStates[moduleIndex].switchType;
        u16 x130_Ratecurrent = switchModule.moduleStates[moduleIndex].ratedCurrent * 130;
        switch(switchType)
        {
            case SWITCH_UNIDIR:
            case SWITCH_BIDIR:
                CheckBoundary((u16 *)&pdisDisPlayData[6], 2, 0, x130_Ratecurrent);
                break;
            default:
                CheckBoundary((u16 *)&pdisDisPlayData[6], 2, 0, 16250);
                break;
        }
        if(genterflag==1)
        {
            genterflag=0;
            moduleSetting.maxOverloadCurrent = *(u16 *)&pdisDisPlayData[6];
            // 发送队列
            SendCommandToQueue(slotAddr, FUNC_CODE_SET_USER_PARAM, OVER_I_PROT_VAL_REG, 1, DATA_U16, moduleSetting.maxOverloadCurrent);
            size_t offset = MODULE_CONFIG_OFFSET(moduleIndex, maxOverloadCurrent);
            pgh5270->writeI2C(SWITCH_PARA_ADDRESS + offset, (u8*)&moduleSetting.maxOverloadCurrent, sizeof(moduleSetting.maxOverloadCurrent));
        }
    }  
    //下电电压  
    else if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[8])//下电电压
    {
        CheckBoundary((u16 *)&pdisDisPlayData[8], 2, 4000, 5300);
        if(genterflag==1)
        {
            genterflag=0;
            moduleSetting.powerOffVoltage = *(u16 *)&pdisDisPlayData[8];
            size_t offset = MODULE_CONFIG_OFFSET(moduleIndex, powerOffVoltage);
            pgh5270->writeI2C(SWITCH_PARA_ADDRESS + offset, (u8*)&moduleSetting.powerOffVoltage, sizeof(moduleSetting.powerOffVoltage));
        }
    }  
    //恢复电压 
    else if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[10])&&(genterflag==1))//恢复电压
    {
        CheckBoundary((u16 *)&pdisDisPlayData[10], 2, 4000, 5765);
        if(genterflag==1)
        {
            genterflag=0;
            moduleSetting.recoveryVoltage = *(u16 *)&pdisDisPlayData[10];
            size_t offset = MODULE_CONFIG_OFFSET(moduleIndex, recoveryVoltage);
            pgh5270->writeI2C(SWITCH_PARA_ADDRESS + offset, (u8*)&moduleSetting.recoveryVoltage, sizeof(moduleSetting.recoveryVoltage));
        }
    }   
    //授权  
    else if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==&pdisDisPlayData[12])//授权
	{	
        if(genterflag==1)
        {
            genterflag=0;
            moduleSetting.authorized = pdisDisPlayData[12];
            // 发送队列
            SendCommandToQueue(slotAddr, FUNC_CODE_SET_USER_PARAM, AUTHORIZE_REGISTER, 
                1, DATA_U16, moduleSetting.authorized ? 0x0100 : 0x0000);
            size_t offset = MODULE_CONFIG_OFFSET(moduleIndex, authorized);
            pgh5270->writeI2C(SWITCH_PARA_ADDRESS + offset, (u8*)&moduleSetting.authorized, sizeof(moduleSetting.authorized));
        }
    }
    //下电时间    
    else if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[13])//下电时间
    {
        CheckBoundary((u16 *)&pdisDisPlayData[13], 2, 0, 6000);
        if(genterflag==1)
        {
            genterflag=0;
            moduleSetting.powerOffTime = *(u16 *)&pdisDisPlayData[13];
            size_t offset = MODULE_CONFIG_OFFSET(moduleIndex, powerOffTime);
            pgh5270->writeI2C(SWITCH_PARA_ADDRESS + offset, (u8*)&moduleSetting.powerOffTime, sizeof(moduleSetting.powerOffTime));
        }
    }
    //下电电量    
    else if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[15])&&(genterflag==1))//下电电量
    {
        if(genterflag==1)
        {         
            genterflag=0;
            moduleSetting.powerOffEnergy = *(u16 *)&pdisDisPlayData[15];
            size_t offset = MODULE_CONFIG_OFFSET(moduleIndex, powerOffEnergy);
            pgh5270->writeI2C(SWITCH_PARA_ADDRESS + offset, (u8*)&moduleSetting.powerOffEnergy, sizeof(moduleSetting.powerOffEnergy));
        }
    }
    //定时下电使能
    else if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==&pdisDisPlayData[17])
    {
        if(genterflag==1)
        {         
            genterflag=0;
            u8 periodIndex = pdisDisPlayData[32] - 1;
            if(periodIndex >= MAX_SCHEDULE_PERIODS)
            {
                periodIndex = 0; // 防止越界
            }
            // moduleSetting.schedulePowerOffEnable = *(u16 *)&pdisDisPlayData[17];
            if(moduleSetting.scheduledPowerOffPeriods[periodIndex].startTime ==
                moduleSetting.scheduledPowerOffPeriods[periodIndex].endTime)
            {
                moduleSetting.scheduledPowerOffPeriods[periodIndex].isActive = 0; // 如果开始时间和结束时间相同，则禁用定时下电
            }
            else
            {
                moduleSetting.scheduledPowerOffPeriods[periodIndex].isActive = pdisDisPlayData[17]; // 否则启用定时下电
            }
            
            // size_t offset = MODULE_CONFIG_OFFSET(moduleIndex, schedulePowerOffEnable);
            size_t offset = MODULE_CONFIG_OFFSET(moduleIndex, scheduledPowerOffPeriods) + periodIndex * sizeof(SchedulePeriod);
            // size_t periodOffset = MODULE_COFIG_PERIOD_OFFSET(periodIndex, isActive);

            pgh5270->writeI2C(SWITCH_PARA_ADDRESS + offset, 
            (u8*)&moduleSetting.scheduledPowerOffPeriods[periodIndex], 
            sizeof(moduleSetting.scheduledPowerOffPeriods[periodIndex]));
            // pgh5270->writeI2C(SWITCH_PARA_ADDRESS + offset, (u8*)&moduleSetting.schedulePowerOffEnable, sizeof(moduleSetting.schedulePowerOffEnable));
        }
    }
    // 时段选择
    else if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[32])//时段选择
    {
        static u8 lastPeriod = 1;
        CheckBoundary(&pdisDisPlayData[32], 1, 1, 5); // 限制时段选择在1-5之间
        if(genterflag == 1)
        {
            // moduleSetting.scheduledPowerOffPeriod = pdisDisPlayData[32];
            if(pdisDisPlayData[32] != lastPeriod)
            {
                modeChange = 1;
                setMenu(&pSetBranchParaMenu);
                lastPeriod = pdisDisPlayData[32];
            }
            genterflag = 0;
        }
    }
    //开始定时   
    else if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[18])//开始定时间
    {
        CheckBoundary(&pdisDisPlayData[18], 1, 0, 23);
        CheckBoundary(&pdisDisPlayData[19], 1, 0, 59);
        if(genterflag == 1)
        {
            genterflag = 0;
            u8 periodIndex = pdisDisPlayData[32] - 1;
            if(periodIndex >= MAX_SCHEDULE_PERIODS)
            {
                periodIndex = 0; // 防止越界
            }
            moduleSetting.scheduledPowerOffPeriods[periodIndex].start.hour = pdisDisPlayData[18];
            moduleSetting.scheduledPowerOffPeriods[periodIndex].start.minute = pdisDisPlayData[19];
            moduleSetting.scheduledPowerOffPeriods[periodIndex].startTime = pdisDisPlayData[18] * 60 + pdisDisPlayData[19];
            size_t offset = MODULE_CONFIG_OFFSET(moduleIndex, scheduledPowerOffPeriods) + periodIndex * sizeof(SchedulePeriod);
            // size_t periodOffset = MODULE_COFIG_PERIOD_OFFSET(periodIndex, start);
            pgh5270->writeI2C(SWITCH_PARA_ADDRESS + offset, 
            (u8*)&moduleSetting.scheduledPowerOffPeriods[periodIndex], 
            sizeof(moduleSetting.scheduledPowerOffPeriods[periodIndex]));
        }
    } 
    //结束定时   
    else if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[20])
    {
        CheckBoundary(&pdisDisPlayData[20], 1, 0, 23);
        CheckBoundary(&pdisDisPlayData[21], 1, 0, 59);
        if(genterflag == 1)
        {
            genterflag = 0;
			u8 periodIndex = pdisDisPlayData[32] - 1;
            if(periodIndex >= MAX_SCHEDULE_PERIODS)
            {
                periodIndex = 0; // 防止越界
            }
            moduleSetting.scheduledPowerOffPeriods[periodIndex].end.hour = pdisDisPlayData[20];
            moduleSetting.scheduledPowerOffPeriods[periodIndex].end.minute = pdisDisPlayData[21];
            moduleSetting.scheduledPowerOffPeriods[periodIndex].endTime = pdisDisPlayData[20] * 60 + pdisDisPlayData[21];
            size_t offset = MODULE_CONFIG_OFFSET(moduleIndex, scheduledPowerOffPeriods) + periodIndex * sizeof(SchedulePeriod);
            // size_t periodOffset = MODULE_COFIG_PERIOD_OFFSET(periodIndex, end);
            pgh5270->writeI2C(SWITCH_PARA_ADDRESS + offset, 
            (u8*)&moduleSetting.scheduledPowerOffPeriods[periodIndex], 
            sizeof(moduleSetting.scheduledPowerOffPeriods[periodIndex]));
        }
    } 
    //定时时长    
    // else if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[20])&&(genterflag==1))//定时时长
    // {
    //     if(genterflag == 1)
    //     {
    //         genterflag = 0;
    //         moduleSetting.scheduledPowerOffDuration = *(u16 *)&pdisDisPlayData[20];
    //         size_t offset = MODULE_CONFIG_OFFSET(moduleIndex, scheduledPowerOffDuration);
    //         pgh5270->writeI2C(SWITCH_PARA_ADDRESS + offset, (u8*)&moduleSetting.scheduledPowerOffDuration, sizeof(moduleSetting.scheduledPowerOffDuration));
    //     }
    // }
    // 时段选择
    else if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[34])//时段选择
    {
        static u8 lastExemptPeriod = 1;
        CheckBoundary(&pdisDisPlayData[34], 1, 1, 5); // 限制时段选择在1-5之间
        if(genterflag == 1)
        {
            // moduleSetting.scheduledPowerOffPeriod = pdisDisPlayData[33];
            if(pdisDisPlayData[34] != lastExemptPeriod)
            {
                modeChange = 1;
                setMenu(&pSetBranchParaMenu);
                lastExemptPeriod = pdisDisPlayData[34];
            }
            genterflag = 0;
        }
    }
    
    //免责使能    
    else if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==&pdisDisPlayData[22])//免责使能
    {
        if(genterflag == 1)
        {
            genterflag = 0;
            u8 periodIndex = pdisDisPlayData[34] - 1;
            if(periodIndex >= MAX_SCHEDULE_PERIODS)
            {
                periodIndex = 0; // 防止越界
            }
            // moduleSetting.exemptPowerOffEnable = pdisDisPlayData[22];
            if(moduleSetting.exemptPowerOffPeriods[periodIndex].startTime ==
                moduleSetting.exemptPowerOffPeriods[periodIndex].endTime)
            {
                moduleSetting.exemptPowerOffPeriods[periodIndex].isActive = 0; // 如果开始时间和结束时间相同，则禁用免责
            }
            else
            {
                moduleSetting.exemptPowerOffPeriods[periodIndex].isActive = pdisDisPlayData[22]; // 否则启用免责
            }
            size_t offset = MODULE_CONFIG_OFFSET(moduleIndex, exemptPowerOffPeriods) + periodIndex * sizeof(SchedulePeriod);
            // size_t periodOffset = MODULE_COFIG_PERIOD_OFFSET(pdisDisPlayData[33] - 1, isActive);
            pgh5270->writeI2C(SWITCH_PARA_ADDRESS + offset,
            (u8*)&moduleSetting.exemptPowerOffPeriods[periodIndex],
            sizeof(moduleSetting.exemptPowerOffPeriods[periodIndex]));
        }
    }
    //免责开始时间 
    else if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[23])//免责开始时间
    {
        CheckBoundary(&pdisDisPlayData[23], 1, 0, 23);
        CheckBoundary(&pdisDisPlayData[24], 1, 0, 59);
        if(genterflag == 1)
        {
            genterflag = 0;
            u8 periodIndex = pdisDisPlayData[34] - 1;
            if(periodIndex >= MAX_SCHEDULE_PERIODS)
            {
                periodIndex = 0; // 防止越界
            }
            moduleSetting.exemptPowerOffPeriods[periodIndex].start.hour = pdisDisPlayData[23];
            moduleSetting.exemptPowerOffPeriods[periodIndex].start.minute = pdisDisPlayData[24];
            moduleSetting.exemptPowerOffPeriods[periodIndex].startTime = pdisDisPlayData[23] * 60 + pdisDisPlayData[24];
            size_t offset = MODULE_CONFIG_OFFSET(moduleIndex, exemptPowerOffPeriods) + periodIndex * sizeof(SchedulePeriod);
            pgh5270->writeI2C(SWITCH_PARA_ADDRESS + offset,
            (u8*)&moduleSetting.exemptPowerOffPeriods[periodIndex],
            sizeof(moduleSetting.exemptPowerOffPeriods[periodIndex]));
        }
    }   
    //免责结束时间
    else if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[25])//免责结束时间
    {
        CheckBoundary(&pdisDisPlayData[25], 1, 0, 23);
        CheckBoundary(&pdisDisPlayData[26], 1, 0, 59);
        if(genterflag == 1)
        {
            genterflag = 0;
            u8 periodIndex = pdisDisPlayData[34] - 1;
            if(periodIndex >= MAX_SCHEDULE_PERIODS)
            {
                periodIndex = 0; // 防止越界
            }
            moduleSetting.exemptPowerOffPeriods[periodIndex].end.hour = pdisDisPlayData[25];
            moduleSetting.exemptPowerOffPeriods[periodIndex].end.minute = *(u16 *)&pdisDisPlayData[26];
            moduleSetting.exemptPowerOffPeriods[periodIndex].endTime = pdisDisPlayData[25] * 60 + pdisDisPlayData[26];
            size_t offset = MODULE_CONFIG_OFFSET(moduleIndex, exemptPowerOffPeriods) + periodIndex * sizeof(SchedulePeriod);
            pgh5270->writeI2C(SWITCH_PARA_ADDRESS + offset,
            (u8*)&moduleSetting.exemptPowerOffPeriods[periodIndex],
            sizeof(moduleSetting.exemptPowerOffPeriods[periodIndex]));
        }  
    }   
    //额定电流   
    else if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[27])
    {
        if(genterflag==1)
        {
            genterflag=0;
            moduleSetting.ratedCurrent = pdisDisPlayData[27];
            size_t offset = MODULE_CONFIG_OFFSET(moduleIndex, ratedCurrent);
            pgh5270->writeI2C(SWITCH_PARA_ADDRESS + offset, (u8*)&moduleSetting.ratedCurrent, sizeof(moduleSetting.ratedCurrent));
        }
    } 
    //电量
    else if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[28])//电量设置
    {
        if(genterflag==1)
        {
            genterflag=0;
            if(*(u32 *)&pdisDisPlayData[28] == 0)
            {
                moduleSetting.energyCapacity = *(u32 *)&pdisDisPlayData[28];
                SendCommandToQueue(slotAddr, FUNC_CODE_SET_USER_PARAM, OUTPUT_ELECTRICTY_THIS_CYCLE_REG, 1, DATA_U32, moduleSetting.energyCapacity);
                size_t offset = MODULE_CONFIG_OFFSET(moduleIndex, energyCapacity);
                pgh5270->writeI2C(SWITCH_PARA_ADDRESS + offset, (u8*)&moduleSetting.energyCapacity, sizeof(moduleSetting.energyCapacity));
            }
        }
    }
    else if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==&pdisDisPlayData[33])//清除告警
    {
        if(genterflag==1)
        {
            genterflag=0;
            if(pdisDisPlayData[33] == 1)
            {
                pdisDisPlayData[33] = 0; // 清除标志
            }
            SendCommandToQueue(slotAddr, FUNC_CODE_SET_USER_PARAM, ALARM_STATUS1_REGISTER, 1, DATA_U16, 0);
        }
    }
    if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[0])
    &&(pCurrentScreen->m_EnterStatus==3) || (pCurrentScreen->m_EnterStatus==0))
	{
        u8 schedulePeriodIndex = pdisDisPlayData[32] - 1;
        u8 exemptPeriodIndex = pdisDisPlayData[34] - 1;
        pdisDisPlayData[3] = switchModule.moduleStates[moduleIndex].switchType;
        pdisDisPlayData[4] = moduleSetting.powerOffMode;
        pdisDisPlayData[5] = enumToOrder[moduleSetting.branchUser];
        // *(u16 *)&pdisDisPlayData[6] = moduleSetting.maxOverloadCurrent;
        *(u16 *)&pdisDisPlayData[6] = switchModule.moduleStates[moduleIndex].overCurrentStatus.overcurrentThreshold;
        *(u16 *)&pdisDisPlayData[8] = moduleSetting.powerOffVoltage;
        *(u16 *)&pdisDisPlayData[10] = moduleSetting.recoveryVoltage;
        pdisDisPlayData[12] = (u8)switchModule.moduleStates[moduleIndex].statusWord.bits.rentAuthorization;
        *(u16 *)&pdisDisPlayData[13] = moduleSetting.powerOffTime;
        *(u16 *)&pdisDisPlayData[15] = moduleSetting.powerOffEnergy;
        pdisDisPlayData[17] = moduleSetting.scheduledPowerOffPeriods[schedulePeriodIndex].isActive; // 定时下电使能
        // pdisDisPlayData[32] = moduleSetting.scheduledPowerOffPeriod; // 时段选择
        // 将开始定时和结束定时的时间转换为分钟
        *(u8 *)&pdisDisPlayData[18] = moduleSetting.scheduledPowerOffPeriods[schedulePeriodIndex].start.hour;
        *(u8 *)&pdisDisPlayData[19] = moduleSetting.scheduledPowerOffPeriods[schedulePeriodIndex].start.minute;
        *(u8 *)&pdisDisPlayData[20] = moduleSetting.scheduledPowerOffPeriods[schedulePeriodIndex].end.hour;
        *(u8 *)&pdisDisPlayData[21] = moduleSetting.scheduledPowerOffPeriods[schedulePeriodIndex].end.minute;
        pdisDisPlayData[22] = moduleSetting.exemptPowerOffPeriods[exemptPeriodIndex].isActive; // 免责使能
        *(u8 *)&pdisDisPlayData[23] = moduleSetting.exemptPowerOffPeriods[exemptPeriodIndex].start.hour;
        *(u8 *)&pdisDisPlayData[24] = moduleSetting.exemptPowerOffPeriods[exemptPeriodIndex].start.minute;
        *(u8 *)&pdisDisPlayData[25] = moduleSetting.exemptPowerOffPeriods[exemptPeriodIndex].end.hour;
        *(u8 *)&pdisDisPlayData[26] = moduleSetting.exemptPowerOffPeriods[exemptPeriodIndex].end.minute;
        // pdisDisPlayData[27] = moduleSetting.ratedCurrent;
        pdisDisPlayData[27] = switchModule.moduleStates[moduleIndex].ratedCurrent;
        *(u32 *)&pdisDisPlayData[28] = switchModule.moduleStates[moduleIndex].energyOut;
   }
    return 0;
}
#endif
u8 ItemFactoryRecover(void *p)
{
    pFactoryRecover    = pdisPlayItem;
    pdisDisPlayData[0] = 0;

    SetScreenItem(pFactoryRecover, (u8 *)"恢复出厂设置  %l", OnOffLis, pdisDisPlayData, MODIFI_PARA);

    SetScreenItem(NULL); // 结束//14
    return 0;
}
u8 ItemClrAlarm(void *p)
{
    pClrAlarmRecord    = pdisPlayItem;
    pdisDisPlayData[0] = 0;

    SetScreenItem(pClrAlarmRecord, (u8 *)"清除告警记录 %l", OnOffLis, pdisDisPlayData, MODIFI_PARA);

    SetScreenItem(NULL); // 结束//14
    return 0;
}

//***********************************************五级菜单******************************************
u8 ItemAlarmParaSet(void *p) // 告警参数设置
{
    pAlarmParaSetMenu              = pdisPlayItem;
    (*(u16 *)&pdisDisPlayData[0])  = pgSysPara->gInOwrVLimit;
    (*(u16 *)&pdisDisPlayData[2])  = pgSysPara->gInOverVLimit;
    (*(u16 *)&pdisDisPlayData[4])  = pgSysPara->gInOverILimit;
    (*(u16 *)&pdisDisPlayData[6])  = pgSysPara->gBattOwrV;
    (*(u16 *)&pdisDisPlayData[8])  = pgSysPara->gOutOverVLimit;
    (*(u16 *)&pdisDisPlayData[10]) = pgSysPara->gOverFLimit;
    (*(u16 *)&pdisDisPlayData[12]) = pgSysPara->gOwrFLimit;
    (*(u16 *)&pdisDisPlayData[14]) = pgSysPara->ghtemp;
    (*(u16 *)&pdisDisPlayData[16]) = pgSysPara->gltemp;
    (*(u16 *)&pdisDisPlayData[18]) = pgSysPara->gOutOwrVLimit;

    SetLimit(0);

    SetScreenItem(pAlarmParaSetMenu, (u8 *)"输入欠压    %F.2V", &pdisDisPlayData[0], (u8 *)&pgSysPara->gInOwrVLimit, MODIFI_PARA | SCREEN_TWO_BYTE, SetLimit(1, 18000, 28000));
    SetScreenItem(NULL, (u8 *)"输入过压    %F.2V", &pdisDisPlayData[2], (u8 *)&pgSysPara->gInOverVLimit, MODIFI_PARA | SCREEN_TWO_BYTE, SetLimit(1, 13000, 25000));
    SetScreenItem(NULL, (u8 *)"输入过流      %F.2A", &pdisDisPlayData[4], (u8 *)&pgSysPara->gInOverILimit, MODIFI_PARA | SCREEN_TWO_BYTE, SetLimit(1, 0, 2000));
    SetScreenItem(NULL, (u8 *)"电池低压      %F.2V", &pdisDisPlayData[6], (u8 *)&pgSysPara->gBattOwrV, MODIFI_PARA | SCREEN_TWO_BYTE, SetLimit(1, 4000, 5000));
    SetScreenItem(NULL, (u8 *)"输出过压      %F.2V", &pdisDisPlayData[8], (u8 *)&pgSysPara->gOutOverVLimit, MODIFI_PARA | SCREEN_TWO_BYTE, SetLimit(1, 5000, 6000));
    SetScreenItem(NULL, (u8 *)"输出欠压      %F.2V", &pdisDisPlayData[18], (u8 *)&pgSysPara->gOutOwrVLimit, MODIFI_PARA | SCREEN_TWO_BYTE, SetLimit(1, 4000, 5000));
    SetScreenItem(NULL, (u8 *)"频率上限      %F.1Hz", &pdisDisPlayData[10], (u8 *)&pgSysPara->gOverFLimit, MODIFI_PARA | SCREEN_TWO_BYTE, SetLimit(1, 480, 580));
    SetScreenItem(NULL, (u8 *)"频率下限      %F.1Hz", &pdisDisPlayData[12], (u8 *)&pgSysPara->gOwrFLimit, MODIFI_PARA | SCREEN_TWO_BYTE, SetLimit(1, 400, 550));
    SetScreenItem(NULL, (u8 *)"电池温度高  %F.2℃", &pdisDisPlayData[14], (u8 *)&pgSysPara->ghtemp, MODIFI_PARA | SCREEN_TWO_BYTE);
    SetScreenItem(NULL, (u8 *)"电池温度低  %F.2℃", &pdisDisPlayData[16], (u8 *)&pgSysPara->gltemp, MODIFI_PARA | SCREEN_TWO_BYTE);
    SetScreenItem(NULL); // 结束
    return 0;
}

//**********************************************界面操作函数*****************************************************************************
u8 ComparaPassWord(void *p) // 密码认证
{
    Screen *pCurrentScreen = (Screen *)p;
    // Item ** CurrentPpItem=pCurrentScreen->m_layer[pCurrentScreen->m_LayerCount].st_ppItem;

    if (passwordshow[0] > 9 && passwordshow[0] < 11) passwordshow[0] = 0;
    if (passwordshow[1] > 9 && passwordshow[1] < 11) passwordshow[1] = 0;
    if (passwordshow[2] > 9 && passwordshow[2] < 11) passwordshow[2] = 0;
    if (passwordshow[3] > 9 && passwordshow[3] < 11) passwordshow[3] = 0;

    if (genterflag == 1) // 修改状态
    {
        u16 PassWord = 0;
        PassWord     = password[0] * 1000 + password[1] * 100 + password[2] * 10 + password[3];
        if (PassWord == passWord) {
            delayPassWord = 180;
            if (passWordToChange != NULL) {
                if (setMenu(passWordToChange) != 0) {
                    pCurrentScreen->m_layer[pCurrentScreen->m_LayerCount].st_ppItem = passWordToChange; // 保存本次更新屏的指针地址

                    pCurrentScreen->reSet(*passWordToChange, 0); // 切换到下一层指针
                }
            }
        }

        genterflag = 0;
    }

    return 0;
}

u8 DownFindItem(void *p)
{

    Screen *pCurrentScreen = (Screen *)p;
    //	  Item ** CurrentPpItem=pCurrentScreen->m_layer[pCurrentScreen->m_LayerCount].st_ppItem;

    for (u8 i = 0; i < 7; i++) {
        if ((pCurrentScreen->m_pItem[pCurrentScreen->m_head + pCurrentScreen->m_coursItem]).st_plink == &pdisDisPlayData[i]) {
            //  genterflag=0;
            pdisDisPlayData[7] = pdisDisPlayData[i];
        }
    }
    return 0;
}

u8 FactoryRecoverActiv(void *p)
{
    u8 _flag = 0;
    if (genterflag == 1) {
        genterflag = 0;
        if (pdisDisPlayData[0] == 1) {
            pdisDisPlayData[0] = 0;
            pgh5270->writeI2C(SYS_PARA_FLAG, (u8 *)&_flag, 2);
        }
    }
    return 0;
}

u8 GetAlarmRecordActiv(void *p)
{
    if (*(u16 *)&pdisDisPlayData[26] != *(u16 *)&pdisDisPlayData[0]) // 当前查找值不等于上一次查找值时，才执行
    {

        ((record *)gmodulemange.m_pAlarmRecord)->getdata((u16 *)&pdisDisPlayData[0], &pdisDisPlayData[4]);

        *(u16 *)&pdisDisPlayData[26] = *(u16 *)&pdisDisPlayData[0];

        *(u16 *)&pdisDisPlayData[12] = ((P_uTIME)&pdisDisPlayData[4])->year;
        *(u16 *)&pdisDisPlayData[14] = ((P_uTIME)&pdisDisPlayData[4])->mon;
        *(u16 *)&pdisDisPlayData[16] = ((P_uTIME)&pdisDisPlayData[4])->day;
        *(u16 *)&pdisDisPlayData[18] = ((P_uTIME)&pdisDisPlayData[4])->hour;
        *(u16 *)&pdisDisPlayData[20] = ((P_uTIME)&pdisDisPlayData[4])->min;
        *(u16 *)&pdisDisPlayData[22] = ((P_uTIME)&pdisDisPlayData[4])->sec;

        memset(warnString, 0, 20);
        warnDisplay(*(u16 *)&pdisDisPlayData[10]);
    }

    return 0;
}
u8 ClrAlarmActiv(void *p)
{
    if (genterflag == 1) {
        genterflag = 0;
        if (pdisDisPlayData[0] == 1) {
            pdisDisPlayData[0] = 0;
            ((record *)gmodulemange.m_pAlarmRecord)->clrdata();
        }
    }
    return 0;
}

//********************************************界面交互操作绑定*************************************************************************
ItmManage gpItemManage[] =
    {
        &pMainMenu, ItemMainMenu, NULL,
        // &pDCDMenu, ItemDCDMenu, DCDActiv,
        &pDCDMenu, ItemDCDMenu, NULL,
        &pSetPara, ItemSetPara, NULL,
        &pBranchInfoMenu, ItemBranchInfoMenu, BranchInfoActiv,
        &pSensorInfoMenu, ItemSensorInfoMenu, SensorInfoActiv,
        &pUSR2Menu, ItemUserInfoMenu, UserInfoActiv,

        &pSetBranchParaMenu, ItemDownESet, SetBranchParaMenu, 
        &pPASSWORD, ItemPassWord, ComparaPassWord,
        &pSYSMenu, ItemSYSMenu, NULL,
        &pPowerOffSettingMenu, PowerOffSettingMenu, PowerOffSettingActiv,
        &pSYSINFO,            ItempSysInfoMenu, NULL,
        // &pBattParaSetMenu, ItemBattParaSet, NULL,
        // &pBattBootSetMenu, ItemBattBootSet, NULL,
        // &pBattTestSetMenu, ItempBattTestSet, NULL,
        // &pSleepSetMenu, ItemSleepSet, NULL,
        &pAlarmSetMenu, ItemAlarmSet, NULL,
        &pAlarmParaSetMenu, ItemAlarmParaSet, NULL,
        &pFactorySettingMenu, ItemFactorySet, NULL,
        &pTimeMenu, TimeSettingMenu, SetTimePara,
        &pCalibrationVMenu,  ItemCalibrationVMenu,NULL,
	    &pCalibrationMenu,   ItemCalibrationI1Menu,CalibrationI1Activ,
	    // &pCalibrationACMenu,   ItemCalibrationACMenu,CalibrationACActiv,
        &pALARMMenu, ItemALARMMenu, WarnMenuActiv,
        // &pDownParaSetCtrlMenu, ItemDowmParaCtrlSet, NULL,
        &pClrRecordMenu, ItemClrSet, NULL,
        &pFactoryRecover, ItemFactoryRecover, FactoryRecoverActiv,
        &pRECORDMenu, ItemRECORDMenu, NULL,

        &pHisRECORDMenu, ItemHistoryRecordMenu, HistoryRecordActiv,
        &pSystemHistoryMenu, ItemSystemHistoryMenu, ItemSystemHistoryActive,
        &pSwitchHistoryMenu, ItemSwitchHistoryMenu, ItemSwitchHistoryActive,
        &pUserHistoryMenu, ItemUserHistoryMenu, ItemUserHistoryActive,
        
        &pAlarmRecordMenu, ItemAlarmRecordMenu, GetAlarmRecordActiv,
        &pClrAlarmRecord, ItemClrAlarm, ClrAlarmActiv,
        NULL};

u8 setMenu(Item **ppItem)
{
    ItmManage *pItmM = gpItemManage;

    while (pItmM != NULL) {
        if (ppItem == pItmM->pItem) {
            pItmM->pItemfun(NULL);
            return 1;
        }
        pItmM++;
    }

    return 0;
}

void OnTickSetPara(void *p)
{
    ItmManage *pItmM = gpItemManage;

    Screen *pCurrentScreen = (Screen *)p;
    Item **CurrentPpItem   = pCurrentScreen->m_layer[pCurrentScreen->m_LayerCount].st_ppItem;

    while (pItmM != NULL) {
        if (CurrentPpItem == pItmM->pItem) {
            if (pItmM->pActivfun != NULL) {
                pItmM->pActivfun(p);
                return;
            } else {
                return;
            }
        }
        pItmM++;
    }
}
