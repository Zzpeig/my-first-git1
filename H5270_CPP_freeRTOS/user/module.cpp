#include "module.h"
#include "GolabelPara.h"

// #define _GETDATA(x,y) getData((u8 *)m_pmoduledata,x,y,20,MODULE_NUM)
// #define _SETDATA(x,y,z) setData((u8 *)m_pmoduledata,x,y,20,MODULE_NUM,z)
// #define _GETBUFFADDR(x,y) getDataAddr((u8 *)m_pmoduledata,x,y,20,MODULE_NUM)

s8 gmoduleTPdeay2 = -1;

Module gModule;

Module *pModule = &gModule;
Module::Module()
{
}

Module::~Module()
{
}

void Module::SetPara(ModuleManage &pmodulemange)
{

    m_pSysData = *pmodulemange.ppsysData;
    // m_pcurr=(u16 *)&m_psysdata[LOADCURR];
    m_pworkstatus = &pmodulemange.pworkstatus;
    m_psetflag    = &pmodulemange.psetflag;
    m_prfreshdata = *pmodulemange.pprfreshdata;

    m_pmoduleaddr = pmodulemange._ponLineInfo;

    m_pModulectrl = *pmodulemange.ppMCtrl;

    m_pmoduledata = *pmodulemange.ppMdata;

    m_pPara = *pmodulemange.ppsysPara;

    m_pAcdata = *pmodulemange.ppAcdata;

    m_pMinfo = *pmodulemange.ppMInfo;
    //	  m_pModuleCommStatus= &(*pmodulemange.ppMInfo)->ModuleCommStatus;
    //
    //	 m_pModuleMaxCount= &(*pmodulemange.ppMInfo)->MoudleMaxCount;
    //
    //	 m_pModuleActCount= &(*pmodulemange.ppMInfo)->MoudleCount;
    //
    //
    //
    //	 m_psmrCount=&(*pmodulemange.ppMInfo)->smrCount;
    //	 m_pscrCount=&(*pmodulemange.ppMInfo)->scrCount;
    //
    //		m_ACount=&(*pmodulemange.ppMInfo)->phaseAcount;
    //    m_BCount=&(*pmodulemange.ppMInfo)->phaseBcount;
    //    m_CCount=&(*pmodulemange.ppMInfo)->phaseCcount;
}

void Module::Reflesh()
{
    u16 totalRateI = 0;
    s16 tmpAC[3]   = {0, 0, 0};

    m_pSysData->smrI      = 0;
    m_pSysData->scrI      = 0;
    m_pAcdata->st_Ia      = 0;
    m_pAcdata->st_Ib      = 0;
    m_pAcdata->st_Ic      = 0;
    m_pMinfo->smrCount    = 0;
    m_pMinfo->scrCount    = 0;
    m_pMinfo->phaseAcount = 0;
    m_pMinfo->phaseBcount = 0;
    m_pMinfo->phaseCcount = 0;

    for (u8 i = 0; i < m_pMinfo->MoudleMaxCount; i++) {

        // 流计整流模块及光伏模块电流，统计整流模块数目及光伏模块数目，统计各分相电流，及各相模块数目C
        if ((((u32)1 << i) & (m_pMinfo->ModuleCommStatus)) != 0) // 只统计在线模块的电流
        {
            // (*m_poutI)+=vpdata[i];//统计总电流
            if (_GETDATA(MODULETYPE, i) == DCDC) // 统计光伏电流
            {
                m_pSysData->scrI += _GETDATA(CURRENT, i) / 10;
                (m_pMinfo->scrCount)++;
            }

            if (_GETDATA(MODULETYPE, i) == ACDC) // 在整流模块条件下才计算，输入电流
            {
                m_pSysData->smrI += _GETDATA(CURRENT, i) / 10;
                (m_pMinfo->smrCount)++;

                if ((_GETDATA(PHASEPOSITION, i) % 3 == 0) && (_GETDATA(PHASEPOSITION, i) > 0)) // C相电流
                {
                    m_pAcdata->st_Ic += _GETDATA(CURRENT_AC, i) / 10;
                    m_pAcdata->st_Frq = _GETDATA(FREQUENCY, i) / 10;
                    tmpAC[0]          = _GETDATA(VOLTAGE_AC, i);
                    m_pMinfo->phaseCcount++;
                }

                if (_GETDATA(PHASEPOSITION, i) % 3 == 1) // A相电流
                {
                    m_pAcdata->st_Ia += _GETDATA(CURRENT_AC, i) / 10;
                    m_pAcdata->st_Frq = _GETDATA(FREQUENCY, i) / 10;
                    tmpAC[1]          = _GETDATA(VOLTAGE_AC, i);
                    m_pMinfo->phaseAcount++;
                }

                if (_GETDATA(PHASEPOSITION, i) % 3 == 2) // B相电流
                {
                    m_pAcdata->st_Ib += _GETDATA(CURRENT_AC, i) / 10;
                    m_pAcdata->st_Frq = _GETDATA(FREQUENCY, i) / 10;
                    tmpAC[2]          = _GETDATA(VOLTAGE_AC, i);
                    m_pMinfo->phaseBcount++;
                }

                if (_GETDATA(LIMIT_CURR_STATUS, i) == 0) // 设置限流标志，只要有一个模块限流，就设为限流
                {

                    *m_pworkstatus = 1; //
                }
            }

            totalRateI += _GETDATA(MODULE_RATE_I, i);
        }
    }

    //-------------------交流电压处理------------------------------------------
    u16 tmp16 = 0;
    u8 tmp8   = 0;

    for (u8 i = 0; i < 3; i++) // 求三相电压和
    {
        if (tmpAC[i] > 0) {
            tmp16 += tmpAC[i];
            tmp8++;
        }
    }

    if (tmp8 > 0) // 求三相电压平均值
    {
        tmp16 = tmp16 / tmp8;
    }

    if (tmpAC[1] > 0) // 若模块A相电压存在
        pgACmointor->st_Ua = tmpAC[1];
    else
        pgACmointor->st_Ua = tmp16; // 若不存在用三相平均电压代替

    if (tmpAC[2] > 0) // 若模块B相电压存在
        pgACmointor->st_Ub = tmpAC[2];
    else
        pgACmointor->st_Ub = tmp16; // 若不存在用三相平均电压代替

    if (tmpAC[0] > 0) // 若模块C相电压存在
        pgACmointor->st_Uc = tmpAC[0];
    else
        pgACmointor->st_Uc = tmp16; // 若不存在用三相平均电压代替

    if (m_pPara->gSinglePhase == 1) {
        pgACmointor->st_Ub = 22000;
        pgACmointor->st_Uc = 22000;
    }

    //--------------------------------------------------------------------------------------

    m_pSysData->moduI = m_pSysData->smrI + m_pSysData->scrI;

    m_pMinfo->moduleCap = totalRateI / (m_pMinfo->scrCount + m_pMinfo->smrCount); // 计算模块平均容量
    if (m_pSysData->moduI >= m_pSysData->battTtotalI)
        m_pSysData->loadI = m_pSysData->moduI - m_pSysData->battTtotalI; // 计算负载电流
    else
        m_pSysData->loadI = 0;

    m_pSysData->gMaxModuleCurr = m_pMinfo->moduleCap * m_pPara->gRateCurr / 10;
}

void Module::AssignAndGetData()
{

    static u16 lastaddr = 0;
    static u8 lastlight = 0, lightstatus = 1;
    u16 addr = 0;

    if (m_pmoduleaddr[4] > m_pmoduleaddr[2])
        m_pmoduleaddr[4] = 1;    // 当查找模块大于最大存在数时，变为第一个模块
    addr = m_pmoduleaddr[4] - 1; // 模块地址与储存空间地址变换

    if ((*m_psetflag & 0x01) == 0x01) {
        *m_psetflag &= 0xF0;

        if (addr >= lastaddr) // 查找模块加时
        {
            while ((((u32)1 << addr) & (m_pMinfo->ModuleCommStatus)) == 0) // 跳过不在线的模块
            {
                addr++;
                if (addr == 30) {
                    addr = 0;

                    lastaddr         = addr;        // 保存当次模块查找位，用以下一次查找
                    m_pmoduleaddr[4] = addr + 1;    // 当前模块
                    if (m_pMinfo->MoudleCount == 0) // 模块数为0时
                    {
                        m_pmoduleaddr[5] = 0;
                        m_pmoduleaddr[4] = 0;
                        for (u8 i = 0; i < 12; i++) {
                            m_prfreshdata[i] = 0;
                        }
                        m_prfreshdata[0] = 3;
                        m_prfreshdata[1] = 3;
                    }
                    return;
                }
            }

            u8 type = 0;

            if ((*m_psetflag & 0x10) == 0x10) // 查找类型为整流模块
            {
                type             = 2;
                m_pmoduleaddr[5] = m_pMinfo->smrCount;
            } else if ((*m_psetflag & 0x20) == 0x20) // 查找类型为光伏模块
            {
                type             = 3;
                m_pmoduleaddr[5] = m_pMinfo->scrCount;
            }
            while (_GETDATA(MODULETYPE, addr) != type) // 查找对应的模块类型
            {

                addr++;
                if (addr == 32) {
                    addr             = 0;
                    lastaddr         = addr;     // 保存当次模块查找位，用以下一次查找
                    m_pmoduleaddr[4] = addr + 1; // 当前模块
                    return;
                }
            }

        } else if (addr < lastaddr) // 查找模块减时
        {
            while ((((u32)1 << addr) & (m_pMinfo->ModuleCommStatus)) == 0) // 跳过不在线的模块
            {
                addr--;
                if (addr >= 32) {
                    addr = m_pmoduleaddr[2] - 1;
                    break;
                }
            }

            u8 type = 0;

            if ((*m_psetflag & 0x10) == 0x10) // 查找类型为整流模块
            {
                type             = 2;
                m_pmoduleaddr[5] = m_pMinfo->smrCount;
            } else if ((*m_psetflag & 0x20) == 0x20) // 查找类型为光伏模块
            {
                type             = 3;
                m_pmoduleaddr[5] = m_pMinfo->scrCount;
            }

            while (_GETDATA(MODULETYPE, addr) != type) // 查找对应的模块类型
            {

                addr--;
                if (addr >= 32) {
                    addr = m_pmoduleaddr[2] - 1;
                    break;
                }
            }
        }
        *m_psetflag = 0;

        // 模块限流与故障

        if ((_GETDATA(WRANNING, addr) & 0x01) == 0) // 无告警时显示限流状态，是否正常
        {
            m_prfreshdata[0] = _GETDATA(LIMIT_CURR_STATUS, addr);
        } else {
            m_prfreshdata[0] = 2; // 有告警时显示故障
        }

        // 输出电压
        (*(u16 *)(&m_prfreshdata[2])) = _GETDATA(VOLTAGE, addr);
        // 输出电流
        (*(u16 *)(&m_prfreshdata[4])) = _GETDATA(CURRENT, addr);
        // 输入电压
        (*(u16 *)(&m_prfreshdata[6])) = _GETDATA(VOLTAGE_AC, addr) / 10;
        // 输入电流
        (*(u16 *)(&m_prfreshdata[8])) = _GETDATA(CURRENT_AC, addr) / 10;
        // 温度
        (*(u16 *)(&m_prfreshdata[10])) = _GETDATA(TEMP, addr);
        // 开关
        if (_GETDATA(ONOFF, addr) == 0) // 开关
        {
            m_prfreshdata[1]  = 1; // 关机状态 开机 0：休眠 1：开机 2：关机
            m_prfreshdata[12] = 1; // 关机 动作显示  0：开机 1：关机

            if (pdisDisPlayData[13] == 1) // 检测是否有关机动作
            {
                pdisDisPlayData[13] = 0;
                SetModuleData(addr + 1, SET_ONOFF, 1);
            }

        } else {
            if (_GETDATA(MODULETYPE, addr) == ACDC) // 整流模块
            {
                if (m_pSysData->mflag.gsleepSucceedFlag == 1) // 处于休眠
                {
                    m_prfreshdata[1] = 0; // 关机状态 休眠
                } else {
                    m_prfreshdata[1] = 2; // 关机状态 关机
                }
            } else // 光伏
            {
                m_prfreshdata[1] = 2; // 关机状态 关机
            }

            m_prfreshdata[12] = 0;        // 开机 动作显示
            if (pdisDisPlayData[13] == 1) // 检测是否有开机动作
            {
                pdisDisPlayData[13] = 0;
                SetModuleData(addr + 1, SET_ONOFF, 0);
            }
        }
        /*
        //													//防盗锁定状态
        //													  if(genableTP==1)
        //														{

        //															  pdisDisPlayData[31]=(pModuleWRANNING[addr]&0xf0)>>4;
        //														}
        //
        //
        */
        //								//闪灯
        //
        if (lastlight != addr) // 当前的位置不等于上一个位置
        {

            lightstatus = 1;

            // 上一个位置的常亮灯
            SetModuleData(lastlight + 1, SET__LED_FLASH, 0); // 常亮
        } else {
            // 开当前位置的开闪灯
            if (lightstatus == 1) {
                lightstatus = 2;
                SetModuleData(addr + 1, SET__LED_FLASH, 2); // 闪灯
                /*
                //												  if(genableTP==1)//使能防盗
                //													{
                //
                //														  memset(gmoduleSN,0x20,16);
                //														  gmoduleSN[16]='\0';
                //														  gmoduleTPdeay2=5;//设置模块闪灯５秒后查询模块流水号
                //													}
                */
            }
        }

    } else {
        if (lightstatus == 2) // 退出模块界面时，使闪灯常亮
        {
            lightstatus = 1;
            SetModuleData(addr + 1, SET__LED_FLASH, 0); // 常亮
        }
    }

    lastlight        = addr;
    m_pmoduleaddr[4] = addr + 1;                 // 当前模块
    m_pmoduleaddr[1] = m_pMinfo->MoudleCount;    //((CanRuleLn *)pruleCtrl)->m_MoudleCount;//更新模块实时数量
    m_pmoduleaddr[2] = m_pMinfo->MoudleMaxCount; //((CanRuleLn *)pruleCtrl)->m_MoudleAccCount;//已获取模块数量
                                                 // pdisDisPlayData[30]=addr+1;//当前模块号，防盗用
    // TPaddr=addr+1;//当前模块号，防盗用
}

void Module::SetModuleData(u8 sn, u8 cmd, u8 act)
{
    m_pModulectrl->setAddr = sn;  // 模块地址
    m_pModulectrl->setCmd  = cmd; // 控制命令
    m_pModulectrl->isCmd   = 1;   // 突发命令使能
    m_pModulectrl->setData = act; // 控制数据
}
