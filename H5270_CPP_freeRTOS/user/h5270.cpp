#include "h5270.h"
//#include "GolabelPara.h"
#include "JinGui.h"
#include "common.h"
u16 gyh[6];
u16 gyl[6];
u32 gxh[6];
u32 gxl[6];

h52c0 gh5270;
h52c0 *pgh5270 = &gh5270;
extern u16 battlimit;
extern s16 temperature;
u8 saveEnergyOnSaveFlag = 0;

h52c0::h52c0(void)
{
    m_do._doData = 0;
    m_di._diData = 0;

    //	m_lenth16=(u32)m_pdata8head-(u32)m_pdata16head;
    //  m_lenth8=(u32)m_pdatatail-(u32)m_pdata8head;
}

void h52c0::Init(ModuleManage &rmodulemange)
{
    u8 i, adflag[2] = {0};

    m_io.set(BEE, BEE_OFF);
    m_pPara = *rmodulemange.ppsysPara;

    rmodulemange.pinputalarm = &m_di._diData;

    rmodulemange.poutputCtrl = &m_do._doData;

    readI2C(AD_PARA, adflag, 2);

    if (*((u16 *)adflag) == 0xa5a5) {
        for (i = 0; i < 6; i++) {
            readI2C(AD_PARA + 2 + i * 12, (u8 *)&gyh[i], 2);  // m_yh[i]=5100;
            readI2C(AD_PARA + 4 + i * 12, (u8 *)&gxh[i], 4);  // m_xh[i]=2553;
            readI2C(AD_PARA + 8 + i * 12, (u8 *)&gyl[i], 2);  // m_yl[i]=0;
            readI2C(AD_PARA + 10 + i * 12, (u8 *)&gxl[i], 4); // m_xl[i]=1649;
        }

    } else {
        for (i = 0; i < 6; i++) {
            gyh[i] = 5350;
            gyl[i] = 0;
            gxh[i] = 163826;
            gxl[i] = 0;

            if (i == 0) {
                gyh[i] = 450;
                gxh[i] = 58500;
                gxl[i] = 46400;
                gyl[i] = 0;
            }

            if (i == 1) {
                gyh[i] = 450;
                gxh[i] = 58500;
                gxl[i] = 46400;
                gyl[i] = 0;
            }

            if (i == 2) {
                gyh[i] = 24000;
                gxh[i] = 63350;
                gxl[i] = 47288;
            }

            if (i == 4) {
                gyh[i] = 5320;
                gxh[i] = 64160;
                gyl[i] = 4220;
                gxl[i] = 51970;
            }
        }
    }

    m_pdata16head = &(*rmodulemange.ppsysPara)->gSetfloatV;
    m_pdata8head  = &(*rmodulemange.ppsysPara)->gAutoBootEnable;
    m_pdatatail   = &(*rmodulemange.ppsysPara)->End_Data;
    // u16 tmplenth=sizeof(SysPara);

    m_lenth16 = (u32)m_pdata8head - (u32)m_pdata16head;
    m_lenth8  = (u32)m_pdatatail - (u32)m_pdata8head;
}

h52c0::~h52c0(void)
{
}

void h52c0::setdo(u8 _No)
{
    u16 tmp      = 1;
    m_do._doData = m_do._doData | (tmp << _No);
}
void h52c0::clrdo(u8 _No)
{
    u16 tmp      = 1;
    m_do._doData = m_do._doData & (~(tmp << _No));
}

void h52c0::portOntick(void)
{

    if (m_do._doBit.output0) {
        m_io.set(Relayer1, ON); // 用户1下电
    } else {
        m_io.set(Relayer1, OFF); // 用户1下电
    }

    if (m_do._doBit.output1) {
        m_io.set(Relayer2, ON); // 用户2下电
    } else {
        m_io.set(Relayer2, OFF); // 用户2下电
    }
    if (m_do._doBit.output2) {
        m_io.set(Relayer3, ON); // 电池下电
    } else {
        m_io.set(Relayer3, OFF); // 电池下电
    }

    if (m_do._doBit.output3) {
        m_io.set(Relayer4, ON);
    } else {
        m_io.set(Relayer4, OFF);
    }

    if (m_do._doBit.output4) {
        m_io.set(Relayer5, ON);
    } else {
        m_io.set(Relayer5, OFF);
    }

    if (m_do._doBit.output5) {
        m_io.set(Relayer6, ON);
    } else {
        m_io.set(Relayer6, OFF);
    }

    if (m_io.get(READ_DI1) == Bit_SET) {
        m_di._diBit.input0 = 1;
    } else {
        m_di._diBit.input0 = 0;
    }

    if (m_io.get(READ_DI2) == Bit_SET) {
        m_di._diBit.input1 = 1;
    } else {
        m_di._diBit.input1 = 0;
    }

    if (m_io.get(READ_DI3) == Bit_SET) {
        m_di._diBit.input2 = 1;
    } else {
        m_di._diBit.input2 = 0;
    }

    m_io.scankey(0); // 按键扫描
}

float b1;
float k;
// float test1;
// void h52c0::ad_calibration(u8 ch)
// {

//     if (gxh[ch] == gxl[ch]) return;
//     k  = (float)(*((s16 *)&gyh[ch]) - *((s16 *)&gyl[ch])) / (float)(gxh[ch] - gxl[ch]);
//     b1 = *((s16 *)&gyh[ch]) - k * gxh[ch];

//     m_result[ch] = AD_channel[ch] * k + b1;
// }
#define POWER_OFF_THRESHOLD 10000
TickType_t lastPowerOnTime = 0;
TickType_t lastPowerOffTime = 0;
SensorWarning sensorWarning = {0};
void h52c0:: ad_calibration(u8 ch)
{
	
	
//	if(gxh[ch] == gxl[ch])return ;
//	k=(float)(*((s16 *)&gyh[ch]) -*((s16*)&gyl[ch]))/(float)(gxh[ch]-gxl[ch]);
//  b1=*((s16*)&gyh[ch])-k*gxh[ch];
//	
//	    
//	     m_result[ch]=AD_channel[ch]*k+b1;
	
	
	
	
	if(ch==0)
	{
	  
		 m_result[ch]=((float)(AD_channel[ch]/NUMOFADCBUF)*8.05)-pgSysPara->gBase[0];
   	float	tmpf=(float)pgSysPara->gdiverter/pgSysPara->gdiverterV/4.7;//10;
 
		 tmpf=tmpf*pgSysPara->gGain[0];///1000;
		
		  m_result[ch]=m_result[ch]*tmpf/10000;///100;
		
		
	}
	else if(ch==2)
	{
//		float tmpf=AD_channel[ch]/NUMOFADCBUF*0.805;
//		 tmpf=0.2053*	tmpf-212.35;
//		m_result[ch]=tmpf*10;
		u32 *ptemxH=(u32 *)pgSysPara->gxhac;
		u32 *ptemxL=(u32 *)pgSysPara->gxlac;
		
			k=(float)(*((s16 *)&pgSysPara->gyHac) -*((s16*)&pgSysPara->gyLac))/(float)(*ptemxH-*ptemxL);
      b1=*((s16*)&pgSysPara->gyHac)-k*(*ptemxH);
	
	    
	     m_result[ch]=AD_channel[ch]*k+b1;
	}
	else if(ch==3)
	{
        s16 voltage = (AD_channel[ch] / NUMOFADCBUF) * 0.805 * 4;
        if(voltage > 5500)
        {
            // 传感器故障
            sensorWarning.sensor_AI1_Fault = 1;
            sensorWarning.sensor_AI1_PowerOff = 0;
            sensorWarning.noSensor_AI1_Or_Fault = 0;
        }
        else if(voltage <= 5500 && voltage > 3500)
        {
            // 有市电
            if(lastPowerOnTime == 0)
            {
                lastPowerOnTime = xTaskGetTickCount();
            }
            else if(xTaskGetTickCount() - lastPowerOnTime > POWER_OFF_THRESHOLD)
            {
                // 如果超过阈值，认为是市电恢复
                lastPowerOffTime = 0;
                switchModule.isPowerOff = false;
                sensorWarning.sensor_AI1_PowerOff = 0;
                sensorWarning.sensor_AI1_Fault = 0;
                sensorWarning.noSensor_AI1_Or_Fault = 0;
            }
        }
        else if(voltage <= 3500 && voltage > 1500)
        {
            // 无市电
            if(lastPowerOffTime == 0)
            {
                lastPowerOffTime = xTaskGetTickCount();
            }
            else if(xTaskGetTickCount() - lastPowerOffTime > POWER_OFF_THRESHOLD)
            {
                // 如果超过阈值，认为是市电断开
                lastPowerOnTime = 0;
                switchModule.isPowerOff = true;
                sensorWarning.sensor_AI1_PowerOff = 1;
                sensorWarning.sensor_AI1_Fault = 0;
                sensorWarning.noSensor_AI1_Or_Fault = 0;
            }
        }
        else if(voltage <= 1500)
        {
            // 传感器未接入或故障
            lastPowerOnTime = 0;
            lastPowerOffTime = 0;
            sensorWarning.noSensor_AI1_Or_Fault = 1;
            sensorWarning.sensor_AI1_PowerOff = 0;
            sensorWarning.sensor_AI1_Fault = 0;
        }
	}
	else if(ch==4)
	{
		 m_result[ch]=(AD_channel[ch]/NUMOFADCBUF)*0.805*2;
		
		 m_result[ch]= m_result[ch]*pgSysPara->gGain[3]/1000;
		
	}
	else if(ch==5)
	{
        s16 voltage = (AD_channel[ch] / NUMOFADCBUF) * 0.805 * 4;
        if(voltage > 5500)
        {
            // 传感器故障
            sensorWarning.sensor_AI2_Fault = 1;
            sensorWarning.sensor_AI2_PowerOff = 0;
            sensorWarning.noSensor_AI2_Or_Fault = 0;
        }
        else if(voltage <= 5500 && voltage > 3500)
        {
            // 有市电
            sensorWarning.sensor_AI2_PowerOff = 0;
            sensorWarning.sensor_AI2_Fault = 0;
            sensorWarning.noSensor_AI2_Or_Fault = 0;
        }
        else if(voltage <= 3500 && voltage > 1500)
        {
            // 无市电
            sensorWarning.sensor_AI2_PowerOff = 1;
            sensorWarning.sensor_AI2_Fault = 0;
            sensorWarning.noSensor_AI2_Or_Fault = 0;
        }
        else if(voltage <= 1500)
        {
            // 传感器未接入或故障
            sensorWarning.noSensor_AI2_Or_Fault = 1;
            sensorWarning.sensor_AI2_PowerOff = 0;
            sensorWarning.sensor_AI2_Fault = 0;
        }
	}
	else if(ch == 6)
    {
        s16 voltage = (AD_channel[ch] / NUMOFADCBUF) * 0.805 * 4;
        if(voltage > 5500)
        {
            // 传感器故障
            sensorWarning.sensor_AI3_Fault = 1;
            sensorWarning.sensor_AI3_PowerOff = 0;
            sensorWarning.noSensor_AI3_Or_Fault = 0;
        }
        else if(voltage <= 5500 && voltage > 3500)
        {
            // 有市电
            sensorWarning.sensor_AI3_PowerOff = 0;
            sensorWarning.sensor_AI3_Fault = 0;
            sensorWarning.noSensor_AI3_Or_Fault = 0;
        }
        else if(voltage <= 3500 && voltage > 1500)
        {
            // 无市电
            sensorWarning.sensor_AI3_PowerOff = 1;
            sensorWarning.sensor_AI3_Fault = 0;
            sensorWarning.noSensor_AI3_Or_Fault = 0;
        }
        else if(voltage <= 1500)
        {
            // 传感器未接入或故障
            sensorWarning.noSensor_AI3_Or_Fault = 1;
            sensorWarning.sensor_AI3_PowerOff = 0;
            sensorWarning.sensor_AI3_Fault = 0;
        }
    }

}

u32 W100ms[2] = {0, 0};
u16 h52c0::reCalibrationBase(s16 value) 
{
    float tmpf = (float)pgSysPara->gdiverter/pgSysPara->gdiverterV/4.7;//10;
    tmpf=tmpf*pgSysPara->gGain[0];///1000;

    u16 tmp=((float)(AD_channel[0]/NUMOFADCBUF)*8.05)-(float)value/tmpf*10000;
	
	return tmp;
}
u8 ghumi; // 湿度值

void h52c0::GetAdc(ModuleManage &rmodulemange)
{
    u8 i;

    // ReadADResult();
    ReadADCResult();
    for (i = 0; i < 8; i++)
        ad_calibration(i);

    (*rmodulemange.ppsysData)->battI1   = 0;           // 电池1
    (*rmodulemange.ppsysData)->battI2   = m_result[1]; // 电池2
    (*rmodulemange.ppsysData)->acV      = m_result[2]; // 交流输入电压
    (*rmodulemange.ppsysData)->dcvotage = m_result[4]; // 直流电压
    (*rmodulemange.ppsysData)->temp     = temperature;

    (*rmodulemange.ppsysData)->battTtotalI = (*rmodulemange.ppsysData)->battI1 +
                                             (*rmodulemange.ppsysData)->battI2;
}

void h52c0::readI2C(u16 nAddr, u8 *pDat, u16 nLen)
{
    taskENTER_CRITICAL();
    gEprom.ReadString(nAddr, pDat, nLen);
    taskEXIT_CRITICAL();
}

void h52c0::writeI2C(u16 nAddr, u8 *pDat, u16 nLen)
{
    taskENTER_CRITICAL();
    gEprom.WriteString(nAddr, pDat, nLen);
    taskEXIT_CRITICAL();
}

void h52c0::readI2C2(u16 nAddr, u8 *pDat, u16 nLen)
{
    //		taskENTER_CRITICAL();
    //	   gEprom1.ReadString(nAddr, pDat,  nLen);
    //	  taskEXIT_CRITICAL();
}

void h52c0::writeI2C2(u16 nAddr, u8 *pDat, u16 nLen)
{
    //		taskENTER_CRITICAL();
    //	   gEprom1.WriteString(nAddr, pDat,  nLen);
    //	  taskEXIT_CRITICAL();
}

/*
1，先读取记录标记，若标记存在，则读取最后记录位置，若记录不存在，则以0为读录起始位置，并设置记录标记
2，设置记录信息，最大条数 _pReMax，最总条数_pReTotal 均为当前记录位置加1
3，最大条数 _pReMax 只增加到ReLen，就不再增加，并将该值写入储存器
4，返回记录信息的最后一条的位置
*/

u16 h52c0::SaveRecordInfo(u16 BaseAddr, void *pRecord, u16 ReLen, u8 ch)
{
    RecordInfo *pRecInfo = (RecordInfo *)pRecord;
    u16 flag, count = 0;

    if (ch == 1) {
        readI2C(BaseAddr, (u8 *)&flag, 2);
        if (flag != 0xA5A5) {
            flag = 0xA5A5;
            writeI2C(BaseAddr, (u8 *)&flag, 2); // 作第一次记录标记
        } else {
            readI2C(BaseAddr + 2, (u8 *)&count, 2); // 非第一次记录，读取存储记录数
        }
    } else if (ch == 2) {
        readI2C2(BaseAddr, (u8 *)&flag, 2);
        if (flag != 0xA5A5) {
            flag = 0xA5A5;
            writeI2C2(BaseAddr, (u8 *)&flag, 2); // 作第一次记录标记
        } else {
            readI2C2(BaseAddr + 2, (u8 *)&count, 2); // 非第一次记录，读取存储记录数
        }
    }

    if (*(pRecInfo->_pReMax) < ReLen) {

        *(pRecInfo->_pReMax) = count + 1;
        if (*(pRecInfo->_pReMax) == ReLen) {
            savePara(pRecInfo->_pReMax);
        }
    }

    *(pRecInfo->_pReTotal) = count + 1;

    return count;
}

void h52c0::savePara(void *paddr)
{
    u16 offset;
    u8 datatype;
    if (paddr < m_pdata16head) return; // 参数地址无效
    if (paddr > m_pdatatail) return;   // 参数地址无效
    if (paddr >= m_pdata16head)        // 保存双字节数据
    {
        datatype = 2;                               // 双字节类型
        offset   = (u32)paddr - (u32)m_pdata16head; // 计算偏移量
        writeI2C(SYS_PARA + offset, (u8 *)paddr, datatype);

    } else // 保单字节数据
    {
        datatype = 1;                              // 单字节类型
        offset   = (u32)paddr - (u32)m_pdata8head; // 计算偏移量
        writeI2C(SYS_PARA + m_lenth16 + offset, (u8 *)paddr, datatype);
    }
}

void InitializeSwitchModule(void)
{
    u8 i;
    for (i = 0; i < MAX_SLOT_NUM; i++) {
        switchModule.moduleConfig[i].powerOffVoltage = 4700;
        switchModule.moduleConfig[i].recoveryVoltage = 5000;
        switchModule.moduleConfig[i].powerOffTime = 180;
        switchModule.moduleConfig[i].powerOffEnergy = 1000;
        switchModule.moduleConfig[i].authorized = 1; // 默认授权
        for (u8 j = 0; j < MAX_SCHEDULE_PERIODS; j++) {
            switchModule.moduleConfig[i].scheduledPowerOffPeriods[j].isActive = 0; // 默认不启用定时关机
            switchModule.moduleConfig[i].scheduledPowerOffPeriods[j].start.hour = 1;
            switchModule.moduleConfig[i].scheduledPowerOffPeriods[j].start.minute = 1;
            switchModule.moduleConfig[i].scheduledPowerOffPeriods[j].start.second = 0;
            switchModule.moduleConfig[i].scheduledPowerOffPeriods[j].end.hour = 2;
            switchModule.moduleConfig[i].scheduledPowerOffPeriods[j].end.minute = 2;
            switchModule.moduleConfig[i].scheduledPowerOffPeriods[j].end.second = 0;
            switchModule.moduleConfig[i].scheduledPowerOffPeriods[j].startTime = 61;
            switchModule.moduleConfig[i].scheduledPowerOffPeriods[j].endTime = 122;

            switchModule.moduleConfig[i].exemptPowerOffPeriods[j].isActive = 0; // 默认不启用免责下电
            switchModule.moduleConfig[i].exemptPowerOffPeriods[j].start.hour = 1;
            switchModule.moduleConfig[i].exemptPowerOffPeriods[j].start.minute = 1;
            switchModule.moduleConfig[i].exemptPowerOffPeriods[j].start.second = 0;
            switchModule.moduleConfig[i].exemptPowerOffPeriods[j].end.hour = 2;
            switchModule.moduleConfig[i].exemptPowerOffPeriods[j].end.minute = 2;
            switchModule.moduleConfig[i].exemptPowerOffPeriods[j].end.second = 0;
            switchModule.moduleConfig[i].exemptPowerOffPeriods[j].startTime = 61;
            switchModule.moduleConfig[i].exemptPowerOffPeriods[j].endTime = 122;
        }
        // switchModule.moduleConfig[i].maxOverloadCurrent = 6400;
    }
}

void ReadHistoryRecord(void)
{
    for(u8 index = 0; index < HIS_RECORD_NUM; index++)
    {
        u16 offset = index * sizeof (SystemHistory);
        pgh5270->readI2C(SWITCH_HISTORY_ADDRESS + offset, (u8*)&switchModule.systemHistory[index], sizeof(SystemHistory));
    }
}
void h52c0::InitPara(void)
{
    u16 _flag, _len8, _len16;
    readI2C(SYS_PARA_FLAG, (u8 *)&_flag, 2);
    InitializeSwitchModule();
    if (_flag != PARA_FLAG) {
        writeI2C(SYS_PARA, (u8 *)m_pdata16head, m_lenth8 + m_lenth16);
        _flag = PARA_FLAG;
        writeI2C(SYS_PARA_FLAG, (u8 *)&_flag, 2);
        writeI2C(SYS_PARA_LEN8, (u8 *)&m_lenth8, 2);
        writeI2C(SYS_PARA_LEN16, (u8 *)&m_lenth16, 2);
        u8 offset = 0;
        pgh5270->writeI2C(SWITCH_HISTORY__OFFSET, &offset, sizeof(offset));
		pgh5270->writeI2C(SWITCH_PARA_ADDRESS, (u8*)&switchModule.moduleConfig, sizeof(ModuleConfig)* MAX_MODULES);
    } else {
        readI2C(SWITCH_HISTORY__OFFSET, &historyArrayIndex, sizeof(historyArrayIndex));
        ReadHistoryRecord();
		pgh5270->readI2C(SWITCH_PARA_ADDRESS, (u8*)&switchModule.moduleConfig, sizeof(ModuleConfig)* MAX_MODULES);
		pgh5270->readI2C(SWITCH_PARA_ADDRESS - 1, (u8 *)&switchModule.powerOffEnabled, 1); 
        readI2C(SYS_PARA_LEN8, (u8 *)&_len8, 2);          // 读出单字节保存长度
        readI2C(SYS_PARA_LEN16, (u8 *)&_len16, 2);        // 读出双字节保存长度
        if ((_len8 == m_lenth8) && (_len16 == m_lenth16)) // 参数储存空间未发生变化
        {
            readI2C(SYS_PARA, (u8 *)m_pdata16head, m_lenth8 + m_lenth16); // 加载I2C中的参数
        } else                                                            // 参数储存空间已发生变化
        {

            u16 tmplen8;
            u16 tmplen16;

            if (_len16 < m_lenth16) {
                tmplen16 = _len16;
            } else {
                tmplen16 = m_lenth16;
            }

            if (_len8 < m_lenth8) {
                tmplen8 = _len8;
            } else {
                tmplen8 = m_lenth8;
            }

            readI2C(SYS_PARA, (u8 *)m_pdata16head, tmplen16);          // 读取原双字节参数
            readI2C(SYS_PARA + tmplen16, (u8 *)m_pdata8head, tmplen8); // 读取原单字节参数

            // 双字节在前，解决单字节，奇数增量时，单字节长度有可能不增加的问题。
            if (_len16 < m_lenth16) // 只处理增加的变量，减少变量不处理
            {

                writeI2C(SYS_PARA + _len16, (u8 *)m_pdata16head + _len16, m_lenth16 - _len16); // 将增加变量回写到I2C
                writeI2C(SYS_PARA + m_lenth16, (u8 *)m_pdata8head, _len8);                     // 将取原单字节参数写到I2C
                writeI2C(SYS_PARA_LEN16, (u8 *)&m_lenth16, 2);
            } else if (_len16 > m_lenth16) // 只处理增加的变量，减少变量不处理
            {
                writeI2C(SYS_PARA_LEN16, (u8 *)&m_lenth16, 2); // 回写正确参数长度
            }

            if (_len8 < m_lenth8) // 只处理增加的变量，减少变量不处理
            {
                writeI2C(SYS_PARA + m_lenth16 + _len8 // 基地址+新双字节长+单字节原有长度
                         ,
                         (u8 *)(m_pdata16head + m_lenth16 + _len8) // 基地址+新双字节长+单节原有长度
                         ,
                         m_lenth8 - _len8); // 将增加变量回写到I2C
                writeI2C(SYS_PARA_LEN8, (u8 *)&m_lenth8, 2);
            } else if (_len8 > m_lenth8) // 参数长度错误，（可能引起其它内存内间被改写，更正长度以免出错）
            {
                writeI2C(SYS_PARA_LEN8, (u8 *)&m_lenth8, 2); // 回写正确参数长度
            }
        }
    }

    //	 //初始化告警记录长度信息
    //        readI2C(ALARM_DATA_FlAG,(u8 *)&_flag,2);//读取记录位置
    //				if(_flag==0xA5A5)
    //				{
    //					readI2C(ALARM_DATA_LEN,(u8 *)&recordAlarmCount,2);//读取最后一条告警记录位置
    //
    //					//recordAlarmCount++;//加1换算成当前记录数 如位置0，有一条记录，最后位置1，有两条记录
    //					if(m_pPara->galarmRecordMax<ALARM_RECORD_LEN)
    //					m_pPara->galarmRecordMax=recordAlarmCount;
    //
    //					readI2C(ALARM_DATA_HEAD,(u8 *)&alarmhead[0],12);
    //					readI2C(ALARM_DATA_TAIL,(u8 *)&alarmtail[0],12);
    //
    //
    //				}
    //		//初始化抄表记录长度信息
    //
    //    readI2C(ENERGY_DATA_FLAG,(u8 *)&_flag,2);
    //					if(_flag==0xA5A5)
    //					{
    //						readI2C(ENERGY_DATA_LEN,	(u8 *)&EnergyDataWriteConunt,1);//读出抄表记录指针
    //						if(m_pPara->genergyDateRecordMax<ENERGY_DATE_RECORD_LEN)
    //					    m_pPara->genergyDateRecordMax=EnergyDataWriteConunt;
    //
    //					}
    //
    //	 //初始化用户配电记录长度信息
    //				readI2C2(ENERGY_90DAY_DATA_FLAG,(u8 *)&_flag,2);
    //					if(_flag==0xA5A5)
    //					{
    //						readI2C2(ENERGY_90DAY_DATA_LEN,	(u8 *)&EnergyDataWriteConunt90,1);//读出抄表记录指针
    //						if(m_pPara->genergyDateRecord90Max<ENERGY_DATE_90_RECORD_LEN)
    //					    m_pPara->genergyDateRecord90Max=EnergyDataWriteConunt90;
    //
    //					}
    //
    //
    //
    //
    //		//初始化电池测试记录长度
    //				readI2C(BATT_TEST_DATA_FLAG,(u8 *)&_flag,2);
    //				if(_flag==0xA5A5)
    //					{
    //						readI2C(BATT_TEST_DATA_LEN,	(u8 *)&gbattTestCount,1);//读出抄表记录指针
    //						if(m_pPara->gdisBattRecordMax<DIS_BATT_RECORD_LEN)
    //					    m_pPara->gdisBattRecordMax=gbattTestCount;
    //
    //					}
    //
}

s16 h52c0::GetOffSet(void *paddr)
{
    if (paddr < m_pdata16head) return -1; // 参数地址无效
    if (paddr > m_pdatatail) return -1;   // 参数地址无效

    return (u32)paddr - (u32)m_pdata16head; // 计算偏移量
}

void h52c0::SaverUserEenergy(void)
{
    //	 u16 *ptmp= (u16*)(&gpEnergy_100Wh[0]);
    //	 bkp_data_write(BKP_DATA_11,ptmp[0]);//本地支路电流1
    //	 bkp_data_write(BKP_DATA_12,ptmp[1]);
    //
    //
    //    	ptmp= (u16*)(&gpEnergy_100Wh[1]);
    //	   bkp_data_write(BKP_DATA_13,ptmp[0]);//本地支路电流2
    //	   bkp_data_write(BKP_DATA_14,ptmp[1]);
}

//
// 将32位交流电能数据保存到BKP_DATA_22及以后的备份寄存器中
void h52c0::SaveACDataToBuckUpReg(u8 n, void *pdat)
{
    //	u8  data_num;
    //	   u16 *ptmp=(u16*)pdat;
    //
    //	       if((u32*)pdat==totalEnergy)
    //				 {
    //					   data_num=23+2*n;//从 BKP_DATA_22 开始到 BKP_DATA_31
    //				 }
    //				 else if((u32*)pdat==powerRate)
    //				 {
    //					  data_num=33+2*n;//从 BKP_DATA_32 开始到 BKP_DATA_41
    //				 }
    //
    //	     bkp_data_write((bkp_data_register_enum)data_num,ptmp[2*n]);//本地支路电流1
    //	     bkp_data_write((bkp_data_register_enum)(data_num+1),ptmp[2*n+1]);
    //
    //
    //
}

// 从BKP_DATA_22及以后的备份寄存器中取出交流电能数据放到内存中
void h52c0::GetACDataFromBuckUpReg(u8 n, void *pdat)
{
    //	u8  data_num;
    //	   u16 *ptmp=(u16*)pdat;
    //
    //	       if((u32*)pdat==totalEnergy)
    //				 {
    //					   data_num=23+2*n;//从 BKP_DATA_22 开始到 BKP_DATA_31
    //				 }
    //				 else if((u32*)pdat==powerRate)
    //				 {
    //					  data_num=33+2*n;//从 BKP_DATA_32 开始到 BKP_DATA_41
    //				 }
    //

    //	       ptmp[2*n]=bkp_data_read((bkp_data_register_enum)data_num);
    //	       ptmp[2*n+1]=bkp_data_read((bkp_data_register_enum)(data_num+1));
}

void h52c0::SaveEnergyOnTick(void)
{

    //	  u16 count;
    //
    //	//抄表日电量记录
    //	    if(gtestSaveFlag==1)//电池测试记录共10条
    //			{u16 flag=0;
    //				  gtestSaveFlag=0;

    //
    //				     	RecordInfo Record={ &gbattTestCount,&gdisBattRecordMax,NULL};
    //
    //							 count=pgh52c0->SaveRecordInfo(BATT_TEST_DATA_FLAG,&Record,DIS_BATT_RECORD_LEN,1);
    //
    //							  writeI2C(BATT_TEST_DATA_STAR +0+count*14,(u8 *)&gtestStarTimer,6);
    //							  writeI2C(BATT_TEST_DATA_STAR +6+count*14,(u8 *)&gtestStopTimer,6);
    //							  writeI2C(BATT_TEST_DATA_STAR +12+count*14,(u8 *)&pMonitor->m_saveDischarge,2);
    //							     count++;
    //							   if(count==DIS_BATT_RECORD_LEN)
    //									  count=0;
    //							  writeI2C(BATT_TEST_DATA_LEN,(u8 *)&count,2);
    //

    //			}

    //			if(gTimer.day==gGetEnergyDay)//抄表日电量保存
    //			{
    //
    //
    //						 if((gTimer.min==53)&&(gTimer.hour ==23))
    //							{
    //								saveEnergyOnSaveFlag=1;
    //							}
    //
    //
    //						 if((gTimer.min==54)&&(gTimer.hour ==23))
    //						 {
    //
    //							 if(saveEnergyOnSaveFlag==1)
    //							 {
    //								 saveEnergyOnSaveFlag=0;

    //								  RecordInfo Record={  &EnergyDataWriteConunt,&genergyDateRecordMax,NULL};
    //
    //							    count=pgh52c0->SaveRecordInfo(ENERGY_DATA_FLAG,&Record,ENERGY_DATE_RECORD_LEN,1);
    //
    //
    //									writeI2C(ENERGY_DATA_STAR+count*TOTAL_DATA_LEN,(u8 *)&gTimer,6);//写入存诸时间
    //						      writeI2C(ENERGY_DATA_STAR+count*TOTAL_DATA_LEN+TIME_LEN,(u8 *)gDCdistribution.pst_userEnerqy,32);//8个租户电能
    //						      writeI2C(ENERGY_DATA_STAR+count*TOTAL_DATA_LEN+TIME_LEN+USER_ENERGY_DATA_LEN,(u8 *)totalEnergy,AC_ENERGYDATA_LEN);//交流电能及电费  powerRate 直接跟着totalEnergy 后面
    //
    //																		count++;
    //																		if(count==48) //总空间占用为50*48=2400byte
    //																		{
    //																			count=0;//总共存48个月
    //																		}
    //																	 writeI2C(ENERGY_DATA_LEN,	(u8 *)&count,2);
    //
    //								}
    //
    //
    //
    //
    //            }
    //			}

    // 90天用户电量记录

    //			if((gTimer.min==58)&&(gTimer.hour ==23))
    //			{
    //				saveEnergyOnSaveFlag=1;
    //			}
    //
    //

    //		 if((gTimer.min==59)&&(gTimer.hour ==23))
    //		 {
    //				 if(saveEnergyOnSaveFlag==1)
    //				 {
    //						saveEnergyOnSaveFlag=0;
    //					 u16 flag=0;
    //
    //
    //
    //						 RecordInfo Record={&EnergyDataWriteConunt90,&genergyDateRecord90Max,NULL};
    //
    //					count=pgh52c0->SaveRecordInfo(ENERGY_90DAY_DATA_FLAG,&Record,ENERGY_DATE_90_RECORD_LEN,2);
    //
    //
    //
    //
    //
    //						  writeI2C2(ENERGY_90DAY_DATA_START+count*TOTAL_DATA_LEN,(u8 *)&gTimer,6);//写入存诸时间
    //						  writeI2C2(ENERGY_90DAY_DATA_START+count*TOTAL_DATA_LEN+TIME_LEN,(u8 *)gDCdistribution.pst_userEnerqy,32);//8个租户电能
    //						  writeI2C2(ENERGY_90DAY_DATA_START+count*TOTAL_DATA_LEN+TIME_LEN+USER_ENERGY_DATA_LEN,(u8 *)totalEnergy,AC_ENERGYDATA_LEN);//交流电能及电费  powerRate 直接跟着totalEnergy 后面
    //
    //
    //

    //
    //								 count++;
    //						 if(count==90)  //每天存入24条，共存保存最
    //							 {
    //									count=0;
    //							 }
    //
    //									writeI2C2(ENERGY_90DAY_DATA_LEN,(u8 *)&count,2);//写入位置
    //
    //
    //				 }
    //		}
}
