#include "common.h"

// 映射数组，用于存储历史记录的索引
u8 historyIndexMapping[HIS_RECORD_NUM] = {0};
u8 historyValidDataNum = 0; // 历史记录数量

// 初始化映射数组
void initHistoryIndexMapping() {
    for (u8 i = 0; i < HIS_RECORD_NUM; i++) {
        historyIndexMapping[i] = i;
    }
}

// 更新映射数组，基于年月日找到最新的数据
void updateHistoryIndexMapping(SystemHistory* systemHistoryArray) {
    u8 latestIndex = 0;
    u8 historyDataNum = 0;
    
    // 第一步：找到第一个有效记录的索引作为初始值
    for (u8 i = 0; i < HIS_RECORD_NUM; i++) {
        if (systemHistoryArray[i].UpdateTimeYear != 0 && systemHistoryArray[i].UpdateTimeYear != 0xFFFF) {
            latestIndex = i;
            break;
        }
    }

    // 第二步：遍历比较
    for (u8 i = 0; i < HIS_RECORD_NUM; i++) {
        if (systemHistoryArray[i].UpdateTimeYear == 0 || systemHistoryArray[i].UpdateTimeYear == 0xFFFF) {
            continue;
        }
        historyDataNum++;

        // 修正后的时间比较逻辑（严格按年月日顺序）
        if (systemHistoryArray[i].UpdateTimeYear > systemHistoryArray[latestIndex].UpdateTimeYear) {
            latestIndex = i;
        } 
        else if (systemHistoryArray[i].UpdateTimeYear == systemHistoryArray[latestIndex].UpdateTimeYear) {
            if (systemHistoryArray[i].UpdateTimeMonth > systemHistoryArray[latestIndex].UpdateTimeMonth) {
                latestIndex = i;
            } 
            else if (systemHistoryArray[i].UpdateTimeMonth == systemHistoryArray[latestIndex].UpdateTimeMonth) {
                if (systemHistoryArray[i].UpdateTimeDay > systemHistoryArray[latestIndex].UpdateTimeDay) {
                    latestIndex = i;
                }
                else if (systemHistoryArray[i].UpdateTimeDay == systemHistoryArray[latestIndex].UpdateTimeDay) {
                    if (systemHistoryArray[i].UpdateTimeHour > systemHistoryArray[latestIndex].UpdateTimeHour) {
                        latestIndex = i;
                    }
                    else if (systemHistoryArray[i].UpdateTimeHour == systemHistoryArray[latestIndex].UpdateTimeHour) {
                        if (systemHistoryArray[i].UpdateTimeMinute > systemHistoryArray[latestIndex].UpdateTimeMinute) {
                            latestIndex = i;
                        }
                        // 移除对秒的比较（除非确保年月日相同时才比较秒）
                        else if (systemHistoryArray[i].UpdateTimeMinute == systemHistoryArray[latestIndex].UpdateTimeMinute) {
                            if (systemHistoryArray[i].UpdateTimeSecond > systemHistoryArray[latestIndex].UpdateTimeSecond) {
                                latestIndex = i;
                            }
                        }
                    }
                }
            }
        }
    }

    // 更新映射数组（保持原逻辑）
    for (u8 i = HIS_RECORD_NUM - 1; i > 0; i--) {
        historyIndexMapping[i] = historyIndexMapping[i - 1];
    }
    historyIndexMapping[0] = latestIndex;
    historyValidDataNum = historyDataNum;
}

// u8 test = 0; // 测试标志位
u8 historyArrayIndex = 0;
void HistoryRecord(void)
{
    if (gTimer.hour == 0 && gTimer.min == 0) {
        // test = 0; // 重置测试标志位
        // 每天零点保存历史数据
        SystemHistory systemHistory = {0};
        systemHistory.UpdateTimeYear = gTimer.year;
        systemHistory.UpdateTimeMonth = gTimer.mon;
        systemHistory.UpdateTimeDay = gTimer.day;
        systemHistory.UpdateTimeHour = gTimer.hour;
        systemHistory.UpdateTimeMinute = gTimer.min;
        systemHistory.UpdateTimeSecond = gTimer.sec;
        systemHistory.systemVoltage = switchModule.systemVoltage; // 系统总电压
        systemHistory.totalCurrent = switchModule.totalCurrent; // 系统总电流
        systemHistory.totalPower = switchModule.totalPower; // 系统总功率
        systemHistory.totalEnergyOut = switchModule.sysTotalEnergyOut; // 系统总输出电量
        systemHistory.onlineCount = switchModule.onlineCount; // 在线模块数量
        systemHistory.powerSource = switchModule.powerSource; // 电源类型
        
        systemHistory.onlineCount = switchModule.onlineCount; // 在线模块数量
        for (u8 i = 0; i < systemHistory.onlineCount; i++) {
            u8 slotAddr = switchModule.onlineIndexMap[i]; // 获取槽位号
            if (slotAddr < MAX_MODULES) {
                systemHistory.switchHistory[i].slotAddr = slotAddr; // 保存槽位号
                systemHistory.switchHistory[i].switchVoltage = switchModule.moduleStates[slotAddr - 1].voltage; // 分路电压
                systemHistory.switchHistory[i].switchCurrent = switchModule.moduleStates[slotAddr - 1].current; // 分路电流
                systemHistory.switchHistory[i].switchPower = switchModule.moduleStates[slotAddr - 1].power; // 分路功率
                systemHistory.switchHistory[i].switchEnergyOut = switchModule.moduleStates[slotAddr - 1].energyOut; // 分路电量
            }
        }
        // 保存用户历史记录
        for (u8 i = 0; i < MAX_TENANTS; i++) {
            systemHistory.userHistory[i].userName = i; // 用户名
            systemHistory.userHistory[i].userCurrent = switchModule.tenantStats[i].currentSum; // 用户电流
            systemHistory.userHistory[i].userPower = switchModule.tenantStats[i].power; // 用户功率
            systemHistory.userHistory[i].userEnergyOut = switchModule.tenantStats[i].energySum; // 用户输出电量
        }

        // 读取上一次写入的偏移
        u16 offset = 0;
        // pgh5270->readI2C(SWITCH_HISTORY__OFFSET, &offset, sizeof(offset));
        // 保存历史数据
        memcpy (&switchModule.systemHistory[historyArrayIndex], &systemHistory, sizeof(SystemHistory));
        offset = historyArrayIndex * sizeof(SystemHistory); // 计算新的偏移
        // 写入历史数据到I2C
        pgh5270->writeI2C(SWITCH_HISTORY_ADDRESS + offset, (u8 *)&switchModule.systemHistory[historyArrayIndex], sizeof(SystemHistory));
        // 更新偏移
        historyArrayIndex += 1;
        historyArrayIndex %= HIS_RECORD_NUM; // 确保索引不超过历史数据大小
        pgh5270->writeI2C(SWITCH_HISTORY__OFFSET, &historyArrayIndex, sizeof(historyArrayIndex));
        updateHistoryIndexMapping(switchModule.systemHistory);
   }
}
