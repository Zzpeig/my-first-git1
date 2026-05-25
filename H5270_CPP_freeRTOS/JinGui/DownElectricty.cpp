#include "GolabelPara.h"
#include "JinGui.h"

Timer CurrTime = {55, 23, 1, 1, 2020}; // 当前时间

extern QueueHandle_t xQueue; // 队列句柄，用于发送控制指令

// 定义常量
#define VOLTAGE_THRESHOLD 100  // 停电电压阈值
#define MAX_RETRY_COUNT 3      // 最大重试次数
#define OVERCURRENT_DURATION 5000  // 过流持续时间阈值(ms)
#define TEMPERATURE_THRESHOLD 80   // 温度阈值(℃)

// 发送命令到队列
bool SendCommandToQueue(uint8_t moduleIndex, uint8_t functionCode, uint16_t registerAddr, 
                       uint8_t registerCount, ValueType valueType, uint32_t value) {
    QueueData cmd;
    // cmd.addr = moduleIndex + 1;
    cmd.addr = moduleIndex;
    cmd.functionCode = functionCode;
    cmd.registerAddr = registerAddr;
    cmd.registerCount = registerCount;
    cmd.value_type = valueType;
    
    switch(valueType) {
        case DATA_U8:
            cmd.value.u8 = (uint8_t)value;
            break;
        case DATA_U16:
            cmd.value.u16 = (uint16_t)value;
            break;
        case DATA_U32:
            cmd.value.u32 = value;
            break;
        default:
            return false;
    }
    return xQueueSend(xQueue, &cmd, 0) == pdTRUE;
}

// 检查模块是否已授权
bool CheckModuleAuthorization(uint8_t moduleIndex) {
    ModuleState &state = switchModule.moduleStates[moduleIndex];
    ModuleConfig &config = switchModule.moduleConfig[moduleIndex];

    // 如果模块未设置授权，则直接返回
    if (config.authorized == false) {
        if(state.statusWord.bits.rentAuthorization) {
            SendCommandToQueue(state.slotAddr, FUNC_CODE_SET_USER_PARAM, 
                AUTHORIZE_REGISTER, 1, DATA_U16, 0x0000); // 取消授权  
        }
        return false;
    }
    
    // 检查授权状态
    if (!state.statusWord.bits.rentAuthorization) {
        // 发送授权命令到队列
        if (!SendCommandToQueue(state.slotAddr, FUNC_CODE_SET_USER_PARAM, 
                              AUTHORIZE_REGISTER, 1, DATA_U16, 0x0100)) {
            return false;
        }
    }
    
    return state.statusWord.bits.rentAuthorization;
}

// 发送开关控制指令
bool SendSwitchControl(uint8_t moduleIndex, bool turnOn) {
    ModuleState &state = switchModule.moduleStates[moduleIndex];
    return SendCommandToQueue(state.slotAddr, FUNC_CODE_SET_USER_PARAM, 
                            0x3000, 1, DATA_U16, turnOn ? 0x00AA : 0x0033);
}

// 检查是否处于停电状态
bool IsPowerFailure(uint8_t moduleIndex) {
    ModuleState &state = switchModule.moduleStates[moduleIndex];
    bool isFailure = switchModule.isPowerOff;
    
    // 记录停电开始时间和电量
    if (isFailure && !state.isInPowerFailure) {
        state.powerFailureStartEnergy = state.energyOut;
        state.powerFailureStartTime = xTaskGetTickCount();
        state.isInPowerFailure = true;
    } else if (!isFailure) {
        state.isInPowerFailure = false;
    }
    
    return isFailure;
}

// 处理过流保护
bool HandleOverCurrent(uint8_t moduleIndex) {
    static TickType_t overCurrentStartTime[MAX_MODULES] = {0};
    ModuleState &state = switchModule.moduleStates[moduleIndex];
    ModuleConfig &config = switchModule.moduleConfig[moduleIndex];

    if (state.current > config.maxOverloadCurrent) {
        if (overCurrentStartTime[moduleIndex] == 0) {
            overCurrentStartTime[moduleIndex] = xTaskGetTickCount();
        } else if ((xTaskGetTickCount() - overCurrentStartTime[moduleIndex]) > pdMS_TO_TICKS(OVERCURRENT_DURATION)) {
            // 过流持续时间超过阈值，执行下电
            if(state.statusWord.bits.allOn) {
                SendSwitchControl(moduleIndex, false);
            }
            return true; // 触发过流下电
        }
    } else {
        overCurrentStartTime[moduleIndex] = 0;  // 重置过流计时
        if (!state.statusWord.bits.allOn) {
            SendSwitchControl(moduleIndex, true); // 恢复供电
        }
        return false; // 未触发过流下电
    }
	return false;
}

// 处理温度保护
// void HandleTemperatureProtection(uint8_t moduleIndex) {
//     ModuleState &state = switchModule.moduleStates[moduleIndex];
    
//     if (state.temperature > TEMPERATURE_THRESHOLD) {
//         SendSwitchControl(moduleIndex, false);
//     }
// }

bool ShouldHandlePowerOff(uint8_t moduleIndex, PowerOffType type, uint8_t enable) {
    if(!enable) {
        if(type == SCHEDULE_POWER_OFF) {
            switchModule.moduleStates[moduleIndex].powerOffFlags.bits.isScheduledPowerOffRunning = false; // 禁用定时下电
        } else if(type == EXEMPT_POWER_OFF) {
            switchModule.moduleStates[moduleIndex].powerOffFlags.bits.isExemptPowerOffRunning = false; // 禁用免责下电
        }
        return false; // 不需要定时下电
    }
	return true;
}

#ifdef ONEPEIROD_SCHEDULE_POWER_OFF
bool isTimeArrived(uint16_t currentTime, uint16_t startTime, uint16_t TimeInterval) {
    uint16_t targetTime = startTime + TimeInterval;
    if(targetTime > 1440) {
        targetTime -= 1440; // 处理跨天的情况
    }
    if (startTime <= targetTime) {
        return currentTime >= startTime && currentTime < targetTime;
    } else {
        return currentTime >= startTime || currentTime < targetTime;
    }
}

bool IsInTimeRange(uint16_t currentTime, uint16_t startTime, uint16_t endTime) {
    if (startTime < endTime) {
        return currentTime >= startTime && currentTime < endTime;
    } else {
        return currentTime >= startTime || currentTime < endTime;
    }
}
// 处理定时下电（有电时执行）
void HandleScheduledPowerOff(uint8_t moduleIndex, uint16_t currMinTime) {
    ModuleState &state = switchModule.moduleStates[moduleIndex];
    ModuleConfig &config = switchModule.moduleConfig[moduleIndex];
    
    // if (!config.schedulePowerOffEnable) {
    //     return;
    // }
    if(!ShouldHandlePowerOff(config.schedulePowerOffEnable)) {
        return; // 不需要定时下电或不在运行中
    }
    
    // 检查是否在定时下电时间范围内
    if (isTimeArrived(currMinTime, config.scheduledPowerOffStart, config.scheduledPowerOffDuration)) {
        // if(state.statusWord.bits.allOn)
            // SendSwitchControl(moduleIndex, false);
        state.powerOffFlags.bits.isScheduledPowerOffRunning = true; // 设置定时下电标志
    } else {
        // 不在定时下电时间范围内，恢复供电
        // if(!state.statusWord.bits.allOn)
            // SendSwitchControl(moduleIndex, true);
        state.powerOffFlags.bits.isScheduledPowerOffRunning = false; // 清除定时下电标志
    }
}

// 检查是否处于免责时段
bool IsInExemptTime(uint8_t moduleIndex, uint16_t currMinTime) {
    ModuleConfig &config = switchModule.moduleConfig[moduleIndex];
    if (!config.exemptPowerOffEnable) {
        return false;
    }
    return isTimeArrived(currMinTime, config.exemptPowerOffStart, config.exemptPowerOffDuration);
}


// 处理免责下电（停电时执行）
void HandleExemptPowerOff(uint8_t moduleIndex, uint16_t currMinTime) {
    ModuleState &state = switchModule.moduleStates[moduleIndex];
    ModuleConfig &config = switchModule.moduleConfig[moduleIndex];
    
    // if (!config.exemptPowerOffEnable) {
    //     return;
    // }
    if(!ShouldHandlePowerOff(moduleIndex, EXEMPT_POWER_OFF, config.exemptPowerOffEnable)) {
        return; // 不需要定时下电或不在运行中
    }
    
    // 检查是否在免责时段
    if (IsInExemptTime(moduleIndex, currMinTime)) {
        if(state.statusWord.bits.allOn)
            // SendSwitchControl(moduleIndex, false);
            state.powerOffFlags.bits.isExemptPowerOffRunning = true; // 设置免责下电标志
    }
    else
    {
        // 不在免责时段，恢复供电
        if(!state.statusWord.bits.allOn)
            // SendSwitchControl(moduleIndex, true);
            state.powerOffFlags.bits.isExemptPowerOffRunning = false; // 清除免责下电标志
    }
}
#else
// 检查当前时间是否在任意一个时段内
bool IsInAnyPeriod(uint16_t currMinTime, SchedulePeriod periods[], uint8_t periodCount) {
    for (int i = 0; i < periodCount; i++) {
        // 获取当前时段的开始和结束时间
        periods[i].startTime = periods[i].start.hour * 60 + periods[i].start.minute;
        periods[i].endTime = periods[i].end.hour * 60 + periods[i].end.minute;

        uint16_t start = periods[i].startTime;
        uint16_t end = periods[i].endTime;
        
        // 跳过未配置的时段（如start==end==0）
        if (start == end || !periods[i].isActive) continue;
        
        // 支持跨天时段
        if ((start < end && currMinTime >= start && currMinTime < end) ||
            (start > end && (currMinTime >= start || currMinTime < end))) {
            return true;
        }
    }
    return false;
}

void HandleScheduledPowerOff(uint8_t moduleIndex, uint16_t currMinTime) {
    ModuleState &state = switchModule.moduleStates[moduleIndex];
    ModuleConfig &config = switchModule.moduleConfig[moduleIndex];

    bool inAnyPeriod = IsInAnyPeriod(currMinTime, 
                                   config.scheduledPowerOffPeriods, 
                                   MAX_SCHEDULE_PERIODS);

    state.powerOffFlags.bits.isScheduledPowerOffRunning = inAnyPeriod;
}

void HandleExemptPowerOff(uint8_t moduleIndex, uint16_t currMinTime) {
    ModuleState &state = switchModule.moduleStates[moduleIndex];
    ModuleConfig &config = switchModule.moduleConfig[moduleIndex];

    bool inAnyPeriod = IsInAnyPeriod(currMinTime, 
                                   config.exemptPowerOffPeriods, 
                                   MAX_SCHEDULE_PERIODS);

    state.powerOffFlags.bits.isExemptPowerOffRunning = inAnyPeriod;
}
#endif

// 处理电压下电
void HandleVoltagePowerOff(uint8_t moduleIndex) {
    ModuleState &state = switchModule.moduleStates[moduleIndex];
    ModuleConfig &config = switchModule.moduleConfig[moduleIndex];
    
    if (state.voltage <= config.powerOffVoltage) {
        // if(state.statusWord.bits.allOn)
            // SendSwitchControl(moduleIndex, false);
            state.powerOffFlags.bits.isVoltagePowerOffRunning = true; // 设置电压下电标志
    } else // if (state.voltage > config.recoveryVoltage) 
    {
        // if(!state.statusWord.bits.allOn)
            // SendSwitchControl(moduleIndex, true);
            state.powerOffFlags.bits.isVoltagePowerOffRunning = false; // 清除电压下电标志
    }
}

// 处理时间下电（停电时执行）
void HandleTimePowerOff(uint8_t moduleIndex, uint16_t currMinTime) {
    ModuleState &state = switchModule.moduleStates[moduleIndex];
    ModuleConfig &config = switchModule.moduleConfig[moduleIndex];
    
    // 检查是否达到下电时间（分钟）

    // 计算停电持续时间（分钟）
    uint32_t powerFailureDuration = (xTaskGetTickCount() - state.powerFailureStartTime) / (1000 * 60);
    state.powerFailureDuration = (uint16_t)powerFailureDuration; // 更新停电持续时间
    if (powerFailureDuration >= config.powerOffTime) {
        // if(state.statusWord.bits.allOn)
            // SendSwitchControl(moduleIndex, false);
            state.powerOffFlags.bits.isTimePowerOffRunning = true; // 设置时间下电标志
    }
    else
    {
        // 不在定时下电时间范围内，恢复供电
        // if(!state.statusWord.bits.allOn)
            // SendSwitchControl(moduleIndex, true);
            state.powerOffFlags.bits.isTimePowerOffRunning = false; // 清除时间下电标志
    }
}

// 处理电量下电（停电时执行）
void HandleEnergyPowerOff(uint8_t moduleIndex) {
    ModuleState &state = switchModule.moduleStates[moduleIndex];
    ModuleConfig &config = switchModule.moduleConfig[moduleIndex];
    // 计算停电期间的电量变化（kWh）
    uint32_t energyDiff = state.energyOut - state.powerFailureStartEnergy;
    state.powerFailureEnergyOut = energyDiff; // 更新停电期间的输出电量
    
    if (energyDiff >= config.powerOffEnergy) {
        // if(state.statusWord.bits.allOn)
        //     SendSwitchControl(moduleIndex, false);
        state.powerOffFlags.bits.isEnergyPowerOffRunning = true;
    }
    else {
        state.powerOffFlags.bits.isEnergyPowerOffRunning = false;
    }
}

bool ShouldPowerOff(uint8_t moduleIndex)
{
    PowerOffFlags& flags = switchModule.moduleStates[moduleIndex].powerOffFlags;
    if(flags.value != 0) {
        return true; // 需要下电
    }
    return false; // 不需要下电
}

// 当前时间（分钟）
uint16_t GetCurrMinTime(const Timer& currTime) {
    return currTime.hour * 60 + currTime.minute;
}

void ApplyPowerState(uint8_t moduleIndex) {
    ModuleState& state = switchModule.moduleStates[moduleIndex];
    if (ShouldPowerOff(moduleIndex)) {
        if (state.statusWord.bits.allOn) {
            SendSwitchControl(moduleIndex, false); // 执行下电
        }
    } else {
        if (!state.statusWord.bits.allOn) {
            SendSwitchControl(moduleIndex, true); // 恢复供电
        }
    }
}

void DownElectricty(void)
{
    uint16_t currMinTime = GetCurrMinTime(CurrTime);

    for (uint8_t moduleIndex = 0; moduleIndex < MAX_MODULES; moduleIndex++) {
        ModuleConfig &config = switchModule.moduleConfig[moduleIndex];
        ModuleState &state = switchModule.moduleStates[moduleIndex];

        if (state.onlineStatus == OFFLINE) {
            continue; // 跳过离线模块
        }

        // 检查授权状态
        if (!CheckModuleAuthorization(moduleIndex)) {
            continue;
        }

        // 1. 首先执行安全保护（无论是否有电都要执行）
        // 过流保护
        if(state.alarmFlags.overcurrentTrip) {
            // 过流下电后，直接跳过后续处理
            continue;
        }
        // if(HandleOverCurrent(moduleIndex)) {
        //     // 过流下电后，直接跳过后续处理
        //     continue;
        // }
        // HandleTemperatureProtection(moduleIndex); // 温度保护

        // 2. 检查是否停电
        bool isPowerFailure = IsPowerFailure(moduleIndex);
        // if(lastisPowerFailure != isPowerFailure)
        // {
            // 来电了，清除标志位
            if(isPowerFailure == false)
            {
                state.powerFailureDuration = 0; // 清除停电时长
                state.powerFailureEnergyOut = 0; // 清除停电期间的输出电量
                
                state.powerOffFlags.bits.isExemptPowerOffRunning = 0;
                state.powerOffFlags.bits.isVoltagePowerOffRunning = 0;
                state.powerOffFlags.bits.isTimePowerOffRunning = 0;
                state.powerOffFlags.bits.isEnergyPowerOffRunning = 0;
            }
		// 	lastisPowerFailure = isPowerFailure;
        // }

        // 有无电均执行定时下电
        HandleScheduledPowerOff(moduleIndex, currMinTime);
        if(isPowerFailure) {
            // 停电时执行其他下电逻辑
            // 1. 首先检查免责下电
            HandleExemptPowerOff(moduleIndex, currMinTime);
            
            // 2. 根据配置的下电模式执行
            switch (config.powerOffMode) {
                case POWEROFF_VOLTAGE:
                    state.powerOffFlags.bits.isTimePowerOffRunning = 0;
                    state.powerOffFlags.bits.isEnergyPowerOffRunning = 0;
                    HandleVoltagePowerOff(moduleIndex);
                    break;
                case POWEROFF_TIME:
                    state.powerOffFlags.bits.isVoltagePowerOffRunning = 0;
                    state.powerOffFlags.bits.isEnergyPowerOffRunning = 0;
                    HandleTimePowerOff(moduleIndex, currMinTime);
                    break;
                case POWEROFF_ENERGY:
                    state.powerOffFlags.bits.isVoltagePowerOffRunning = 0;
                    state.powerOffFlags.bits.isTimePowerOffRunning = 0;
                    HandleEnergyPowerOff(moduleIndex);
                    break;
                default:
                    break;
            }
        }

        // 根据下电标志执行下电或恢复供电
        ApplyPowerState(moduleIndex);
    }
}
