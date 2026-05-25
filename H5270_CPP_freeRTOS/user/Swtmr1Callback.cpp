#include "GolabelPara.h"
#include "ProgramUpdate.h"

void Swtmr1_Callback(void *parameter)
{
    pMonitor->ChargeConversionAndSleepOnSec();
    downOnTick();
    programUpgrade.offlineCounter(); // 升级离线计时
}
