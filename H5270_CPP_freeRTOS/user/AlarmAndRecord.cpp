// #include "GolabelPara.h"
#include "JinGui.h"
#include "AlarmAndRecord.h"

u8 alram_led_bee_flag = 0;

AlarmAndRecord gAlarmAndRecord, *pgAlarmAndRecord = &gAlarmAndRecord;

typedef struct
{
	/* data */
    u32 switchOff;
	u32 switchFault;
	u32 switchCommFailed;
	u32 switchProtect;
    u32 switchOverCurrent;
    u32 switchShortFault;
}SwitchWarning;

typedef struct
{
    /* data */
    u8 sensor_AI1_PowerOff;
    u8 sensor_AI1_Fault;
    u8 noSensor_AI1_Or_Fault;

    u8 sensor_AI2_PowerOff;
    u8 sensor_AI2_Fault;
    u8 noSensor_AI2_Or_Fault;

    u8 sensor_AI3_PowerOff;
    u8 sensor_AI3_Fault;
    u8 noSensor_AI3_Or_Fault;

}SensorWarningFlag;

SensorWarningFlag sensorWarningFlag = {0, 0, 0, 0, 0, 0, 0, 0, 0};
SwitchWarning switchModuleWarning = {0, 0, 0, 0, 0};

AlarmAndRecord::AlarmAndRecord()
{
}

AlarmAndRecord::~AlarmAndRecord()
{
}

void AlarmAndRecord::Init(ModuleManage &rgmodulemange)
{
    m_pmodulemange            = &rgmodulemange;
    rgmodulemange.palarmtable = (u16 *)pvPortMalloc(sizeof(u16) * 101);
    m_palramtable             = rgmodulemange.palarmtable;
    m_pRecord                 = (record *)pvPortMalloc(sizeof(record));

    rgmodulemange.m_pAlarmRecord = m_pRecord;
    m_pRecord->Init(ALARM_DATA, 8, 2000);
    m_pwflag = &rgmodulemange.wflag;

    static WarnCtrl gWarnCtrlList[] = {
        // ��һ�Ƚ�ֵ���ڵڶ��Ƚ�ֵʱ�������澯����
        //  ��һ�Ƚ�ֵ                                                            �ڶ��Ƚ�ֵ               ���?  �澯״̬  �豸����    �澯����   �澯��         ��������
        (u16 *)&(*rgmodulemange.ppAcdata)->st_Ua, &(*rgmodulemange.ppsysPara)->gInOverVLimit, 0, 0, DEV_AC, AC_V_H, 1, /*A��*/ 1, /*�е�  0*/
        (u16 *)&(*rgmodulemange.ppAcdata)->st_Ub, &(*rgmodulemange.ppsysPara)->gInOverVLimit, 0, 0, DEV_AC, AC_V_H, 2, /*B��*/ 1, /*�е�  1*/
        (u16 *)&(*rgmodulemange.ppAcdata)->st_Uc, &(*rgmodulemange.ppsysPara)->gInOverVLimit, 0, 0, DEV_AC, AC_V_H, 3, /*C��*/ 1, /*�е�  2*/
        &(*rgmodulemange.ppsysPara)->gInOwrVLimit, (u16 *)&(*rgmodulemange.ppAcdata)->st_Ua, 0, 0, DEV_AC, AC_V_L, 1, /*A��*/ 1,  /*�е�  3*/
        &(*rgmodulemange.ppsysPara)->gInOwrVLimit, (u16 *)&(*rgmodulemange.ppAcdata)->st_Ub, 0, 0, DEV_AC, AC_V_L, 2, /*B��*/ 1,  /*�е�  4*/
        &(*rgmodulemange.ppsysPara)->gInOwrVLimit, (u16 *)&(*rgmodulemange.ppAcdata)->st_Uc, 0, 0, DEV_AC, AC_V_L, 3, /*C��*/ 1,  /*�е�  5*/
        &(*rgmodulemange.ppAcdata)->st_Ia, &(*rgmodulemange.ppsysPara)->gInOverILimit, 0, 0, DEV_AC, AC_I_H, 1, /*A��*/ 1,        /*�е�  6*/
        &(*rgmodulemange.ppAcdata)->st_Ib, &(*rgmodulemange.ppsysPara)->gInOverILimit, 0, 0, DEV_AC, AC_I_H, 2, /*B��*/ 1,        /*�е�  7*/
        &(*rgmodulemange.ppAcdata)->st_Ic, &(*rgmodulemange.ppsysPara)->gInOverILimit, 0, 0, DEV_AC, AC_I_H, 3, /*C��*/ 1,        /*�е�  8*/
        &(*rgmodulemange.ppAcdata)->st_Frq, &(*rgmodulemange.ppsysPara)->gOverFLimit, 0, 0, DEV_AC, AC_F_H, 0, /*   */ 1,         /*�е�  9*/
        &(*rgmodulemange.ppsysPara)->gOwrFLimit, &(*rgmodulemange.ppAcdata)->st_Frq, 0, 0, DEV_AC, AC_F_L, 0, /*   */ 1,          /*�е� 10*/
        &(*rgmodulemange.ppsysData)->dcvotage, &(*rgmodulemange.ppsysPara)->gOutOverVLimit, 0, 0, DEV_DC, DC_V_H, 0, 0,           /*ϵͳ 11*/
        &(*rgmodulemange.ppsysPara)->gOutOwrVLimit, &(*rgmodulemange.ppsysData)->dcvotage, 0, 0, DEV_DC, DC_V_L, 0, 0,            /*ϵͳ 12*/
        (u16 *)&(*rgmodulemange.ppsysData)->temp, &(*rgmodulemange.ppsysPara)->ghtemp, 0, 0, DEV_DC, BATT_H, 0, 0,                /*ϵͳ 13*/
        &(*rgmodulemange.ppsysPara)->gltemp, (u16 *)&(*rgmodulemange.ppsysData)->temp, 0, 0, DEV_DC, BATT_L, 0, 0,                /*ϵͳ 14*/

    };

    m_pWCtrl = gWarnCtrlList;

    m_ctrlenth = sizeof(gWarnCtrlList) / sizeof(WarnCtrl);

    rgmodulemange.pAlarmTableCtr = &m_tableLen[1];
}

void AlarmAndRecord::OnTick()
{
    static u8 delaystart = 10;
    static u32 wflag = 0, modulecommfault = 0, modulefault = 0, inputalarm = 0, outputctrl = 0;
	static u32 switchOff = 0, switchFault = 0, switchCommFail = 0, switchProtect = 0, switchOverCurrent = 0, switchShortFault = 0;
	static u8 powerOff = 0, sensorFault = 0, noSensorOrFault = 0;
    static u8 oil_1_PowerOff = 0, oil_1_SensorFault = 0, oil_1_NoSensorOrFault = 0;
    static u8 oil_2_PowerOff = 0, oil_2_SensorFault = 0, oil_2_NoSensorOrFault = 0;
    if (delaystart > 0)
        delaystart--;

    if (delaystart > 0) return;

    setOutCtrl();

#ifdef __AC_INPUT__
    for (u8 i = 0; i < m_ctrlenth; i++) {
        if ((((u32)1 << i) & *m_pwflag) == 0) {
            if (*(s16 *)m_pWCtrl[i].pscor > *(s16 *)m_pWCtrl[i].pdist) // �ⷢ�澯
            {
                m_pWCtrl[i]._record.end = 0; // �Ǹ澯�ָ�
                addAlarm(i, NULL);           // д��ʵʱ�澯
                saveAlarmRecord(i, NULL);    // ���澯д��E2PROM
                *m_pwflag |= ((u32)1 << i);  // ���ñ�־λ
            }
        } else {
            if (*(s16 *)m_pWCtrl[i].pscor <= *(s16 *)m_pWCtrl[i].pdist) // �澯�ָ�
            {

                minusAlarm(i, NULL);         // ȡ��ʵʱ�澯
                *m_pwflag &= ~((u32)1 << i); // ȡ����λ
                m_pWCtrl[i]._record.end = 1; // �澯�ָ�
                saveAlarmRecord(i, NULL);    // ���澯�ָ�д��E2PROM
            }
        }
        m_pWCtrl[i]._flag = i;
    }
#endif

	for(u8 moduleIndex = 0; moduleIndex < MAX_MODULES; moduleIndex++)
	{
        if(switchModule.moduleConfig[moduleIndex].authorized && switchModule.moduleStates[moduleIndex].onlineStatus) //  ������Ȩ
        {
            if(switchModule.moduleStates[moduleIndex].statusWord.bits.allOn == 0)
            {
                if((((u32)1 << moduleIndex) & switchModuleWarning.switchOff) == 0) {
                    u16 tmp                        = 0;
                    ((WarnStruct *)&tmp)->end      = 0;
                    ((WarnStruct *)&tmp)->devType  = DEV_SWITCH;
                    ((WarnStruct *)&tmp)->warnType = SWITCHOFF;
                    ((WarnStruct *)&tmp)->nb       = moduleIndex + 1;

                    addAlarm(moduleIndex, &tmp);        // д��ʵʱ�澯
                    saveAlarmRecord(moduleIndex, &tmp); // ���澯�ָ�д��E2PROM
                    switchModuleWarning.switchOff |= ((u32)1 << moduleIndex);
                }
            }
            else {
                if((((u32)1 << moduleIndex) & switchModuleWarning.switchOff) != 0) {
                    u16 tmp                        = 0;
                    ((WarnStruct *)&tmp)->end      = 0;
                    ((WarnStruct *)&tmp)->devType  = DEV_SWITCH;
                    ((WarnStruct *)&tmp)->warnType = SWITCHOFF;
                    ((WarnStruct *)&tmp)->nb       = moduleIndex + 1;
                    minusAlarm(moduleIndex, &tmp); // ȡ��ʵʱ�澯
                    ((WarnStruct *)&tmp)->end = 1;
                    saveAlarmRecord(moduleIndex, &tmp); // ���澯�ָ�д��E2PROM
                    switchModuleWarning.switchOff &= (~((u32)1 << moduleIndex));
                }
            }
        }
		// else
		// {
		// 	if((((u32)1 << moduleIndex) & switchModuleWarning.switchOff) != 0 && 
        //     (((u32)1 << moduleIndex) & switchModuleWarning.switchCommFailed) == 0) {
		// 		u16 tmp                        = 0;
		// 		((WarnStruct *)&tmp)->end      = 0;
		// 		((WarnStruct *)&tmp)->devType  = DEV_SWITCH;
		// 		((WarnStruct *)&tmp)->warnType = SWITCHOFF;
		// 		((WarnStruct *)&tmp)->nb       = moduleIndex + 1;
		// 		minusAlarm(moduleIndex, &tmp); // ȡ��ʵʱ�澯
		// 		((WarnStruct *)&tmp)->end = 1;
		// 		saveAlarmRecord(moduleIndex, &tmp); // ���澯�ָ�д��E2PROM
		// 		switchModuleWarning.switchOff &= (~((u32)1 << moduleIndex));
		// 	}
		// }

		if (switchModule.moduleStates[moduleIndex].statusWord.bits.alarmState) // ���ع���
		{
			if ((((u32)1 << moduleIndex) & switchModuleWarning.switchFault) == 0) {
				u16 tmp                        = 0;
				((WarnStruct *)&tmp)->end      = 0;
				((WarnStruct *)&tmp)->devType  = DEV_SWITCH;
				((WarnStruct *)&tmp)->warnType = SWTICH_FAULT;
				((WarnStruct *)&tmp)->nb       = moduleIndex + 1;

				addAlarm(moduleIndex, &tmp);        // д��ʵʱ�澯
				saveAlarmRecord(moduleIndex, &tmp); // ���澯�ָ�д��E2PROM
				switchModuleWarning.switchFault |= ((u32)1 << moduleIndex);
			}
		} else {
			if ((((u32)1 << moduleIndex) & switchModuleWarning.switchFault) != 0) {
				u16 tmp                        = 0;
				((WarnStruct *)&tmp)->end      = 0;
				((WarnStruct *)&tmp)->devType  = DEV_SWITCH;
				((WarnStruct *)&tmp)->warnType = SWTICH_FAULT;
				((WarnStruct *)&tmp)->nb       = moduleIndex + 1;
				minusAlarm(moduleIndex, &tmp); // ȡ��ʵʱ�澯
				((WarnStruct *)&tmp)->end = 1;
				saveAlarmRecord(moduleIndex, &tmp); // ���澯�ָ�д��E2PROM
				switchModuleWarning.switchFault &= (~((u32)1 << moduleIndex));
			}
		}

		if (switchModule.moduleStates[moduleIndex].isCommunicationFailed) // ����ͨ�Ź���
		{
			if ((((u32)1 << moduleIndex) & switchModuleWarning.switchCommFailed) == 0) {
				u16 tmp                        = 0;
				((WarnStruct *)&tmp)->end      = 0;
				((WarnStruct *)&tmp)->devType  = DEV_SWITCH;
				((WarnStruct *)&tmp)->warnType = SWITCH_COMM_FAULT;
				((WarnStruct *)&tmp)->nb       = moduleIndex + 1;

				addAlarm(moduleIndex, &tmp);        // д��ʵʱ�澯
				saveAlarmRecord(moduleIndex, &tmp); // ���澯�ָ�д��E2PROM
				switchModuleWarning.switchCommFailed |= ((u32)1 << moduleIndex);
			}
		} else {
			if ((((u32)1 << moduleIndex) & switchModuleWarning.switchCommFailed)!= 0) {
				u16 tmp                        = 0;
				((WarnStruct *)&tmp)->end      = 0;
				((WarnStruct *)&tmp)->devType  = DEV_SWITCH;
				((WarnStruct *)&tmp)->warnType = SWITCH_COMM_FAULT;
				((WarnStruct *)&tmp)->nb       = moduleIndex + 1;
				minusAlarm(moduleIndex, &tmp); // ȡ��ʵʱ�澯
				((WarnStruct *)&tmp)->end = 1;
				saveAlarmRecord(moduleIndex, &tmp); // ���澯�ָ�д��E2PROM
				switchModuleWarning.switchCommFailed &= (~((u32)1 << moduleIndex));
			}
		}

        if (switchModule.moduleStates[moduleIndex].alarmFlags.overcurrentAlarm) // ���ع����澯
        {
            if ((((u32)1 << moduleIndex) & switchModuleWarning.switchOverCurrent) == 0)
            {
                u16 tmp                        = 0;
                ((WarnStruct *)&tmp)->end      = 0;
                ((WarnStruct *)&tmp)->devType  = DEV_SWITCH;
                ((WarnStruct *)&tmp)->warnType = SWITCH_OVER_CURRENT;
                ((WarnStruct *)&tmp)->nb       = moduleIndex + 1;

                addAlarm(moduleIndex, &tmp);        // д��ʵʱ�澯
                saveAlarmRecord(moduleIndex, &tmp); // ���澯�ָ�д��E2PROM
                switchModuleWarning.switchOverCurrent |= ((u32)1 << moduleIndex);
            }
        }
        else
        {
            if ((((u32)1 << moduleIndex) & switchModuleWarning.switchOverCurrent) != 0)
            {
                u16 tmp                        = 0;
                ((WarnStruct *)&tmp)->end      = 0;
                ((WarnStruct *)&tmp)->devType  = DEV_SWITCH;
                ((WarnStruct *)&tmp)->warnType = SWITCH_OVER_CURRENT;
                ((WarnStruct *)&tmp)->nb       = moduleIndex + 1;
                minusAlarm(moduleIndex, &tmp); // ȡ��ʵʱ�澯
                ((WarnStruct *)&tmp)->end = 1;
                saveAlarmRecord(moduleIndex, &tmp); // ���澯�ָ�д��E2PROM
                switchModuleWarning.switchOverCurrent &= (~((u32)1 << moduleIndex));
            }
        }

        if (switchModule.moduleStates[moduleIndex].alarmFlags.overcurrentTrip) // ���������澯
        {
            if ((((u32)1 << moduleIndex) & switchModuleWarning.switchProtect) == 0)
            {
                u16 tmp                        = 0;
                ((WarnStruct *)&tmp)->end      = 0;
                ((WarnStruct *)&tmp)->devType  = DEV_SWITCH;
                ((WarnStruct *)&tmp)->warnType = SWITCH_PROTECT;
                ((WarnStruct *)&tmp)->nb       = moduleIndex + 1;

                addAlarm(moduleIndex, &tmp);        // д��ʵʱ�澯
                saveAlarmRecord(moduleIndex, &tmp); // ���澯�ָ�д��E2PROM
                switchModuleWarning.switchProtect |= ((u32)1 << moduleIndex);
            }
        }
        else
        {
            if ((((u32)1 << moduleIndex) & switchModuleWarning.switchProtect) != 0)
            {
                u16 tmp                        = 0;
                ((WarnStruct *)&tmp)->end      = 0;
                ((WarnStruct *)&tmp)->devType  = DEV_SWITCH;
                ((WarnStruct *)&tmp)->warnType = SWITCH_PROTECT;
                ((WarnStruct *)&tmp)->nb       = moduleIndex + 1;
                minusAlarm(moduleIndex, &tmp); // ȡ��ʵʱ�澯
                ((WarnStruct *)&tmp)->end = 1;
                saveAlarmRecord(moduleIndex, &tmp); // ���澯�ָ�д��E2PROM
                switchModuleWarning.switchProtect &= (~((u32)1 << moduleIndex));
            }
        }

        if(switchModule.moduleStates[moduleIndex].alarmFlags.shortFault) // ���ض�·�澯
        {
            if ((((u32)1 << moduleIndex) & switchModuleWarning.switchShortFault) == 0)
            {
                u16 tmp                        = 0;
                ((WarnStruct *)&tmp)->end      = 0;
                ((WarnStruct *)&tmp)->devType  = DEV_SWITCH;
                ((WarnStruct *)&tmp)->warnType = SWITCH_SHORT_FAULT;
                ((WarnStruct *)&tmp)->nb       = moduleIndex + 1;

                addAlarm(moduleIndex, &tmp);        // д��ʵʱ�澯
                saveAlarmRecord(moduleIndex, &tmp); // ���澯�ָ�д��E2PROM
                switchModuleWarning.switchShortFault |= ((u32)1 << moduleIndex);
            }
        }
        else
        {
            if ((((u32)1 << moduleIndex) & switchModuleWarning.switchShortFault) != 0)
            {
                u16 tmp                        = 0;
                ((WarnStruct *)&tmp)->end      = 0;
                ((WarnStruct *)&tmp)->devType  = DEV_SWITCH;
                ((WarnStruct *)&tmp)->warnType = SWITCH_SHORT_FAULT;
                ((WarnStruct *)&tmp)->nb       = moduleIndex + 1;
                minusAlarm(moduleIndex, &tmp); // ȡ��ʵʱ�澯
                ((WarnStruct *)&tmp)->end = 1;
                saveAlarmRecord(moduleIndex, &tmp); // ���澯�ָ�д��E2PROM
                switchModuleWarning.switchShortFault &= (~((u32)1 << moduleIndex));
            }
        }
	}

	// if(switchModule.isPowerOff)
	// {
	// 	if(sensorWarningFlag.sensor_AI1_PowerOff == 0)
	// 	{
	// 		u16 tmp                        = 0;
	// 		((WarnStruct *)&tmp)->end      = 0;
	// 		((WarnStruct *)&tmp)->devType  = SYS_INFO;
	// 		((WarnStruct *)&tmp)->warnType = POWEROFF;
	// 		((WarnStruct *)&tmp)->nb       = 0;

	// 		addAlarm(0, &tmp);        // д��ʵʱ�澯
	// 		saveAlarmRecord(0, &tmp); // ���澯�ָ�д��E2PROM
	// 		sensorWarningFlag.sensor_AI1_PowerOff = 1;
	// 	}
	// }
	// else
	// {
	// 	if(sensorWarningFlag.sensor_AI1_PowerOff == 1)
	// 	{
	// 		u16 tmp                        = 0;
	// 		((WarnStruct *)&tmp)->end      = 0;
	// 		((WarnStruct *)&tmp)->devType  = SYS_INFO;
	// 		((WarnStruct *)&tmp)->warnType = POWEROFF;
	// 		((WarnStruct *)&tmp)->nb       = 0;
	// 		minusAlarm(0, &tmp); // ȡ��ʵʱ�澯
	// 		((WarnStruct *)&tmp)->end = 1;
	// 		saveAlarmRecord(0, &tmp); // ���澯�ָ�д��E2PROM
	// 		sensorWarningFlag.sensor_AI1_PowerOff = 0;
	// 	}
	// }
    if(sensorWarning.sensor_AI1_PowerOff) // AI1������ͣ��
    {
        if (sensorWarningFlag.sensor_AI1_PowerOff == 0) {
            u16 tmp                        = 0;
            ((WarnStruct *)&tmp)->end      = 0;
            ((WarnStruct *)&tmp)->devType  = SYS_INFO;
            ((WarnStruct *)&tmp)->warnType = POWEROFF;
            ((WarnStruct *)&tmp)->nb       = 0;

            addAlarm(0, &tmp);        // д��ʵʱ�澯
            saveAlarmRecord(0, &tmp); // ���澯�ָ�д��E2PROM
            sensorWarningFlag.sensor_AI1_PowerOff = 1;
        }
    } else {
        if (sensorWarningFlag.sensor_AI1_PowerOff == 1) {
            u16 tmp                        = 0;
            ((WarnStruct *)&tmp)->end      = 0;
            ((WarnStruct *)&tmp)->devType  = SYS_INFO;
            ((WarnStruct *)&tmp)->warnType = POWEROFF;
            ((WarnStruct *)&tmp)->nb       = 0;

            minusAlarm(0, &tmp); // ȡ��ʵʱ�澯
            ((WarnStruct *)&tmp)->end = 1;
            saveAlarmRecord(0, &tmp); // ���澯�ָ�д��E2PROM
            sensorWarningFlag.sensor_AI1_PowerOff = 0;
        }
    }
    if(sensorWarning.sensor_AI1_Fault) // AI1����������
    {
        if (sensorWarningFlag.sensor_AI1_Fault == 0) {
            u16 tmp                        = 0;
            ((WarnStruct *)&tmp)->end      = 0;
            ((WarnStruct *)&tmp)->devType  = SYS_INFO;
            ((WarnStruct *)&tmp)->warnType = SENSOR_FAULT;
            ((WarnStruct *)&tmp)->nb       = 0;

            addAlarm(0, &tmp);        // д��ʵʱ�澯
            saveAlarmRecord(0, &tmp); // ���澯�ָ�д��E2PROM
            sensorWarningFlag.sensor_AI1_Fault = 1;
        }
    } else {
        if (sensorWarningFlag.sensor_AI1_Fault == 1) {
            u16 tmp                        = 0;
            ((WarnStruct *)&tmp)->end      = 0;
            ((WarnStruct *)&tmp)->devType  = SYS_INFO;
            ((WarnStruct *)&tmp)->warnType = SENSOR_FAULT;
            ((WarnStruct *)&tmp)->nb       = 0;

            minusAlarm(0, &tmp); // ȡ��ʵʱ�澯
            ((WarnStruct *)&tmp)->end = 1;
            saveAlarmRecord(0, &tmp); // ���澯�ָ�д��E2PROM
            sensorWarningFlag.sensor_AI1_Fault = 0;
        }
    }
#ifdef NO_SENSOR_WARNING
    if (sensorWarning.noSensor_AI1_Or_Fault) // AI1�޴������򴫸�������
    {
        if (sensorWarningFlag.noSensor_AI1_Or_Fault == 0) {
            u16 tmp                        = 0;
            ((WarnStruct *)&tmp)->end      = 0;
            ((WarnStruct *)&tmp)->devType  = SYS_INFO;
            ((WarnStruct *)&tmp)->warnType = NO_SENSOR_OR_FUALT;
            ((WarnStruct *)&tmp)->nb       = 0;

            addAlarm(0, &tmp);        // д��ʵʱ�澯
            saveAlarmRecord(0, &tmp); // ���澯�ָ�д��E2PROM
            sensorWarningFlag.noSensor_AI1_Or_Fault = 1;
        }
    } else {
        if (sensorWarningFlag.noSensor_AI1_Or_Fault == 1) {
            u16 tmp                        = 0;
            ((WarnStruct *)&tmp)->end      = 0;
            ((WarnStruct *)&tmp)->devType  = SYS_INFO;
            ((WarnStruct *)&tmp)->warnType = NO_SENSOR_OR_FUALT;
            ((WarnStruct *)&tmp)->nb       = 0;

            minusAlarm(0, &tmp); // ȡ��ʵʱ�澯
            ((WarnStruct *)&tmp)->end = 1;
            saveAlarmRecord(0, &tmp); // ���澯�ָ�д��E2PROM
            sensorWarningFlag.noSensor_AI1_Or_Fault = 0;
        }
    }
#endif
    if (sensorWarning.sensor_AI2_PowerOff) // AI2������ͣ��
    {
        if (sensorWarningFlag.sensor_AI2_PowerOff == 0) {
            u16 tmp                        = 0;
            ((WarnStruct *)&tmp)->end      = 0;
            ((WarnStruct *)&tmp)->devType  = SYS_INFO;
            ((WarnStruct *)&tmp)->warnType = OIL_1_POWEROFF;
            ((WarnStruct *)&tmp)->nb       = 0;

            addAlarm(0, &tmp);        // д��ʵʱ�澯
            saveAlarmRecord(0, &tmp); // ���澯�ָ�д��E2PROM
            sensorWarningFlag.sensor_AI2_PowerOff = 1;
        }
    } else {
        if (sensorWarningFlag.sensor_AI2_PowerOff == 1) {
            u16 tmp                        = 0;
            ((WarnStruct *)&tmp)->end      = 0;
            ((WarnStruct *)&tmp)->devType  = SYS_INFO;
            ((WarnStruct *)&tmp)->warnType = OIL_1_POWEROFF;
            ((WarnStruct *)&tmp)->nb       = 0;

            minusAlarm(0, &tmp); // ȡ��ʵʱ�澯
            ((WarnStruct *)&tmp)->end = 1;
            saveAlarmRecord(0, &tmp); // ���澯�ָ�д��E2PROM
            sensorWarningFlag.sensor_AI2_PowerOff = 0;
        }
    }
    if (sensorWarning.sensor_AI2_Fault) // AI2����������
    {
        if (sensorWarningFlag.sensor_AI2_Fault == 0) {
            u16 tmp                        = 0;
            ((WarnStruct *)&tmp)->end      = 0;
            ((WarnStruct *)&tmp)->devType  = SYS_INFO;
            ((WarnStruct *)&tmp)->warnType = OIL_1_FAULT;
            ((WarnStruct *)&tmp)->nb       = 0;

            addAlarm(0, &tmp);        // д��ʵʱ�澯
            saveAlarmRecord(0, &tmp); // ���澯�ָ�д��E2PROM
            sensorWarningFlag.sensor_AI2_Fault = 1;
        }
    } else {
        if (sensorWarningFlag.sensor_AI2_Fault == 1) {
            u16 tmp                        = 0;
            ((WarnStruct *)&tmp)->end      = 0;
            ((WarnStruct *)&tmp)->devType  = SYS_INFO;
            ((WarnStruct *)&tmp)->warnType = OIL_1_FAULT;
            ((WarnStruct *)&tmp)->nb       = 0;

            minusAlarm(0, &tmp); // ȡ��ʵʱ�澯
            ((WarnStruct *)&tmp)->end = 1;
            saveAlarmRecord(0, &tmp); // ���澯�ָ�д��E2PROM
            sensorWarningFlag.sensor_AI2_Fault = 0;
        }
    }
#ifdef NO_SENSOR_WARNING
    if (sensorWarning.noSensor_AI2_Or_Fault) // AI2�޴������򴫸�������
    {
        if (sensorWarningFlag.noSensor_AI2_Or_Fault == 0) {
            u16 tmp                        = 0;
            ((WarnStruct *)&tmp)->end      = 0;
            ((WarnStruct *)&tmp)->devType  = SYS_INFO;
            ((WarnStruct *)&tmp)->warnType = NO_OIL_1_OR_FAULT;
            ((WarnStruct *)&tmp)->nb       = 0;

            addAlarm(0, &tmp);        // д��ʵʱ�澯
            saveAlarmRecord(0, &tmp); // ���澯�ָ�д��E2PROM
            sensorWarningFlag.noSensor_AI2_Or_Fault = 1;
        }
    } else {
        if (sensorWarningFlag.noSensor_AI2_Or_Fault == 1) {
            u16 tmp                        = 0;
            ((WarnStruct *)&tmp)->end      = 0;
            ((WarnStruct *)&tmp)->devType  = SYS_INFO;
            ((WarnStruct *)&tmp)->warnType = NO_OIL_1_OR_FAULT;
            ((WarnStruct *)&tmp)->nb       = 0;

            minusAlarm(0, &tmp); // ȡ��ʵʱ�澯
            ((WarnStruct *)&tmp)->end = 1;
            saveAlarmRecord(0, &tmp); // ���澯�ָ�д��E2PROM
            sensorWarningFlag.noSensor_AI2_Or_Fault = 0;
        }
    }
#endif
    if (sensorWarning.sensor_AI3_PowerOff) // AI3������ͣ��
    {
        if (sensorWarningFlag.sensor_AI3_PowerOff == 0) {
            u16 tmp                        = 0;
            ((WarnStruct *)&tmp)->end      = 0;
            ((WarnStruct *)&tmp)->devType  = SYS_INFO;
            ((WarnStruct *)&tmp)->warnType = OIL_1_POWEROFF;
            ((WarnStruct *)&tmp)->nb       = 0;

            addAlarm(0, &tmp);        // д��ʵʱ�澯
            saveAlarmRecord(0, &tmp); // ���澯�ָ�д��E2PROM
            sensorWarningFlag.sensor_AI3_PowerOff = 1;
        }
    } else {
        if (sensorWarningFlag.sensor_AI3_PowerOff == 1) {
            u16 tmp                        = 0;
            ((WarnStruct *)&tmp)->end      = 0;
            ((WarnStruct *)&tmp)->devType  = SYS_INFO;
            ((WarnStruct *)&tmp)->warnType = OIL_1_POWEROFF;
            ((WarnStruct *)&tmp)->nb       = 0;

            minusAlarm(0, &tmp); // ȡ��ʵʱ�澯
            ((WarnStruct *)&tmp)->end = 1;
            saveAlarmRecord(0, &tmp); // ���澯�ָ�д��E2PROM
            sensorWarningFlag.sensor_AI3_PowerOff = 0;
        }
    }
    if (sensorWarning.sensor_AI3_Fault) // AI3����������
    {
        if (sensorWarningFlag.sensor_AI3_Fault == 0) {
            u16 tmp                        = 0;
            ((WarnStruct *)&tmp)->end      = 0;
            ((WarnStruct *)&tmp)->devType  = SYS_INFO;
            ((WarnStruct *)&tmp)->warnType = OIL_2_FAULT;
            ((WarnStruct *)&tmp)->nb       = 0;

            addAlarm(0, &tmp);        // д��ʵʱ�澯
            saveAlarmRecord(0, &tmp); // ���澯�ָ�д��E2PROM
            sensorWarningFlag.sensor_AI3_Fault = 1;
        }
    } else {
        if (sensorWarningFlag.sensor_AI3_Fault == 1) {
            u16 tmp                        = 0;
            ((WarnStruct *)&tmp)->end      = 0;
            ((WarnStruct *)&tmp)->devType  = SYS_INFO;
            ((WarnStruct *)&tmp)->warnType = OIL_2_FAULT;
            ((WarnStruct *)&tmp)->nb       = 0;

            minusAlarm(0, &tmp); // ȡ��ʵʱ�澯
            ((WarnStruct *)&tmp)->end = 1;
            saveAlarmRecord(0, &tmp); // ���澯�ָ�д��E2PROM
            sensorWarningFlag.sensor_AI3_Fault = 0;
        }
    }
#ifdef NO_SENSOR_WARNING
    if (sensorWarning.noSensor_AI3_Or_Fault) // AI3�޴������򴫸�������
    {
        if (sensorWarningFlag.noSensor_AI3_Or_Fault == 0) {
            u16 tmp                        = 0;
            ((WarnStruct *)&tmp)->end      = 0;
            ((WarnStruct *)&tmp)->devType  = SYS_INFO;
            ((WarnStruct *)&tmp)->warnType = NO_OIL_2_OR_FAULT;
            ((WarnStruct *)&tmp)->nb       = 0;

            addAlarm(0, &tmp);        // д��ʵʱ�澯
            saveAlarmRecord(0, &tmp); // ���澯�ָ�д��E2PROM
            sensorWarningFlag.noSensor_AI3_Or_Fault = 1;
        }
    } else {
        if (sensorWarningFlag.noSensor_AI3_Or_Fault == 1) {
            u16 tmp                        = 0;
            ((WarnStruct *)&tmp)->end      = 0;
            ((WarnStruct *)&tmp)->devType  = SYS_INFO;
            ((WarnStruct *)&tmp)->warnType = NO_OIL_2_OR_FAULT;
            ((WarnStruct *)&tmp)->nb       = 0;

            minusAlarm(0, &tmp); // ȡ��ʵʱ�澯
            ((WarnStruct *)&tmp)->end = 1;
            saveAlarmRecord(0, &tmp); // ���澯�ָ�д��E2PROM
            sensorWarningFlag.noSensor_AI3_Or_Fault = 0;
        }
    }
#endif
#ifdef __MODULE__
    for (u8 i = 0; i < (*m_pmodulemange->ppMInfo)->MoudleMaxCount; i++) // ģ���?
    {
        if (getModuleCommFault(i)) // ͨ�Ź���
        {
            if ((((u32)1 << i) & m_modulecommfault) == 0) {
                u16 tmp                        = 0;
                ((WarnStruct *)&tmp)->end      = 0;
                ((WarnStruct *)&tmp)->devType  = DEV_SMR;
                ((WarnStruct *)&tmp)->warnType = SMR_COM_BK;
                ((WarnStruct *)&tmp)->nb       = i + 1;

                addAlarm(i, &tmp);        // д��ʵʱ�澯
                saveAlarmRecord(i, &tmp); // ���澯�ָ�д��E2PROM
                m_modulecommfault |= ((u32)1 << i);
            }
        } else {
            if ((((u32)1 << i) & m_modulecommfault) != 0) {
                u16 tmp                        = 0;
                ((WarnStruct *)&tmp)->end      = 0;
                ((WarnStruct *)&tmp)->devType  = DEV_SMR;
                ((WarnStruct *)&tmp)->warnType = SMR_COM_BK;
                ((WarnStruct *)&tmp)->nb       = i + 1;
                minusAlarm(i, &tmp); // ȡ��ʵʱ�澯
                ((WarnStruct *)&tmp)->end = 1;
                saveAlarmRecord(i, &tmp); // ���澯�ָ�д��E2PROM
                m_modulecommfault &= (~((u32)1 << i));
            }
        }

        if (getModuleFault(i)) // ģ�����?
        {
            if ((((u32)1 << i) & m_modulefault) == 0) {
                u16 tmp                        = 0;
                ((WarnStruct *)&tmp)->end      = 0;
                ((WarnStruct *)&tmp)->devType  = DEV_SMR;
                ((WarnStruct *)&tmp)->warnType = SMR_FAULT;
                ((WarnStruct *)&tmp)->nb       = i + 1;

                addAlarm(i, &tmp);        // д��ʵʱ�澯
                saveAlarmRecord(i, &tmp); // ���澯�ָ�д��E2PROM
                m_modulefault |= ((u32)1 << i);
            }
        } else {
            if ((((u32)1 << i) & m_modulefault) != 0) {
                u16 tmp                        = 0;
                ((WarnStruct *)&tmp)->end      = 0;
                ((WarnStruct *)&tmp)->devType  = DEV_SMR;
                ((WarnStruct *)&tmp)->warnType = SMR_FAULT;
                ((WarnStruct *)&tmp)->nb       = i + 1;
                minusAlarm(i, &tmp); // ȡ��ʵʱ�澯
                ((WarnStruct *)&tmp)->end = 1;
                saveAlarmRecord(i, &tmp); // ���澯�ָ�д��E2PROM
                m_modulefault &= (~((u32)1 << i));
            }
        }
    }
#endif
    u8 tmpInputAlarm[3][2] = {{DEV_DC, BATT_FUS}, {DEV_DC, LOAD_FUS}, {DEV_SYS, DOOR}};
    // for (u8 i = 0; i < 3; i++) // DI����澯
    // {
    //     if(i != 2)
    //     {
    //         continue;
    //     }
    //     if (getInputAlarm(i, 1)) {
    //         if ((((u16)1 << i) & m_inputalarm) == 0) {
    //             u16 tmp                        = 0;
    //             ((WarnStruct *)&tmp)->end      = 0;
    //             ((WarnStruct *)&tmp)->devType  = tmpInputAlarm[i][0];
    //             ((WarnStruct *)&tmp)->warnType = tmpInputAlarm[i][1];
    //             ((WarnStruct *)&tmp)->nb       = 0;

    //             addAlarm(i, &tmp);        // д��ʵʱ�澯
    //             saveAlarmRecord(i, &tmp); // ���澯�ָ�д��E2PROM
    //             m_inputalarm |= ((u16)1 << i);
    //         }
    //     } else {
    //         if ((((u16)1 << i) & m_inputalarm) != 0) {
    //             u16 tmp                        = 0;
    //             ((WarnStruct *)&tmp)->end      = 0;
    //             ((WarnStruct *)&tmp)->devType  = tmpInputAlarm[i][0];
    //             ((WarnStruct *)&tmp)->warnType = tmpInputAlarm[i][1];
    //             ((WarnStruct *)&tmp)->nb       = 0;

    //             minusAlarm(i, &tmp); // д��ʵʱ�澯
    //             ((WarnStruct *)&tmp)->end = 1;
    //             saveAlarmRecord(i, &tmp); // ���澯�ָ�д��E2PROM
    //             m_inputalarm &= (~((u16)1 << i));
    //         }
    //     }
    // }

    // for (u8 i = 0; i < 7; i++) // DO�����?
    // {
    //     if (getOutputCtrl(i)) {
    //         if ((((u16)1 << i) & m_outputctrl) == 0) {
    //             u16 tmp = 0;
    //             u8 tmp2;
    //             tmp2 = LOAD_DOWN;
    //             if (i == 0) tmp2 = BATT_DOWN;
    //             ((WarnStruct *)&tmp)->end      = 0;
    //             ((WarnStruct *)&tmp)->devType  = DEV_DC;
    //             ((WarnStruct *)&tmp)->warnType = tmp2;
    //             ((WarnStruct *)&tmp)->nb       = i;
    //             if (i > 0)
    //                 ((WarnStruct *)&tmp)->inputType = 2;

    //             addAlarm(i, &tmp);        // д��ʵʱ�澯
    //             saveAlarmRecord(i, &tmp); // ���澯�ָ�д��E2PROM
    //             m_outputctrl |= ((u16)1 << i);
    //         }
    //     } else {
    //         if ((((u16)1 << i) & m_outputctrl) != 0) {
    //             u16 tmp = 0;
    //             u8 tmp2;
    //             tmp2 = LOAD_DOWN;
    //             if (i == 0) tmp2 = BATT_DOWN;
    //             ((WarnStruct *)&tmp)->end      = 0;
    //             ((WarnStruct *)&tmp)->devType  = DEV_DC;
    //             ((WarnStruct *)&tmp)->warnType = tmp2;
    //             ((WarnStruct *)&tmp)->nb       = i;
    //             if (i > 0)
    //                 ((WarnStruct *)&tmp)->inputType = 2;

    //             minusAlarm(i, &tmp); // д��ʵʱ�澯
    //             ((WarnStruct *)&tmp)->end = 1;
    //             saveAlarmRecord(i, &tmp); // ���澯�ָ�д��E2PROM
    //             m_outputctrl &= (~((u16)1 << i));
    //         }
    //     }
    // }

    if ((m_outputctrl != outputctrl) || (m_inputalarm != inputalarm) ||
        (m_modulefault != modulefault) || (m_modulecommfault != modulecommfault) ||
        (*m_pwflag != wflag) ||
        switchModuleWarning.switchOff != switchOff ||
		switchModuleWarning.switchCommFailed != switchCommFail ||
		switchModuleWarning.switchFault != switchFault || 
        switchModuleWarning.switchOverCurrent != switchOverCurrent ||
        switchModuleWarning.switchProtect != switchProtect ||
        powerOff != sensorWarningFlag.sensor_AI1_PowerOff ||
        sensorFault != sensorWarningFlag.sensor_AI1_Fault ||
        noSensorOrFault != sensorWarningFlag.noSensor_AI1_Or_Fault ||
        oil_1_PowerOff != sensorWarningFlag.sensor_AI2_PowerOff ||
        oil_1_SensorFault != sensorWarningFlag.sensor_AI2_Fault ||
        oil_1_NoSensorOrFault != sensorWarningFlag.noSensor_AI2_Or_Fault ||
        oil_2_PowerOff != sensorWarningFlag.sensor_AI3_PowerOff ||
        oil_2_SensorFault != sensorWarningFlag.sensor_AI3_Fault ||
        oil_2_NoSensorOrFault != sensorWarningFlag.noSensor_AI3_Or_Fault) {
        outputctrl      = m_outputctrl;
        inputalarm      = m_inputalarm;
        modulefault     = m_modulefault;
        modulecommfault = m_modulecommfault;
        wflag           = *m_pwflag;

		powerOff = sensorWarningFlag.sensor_AI1_PowerOff;
        sensorFault = sensorWarningFlag.sensor_AI1_Fault;
        noSensorOrFault = sensorWarningFlag.noSensor_AI1_Or_Fault;
        oil_1_PowerOff = sensorWarningFlag.sensor_AI2_PowerOff;
        oil_1_SensorFault = sensorWarningFlag.sensor_AI2_Fault;
        oil_1_NoSensorOrFault = sensorWarningFlag.noSensor_AI2_Or_Fault;
        oil_2_PowerOff = sensorWarningFlag.sensor_AI3_PowerOff;
        oil_2_SensorFault = sensorWarningFlag.sensor_AI3_Fault;
        oil_2_NoSensorOrFault = sensorWarningFlag.noSensor_AI3_Or_Fault;

        switchOff = switchModuleWarning.switchOff;
		switchCommFail = switchModuleWarning.switchCommFailed;
		switchFault = switchModuleWarning.switchFault;
        switchOverCurrent = switchModuleWarning.switchOverCurrent;
        switchProtect = switchModuleWarning.switchProtect;
        switchShortFault = switchModuleWarning.switchShortFault;

        alram_led_bee_flag = 1;
    }

    if ((m_outputctrl == 0) && (m_inputalarm == 0) &&
        (m_modulefault == 0) && (m_modulecommfault == 0) &&
        (*m_pwflag == 0) && (sensorWarningFlag.sensor_AI1_PowerOff == 0) && 
        (switchModuleWarning.switchOff == 0) &&
		(switchModuleWarning.switchCommFailed == 0) &&
		(switchModuleWarning.switchFault == 0) &&
        (switchModuleWarning.switchOverCurrent == 0) &&
        (switchModuleWarning.switchProtect == 0) &&
        (switchModuleWarning.switchShortFault == 0) &&
        (sensorWarningFlag.sensor_AI1_Fault == 0) && 
        (sensorWarningFlag.noSensor_AI1_Or_Fault == 0) &&
        (sensorWarningFlag.sensor_AI2_PowerOff == 0) && 
        (sensorWarningFlag.sensor_AI2_Fault == 0) &&
        (sensorWarningFlag.noSensor_AI2_Or_Fault == 0) &&
        (sensorWarningFlag.sensor_AI3_PowerOff == 0) &&
        (sensorWarningFlag.sensor_AI3_Fault == 0) &&
        (sensorWarningFlag.noSensor_AI3_Or_Fault == 0)) {
        alram_led_bee_flag = 0;
        pgh5270->m_io.set(WARN_LED, LED_OFF);
    } else {
        pgh5270->m_io.setOnOff(WARN_LED);
    }

    if (((*(m_pmodulemange->ppsysPara))->gbeeEnable == 1) && (alram_led_bee_flag == 1)) {

        pgh5270->m_io.setOnOff(BEE);

    } else {

        pgh5270->m_io.set(BEE, BEE_OFF);
    }
}

void AlarmAndRecord::addAlarm(u8 n, u16 *palraminfo)
{

    if (palraminfo == NULL)
        m_palramtable[m_tableLen[0]++] = *(u16 *)&m_pWCtrl[n]._record;
    else
        m_palramtable[m_tableLen[0]++] = *palraminfo;
    if (m_tableLen[0] == 100) m_tableLen[0] = 0;
    if (m_tableLen[2] < 100) m_tableLen[2]++;
    m_tableLen[1] = m_tableLen[2];
}

void AlarmAndRecord::minusAlarm(u8 n, u16 *palraminfo)
{
    u8 i;

    for (i = 0; i < m_tableLen[0]; i++) {

        if (palraminfo == NULL) {
            if (m_palramtable[i] == *(u16 *)&m_pWCtrl[n]._record) {
                break;
            }
        } else {
            if (m_palramtable[i] == *palraminfo) {
                break;
            }
        }
    }

    if (i == m_tableLen[0]) return; // �޸澯������

    for (; i < m_tableLen[0]; i++) {
        m_palramtable[i] = m_palramtable[i + 1];
    }

    m_tableLen[0]--;
    m_tableLen[2]--;
    m_tableLen[1] = m_tableLen[2];
    //*pgetctrl=m_tableLen;
}

void AlarmAndRecord::saveAlarmRecord(u8 n, u16 *palraminfo)
{
    u8 utmp[8];

    *(uTIME *)utmp = gTimer; // ȡ��ʱ��

    if (palraminfo == NULL)
        *((WarnStruct *)&utmp[6]) = m_pWCtrl[n]._record; // д�������?
    else {
        *((WarnStruct *)&utmp[6]) = *((WarnStruct *)palraminfo);
    }

    m_pRecord->savedata(utmp);
}
