#ifndef __ALARM_H
#define __ALARM_H

#include "commondata.h"
#include "Record.h"

class AlarmAndRecord
{

public:
    AlarmAndRecord();

    ~AlarmAndRecord();

    void Init(ModuleManage &rgmodulemange);

    void OnTick();

    // ModuleManage *m_pgmodulemange;
    void addAlarm(u8 n, u16 *palraminfo);
    void minusAlarm(u8 n, u16 *palraminfo);
    void saveAlarmRecord(u8 n, u16 *palraminfo);

    ModuleManage *m_pmodulemange;

    WarnCtrl *m_pWCtrl;

    u32 *m_pwflag;
    u32 m_modulefault;
    u32 m_modulecommfault;
    u16 *m_palramtable;
    u16 m_inputalarm;
    u16 m_outputctrl;
    // u8 *pgetctrl;

    record *m_pRecord;
    u8 m_tableLen[3];
    u8 m_ctrlenth;
};

#endif
