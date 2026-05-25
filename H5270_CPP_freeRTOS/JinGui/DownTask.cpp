#include "JinGui.h"
#include "common.h"
extern Timer CurrTime;

void GetCurrentTime(void)
{
	// 获取当前时间
	RTC_Get();
	CurrTime.year = gTimer.year;
	CurrTime.month = gTimer.mon;
	CurrTime.day = gTimer.day;
	CurrTime.hour = gTimer.hour;
	CurrTime.minute = gTimer.min;
}

void TenantInfoStatistic()
{
	TenantStats tmpTenantStats[MAX_TENANTS] = {0};
    memcpy(switchModule.tenantStats, tmpTenantStats, sizeof(TenantStats) * MAX_TENANTS);
    for(u8 moduleIndex = 0; moduleIndex < MAX_SLOT_NUM; moduleIndex++)
    {
        if(switchModule.moduleStates[moduleIndex].onlineStatus == OFFLINE)
            continue;
        
        u8 user = switchModule.moduleConfig[moduleIndex].branchUser;
        switch (user)  // 根据用户类型进行处理
        {
            case MOBILE_5G:
            case MOBILE_2G:
            case MOBILE_3G:
            case MOBILE_4G:
            case MOBILE_MICROWAVE:
            case MOBILE_TRANSMISSION:
            case MOBILE_PRIVATE_NETWORK:
            case MOBILE_OTHER:
                switchModule.tenantStats[TENANT_CMCC].currentSum += switchModule.moduleStates[moduleIndex].current;
                switchModule.tenantStats[TENANT_CMCC].energySum += switchModule.moduleStates[moduleIndex].energyOut;
                switchModule.tenantStats[TENANT_CMCC].power += switchModule.moduleStates[moduleIndex].power; // 更新功率
                switchModule.tenantStats[TENANT_CMCC].percentage = (u16)(switchModule.tenantStats[TENANT_CMCC].energySum * 1000 / switchModule.sysTotalEnergyOut);
				switchModule.tenantStats[TENANT_CMCC].switchStatus &= (u8)switchModule.moduleStates[moduleIndex].statusWord.bits.allOn; // 合并开关状态
                break;
            case UNION_5G:
            case UNION_2G:
            case UNION_3G:
            case UNION_4G:
            case UNION_MICROWAVE:
            case UNION_TRANSMISSION:
            case UNION_PRIVATE_NETWORK:
            case UNION_OTHER:
                switchModule.tenantStats[TENANT_CUCC].currentSum += switchModule.moduleStates[moduleIndex].current;
                switchModule.tenantStats[TENANT_CUCC].energySum += switchModule.moduleStates[moduleIndex].energyOut;
                switchModule.tenantStats[TENANT_CUCC].power += switchModule.moduleStates[moduleIndex].power; // 更新功率
                switchModule.tenantStats[TENANT_CUCC].percentage = (u16)(switchModule.tenantStats[TENANT_CUCC].energySum * 1000 / switchModule.sysTotalEnergyOut);
				switchModule.tenantStats[TENANT_CUCC].switchStatus &= (u8)switchModule.moduleStates[moduleIndex].statusWord.bits.allOn; // 合并开关状态
                break;
            case TELECOM_5G:
            case TELECOM_2G:
            case TELECOM_3G:
            case TELECOM_4G:
            case TELECOM_MICROWAVE:
            case TELECOM_TRANSMISSION:
            case TELECOM_PRIVATE_NETWORK:
            case TELECOM_OTHER:
                switchModule.tenantStats[TENANT_CTCC].currentSum += switchModule.moduleStates[moduleIndex].current;
                switchModule.tenantStats[TENANT_CTCC].energySum += switchModule.moduleStates[moduleIndex].energyOut;
                switchModule.tenantStats[TENANT_CTCC].power += switchModule.moduleStates[moduleIndex].power; // 更新功率
                switchModule.tenantStats[TENANT_CTCC].percentage = (u16)(switchModule.tenantStats[TENANT_CTCC].energySum * 1000 / switchModule.sysTotalEnergyOut);
				switchModule.tenantStats[TENANT_CTCC].switchStatus &= (u8)switchModule.moduleStates[moduleIndex].statusWord.bits.allOn; // 合并开关状态
                break;
            case BROADCAST_5G:
            case BROADCAST_2G:
            case BROADCAST_3G:
            case BROADCAST_4G:
            case BROADCAST_MICROWAVE:
            case BROADCAST_TRANSMISSION:
            case BROADCAST_PRIVATE_NETWORK:
            case BROADCAST_OTHER:
                switchModule.tenantStats[TENANT_GDTV].currentSum += switchModule.moduleStates[moduleIndex].current;
                switchModule.tenantStats[TENANT_GDTV].energySum += switchModule.moduleStates[moduleIndex].energyOut;
                switchModule.tenantStats[TENANT_GDTV].power += switchModule.moduleStates[moduleIndex].power; // 更新功率
                switchModule.tenantStats[TENANT_GDTV].percentage = (u16)(switchModule.tenantStats[TENANT_GDTV].energySum * 1000 / switchModule.sysTotalEnergyOut);
				switchModule.tenantStats[TENANT_GDTV].switchStatus &=  (u8)switchModule.moduleStates[moduleIndex].statusWord.bits.allOn; // 合并开关状态
                break;
            case FSU:
                switchModule.tenantStats[TENANT_TOWER].currentSum += switchModule.moduleStates[moduleIndex].current;
                switchModule.tenantStats[TENANT_TOWER].energySum += switchModule.moduleStates[moduleIndex].energyOut;
                switchModule.tenantStats[TENANT_TOWER].power += switchModule.moduleStates[moduleIndex].power; // 更新功率
                switchModule.tenantStats[TENANT_TOWER].percentage = (u16)(switchModule.tenantStats[TENANT_TOWER].energySum * 1000 / switchModule.sysTotalEnergyOut);
				switchModule.tenantStats[TENANT_TOWER].switchStatus &= (u8)switchModule.moduleStates[moduleIndex].statusWord.bits.allOn; // 合并开关状态
                break;
            case PHOTOVOLTAIC:
                switchModule.tenantStats[TENANT_PHOTOVOLTAIC].currentSum += switchModule.moduleStates[moduleIndex].current;
                switchModule.tenantStats[TENANT_PHOTOVOLTAIC].energySum += switchModule.moduleStates[moduleIndex].energyOut;
                switchModule.tenantStats[TENANT_PHOTOVOLTAIC].power += switchModule.moduleStates[moduleIndex].power; // 更新功率
                switchModule.tenantStats[TENANT_PHOTOVOLTAIC].percentage = (u16)(switchModule.tenantStats[TENANT_PHOTOVOLTAIC].energySum * 1000 / switchModule.sysTotalEnergyOut);
				switchModule.tenantStats[TENANT_PHOTOVOLTAIC].switchStatus &= (u8)switchModule.moduleStates[moduleIndex].statusWord.bits.allOn; // 合并开关状态
                break;
            default:
                if (user == NO_NETWORK || user == CUSTOM) {
                    break; // 不处理无网络或自定义用户
                }
                switchModule.tenantStats[TENANT_INDUSTRY].currentSum += switchModule.moduleStates[moduleIndex].current;
                switchModule.tenantStats[TENANT_INDUSTRY].energySum += switchModule.moduleStates[moduleIndex].energyOut;
                switchModule.tenantStats[TENANT_INDUSTRY].power += switchModule.moduleStates[moduleIndex].power; // 更新功率
                switchModule.tenantStats[TENANT_INDUSTRY].percentage = (u16)(switchModule.tenantStats[TENANT_INDUSTRY].energySum * 1000 / switchModule.sysTotalEnergyOut);
				switchModule.tenantStats[TENANT_INDUSTRY].switchStatus &= (u8)switchModule.moduleStates[moduleIndex].statusWord.bits.allOn; // 合并开关状态
                break; // 其他用户类型不处理
        }
    }
}

void PowerSourceStatistic()
{
    PowerSourceFlags& flags = switchModule.powerSourceFlags; // 引用方便访问
    if (switchModule.isPowerOff == 1) {
        flags.bits.mains = 0; // 市电断开
    } else {
        flags.bits.mains = 1; // 市电连接
    }

    // 油机传感器接入
    if (sensorWarning.sensor_AI2_Fault != 1 && sensorWarning.sensor_AI3_Fault != 1
        && sensorWarning.noSensor_AI2_Or_Fault != 1 && sensorWarning.noSensor_AI3_Or_Fault != 1) {
        if (sensorWarning.sensor_AI2_PowerOff == 1 && sensorWarning.sensor_AI3_PowerOff == 1) {
            flags.bits.acGenerator = 0; // 交流油机断开
        } else {
            flags.bits.acGenerator = 1; // 交流油机连接
        }
    }    
    
    if (flags.bits.battery == 1) {
        switchModule.powerSource = POWER_SOURCE_BATTERY; // 电池供电
    } else if (flags.bits.mains == 1) {
        switchModule.powerSource = POWER_SOURCE_MAINS; // 市电
    } else if (flags.bits.acGenerator == 1) {
        switchModule.powerSource = POWER_SOURCE_AC_GENERATOR; // 交流油机
    } else {
        switchModule.powerSource = POWER_SOURCE_DC_GENERATOR; // 默认直流发电
    }
}

void DownCtrl_Task(void * pvParameters)
{
    updateHistoryIndexMapping(switchModule.systemHistory);
	TickType_t firstTick = xTaskGetTickCount();
	while(1)
	{
		GetCurrentTime(); // 获取当前时间
		TickType_t currenTick = xTaskGetTickCount();
		if(switchModule.powerOffEnabled == 1 && currenTick - firstTick >= pdMS_TO_TICKS(3000)) {
            TenantInfoStatistic(); // 统计租户信息
            PowerSourceStatistic();
			DownElectricty();			
		}
	    vTaskDelay(pdMS_TO_TICKS(1000));		 
	}		
}
