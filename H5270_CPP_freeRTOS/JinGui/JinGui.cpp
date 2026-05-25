#include "JinGui.h"
#include <assert.h>

SystemStatus switchModule = {0};

OverCurrentProtection overCurrentProtection[MAX_MODULES] = {0};
// SystemStatus *pSwitchModule = NULL;

/* CRC16计算 */
uint16_t modbus_crc16(uint8_t *data, uint8_t length) {
    uint16_t crc = 0xFFFF;
    for(int pos = 0; pos < length; pos++) {
        crc ^= (uint16_t)data[pos];
        for(int i = 8; i != 0; i--) {
            if((crc & 0x0001) != 0) {
                crc >>= 1;
                crc ^= 0xA001;
            } else {
                crc >>= 1;
            }
        }
    }
    return crc;
}

// 京硅空开
// u8 AddrChange(u8 n)
// {
//     if (n == 0) return 0;
//     u8 tmp = n % 12;
//     if (tmp == 0) {
//         n   = n - 1; // 要将0xOc（12），计数到上一个整除结果之中，因些将n减1
//         tmp = 0x0c;
//     }
//     switch (n / 12) {
//         case 0:
//             return 0x10 | tmp;
//         case 1:
//             return 0x20 | tmp;
//         case 2:
//             return 0x30 | tmp;
//         case 3:
//             return 0x40 | tmp;
//         default:
//             return 0xff;
//     }
// }

u8 ConvertPhysicalToProtocol(u8 physicalAddr) {
    // 输入有效性校验
    if (physicalAddr < 1 || physicalAddr > MAX_PHYSICAL_ADDR) return INVALID_ADDR; // 假设最大物理地址为48
    
		if(pgSysPara->switchType == JG)
		{
			// 统一计算组索引和偏移量（避免分支判断余数0的特殊情况）
			u8 group = (physicalAddr - 1) / GROUP_SIZE;          // 物理地址从1开始计算组
			u8 offset = (physicalAddr - 1) % GROUP_SIZE + 1;     // 偏移量范围 1-12
			
			// 组索引合法性检查
			if (group > MAX_GROUP) return INVALID_ADDR;
			
			// 合成协议地址：基地址左移组数 + 偏移量
			return (BASE_ADDR << group) | offset;
		}
		else 
		{
			return physicalAddr;
		}
}

// u8 changeJinGuiAddr(u8 n)
// {
//     u8 tmp1 = n & 0xf0;
//     if (tmp1 == 0x10) {
//         tmp1 = 0;
//     } else if (tmp1 == 0x20) {
//         tmp1 = 12;
//     } else if (tmp1 == 0x30) {
//         tmp1 = 24;
//     } else if (tmp1 == 0x40) {
//         tmp1 = 36;
//     } else {
//         tmp1 = 48;
//     }

//     tmp1 = tmp1 + (n & 0x0f);

//     if (tmp1 > TOTALNB) return 0;

//     return tmp1;
// }

u8 ConvertProtocolToPhysical(u8 protocolAddr) {
	
	  if(pgSysPara->switchType == TY)
			return protocolAddr;
			
    // 提取协议地址高4位基地址和低4位偏移
    u8 base_high = (protocolAddr & 0xF0) >> 4;
    u8 offset = protocolAddr & 0x0F;
    
    // 基地址有效性检查（必须为 1-4）
    if (base_high < 1 || base_high > 4) return 0;
    
    // 偏移量有效性检查（必须为 1-12）
    if (offset < 1 || offset > GROUP_SIZE) return 0;
    
    // 计算物理地址：组索引*组大小 + 偏移量
    u8 group = base_high - 1;
    u8 physical_addr = group * GROUP_SIZE + offset;
    
    // 物理地址范围检查
    return (physical_addr <= MAX_PHYSICAL_ADDR) ? physical_addr : 0;
}

uint32_t ConvertByte(uint32_t netlong) {
    unsigned char *bytes = (unsigned char *)&netlong;
    return (bytes[0] << 24) | 
            (bytes[1] << 16) | 
            (bytes[2] << 8)  | 
            bytes[3];
}

uint16_t Convert2Byte(uint16_t netlong) {
    unsigned char *bytes = (unsigned char *)&netlong;
    return (bytes[0] << 8) | 
            bytes[1];
}

// 最高位符号位转换（32位）
int32_t convert_signed_31bit(uint32_t raw) {
    // 分离符号位和数值
    const uint32_t sign_mask = 0x80000000;
    const uint32_t value_mask = 0x7FFFFFFF;
    
    // 符号判断（最高位为1时返回负值）
    if (raw & sign_mask) {
        return -(int32_t)(raw & value_mask);
    }
    return (int32_t)raw;
}

void QueueSetStruct(QueueData *pQueueData, u8 addr, u8 functionCode, u16 registerAddr, u8 registerCount, u32 settingData)
{
    assert(pQueueData != NULL);
    pQueueData->addr = addr;
    pQueueData->functionCode = functionCode;
    pQueueData->registerAddr = registerAddr;
    pQueueData->registerCount = registerCount;
    // pQueueData->settingData = settingData;
}

// 专用读取命令构造
void BuildReadFrame(uint8_t *buf, uint8_t addr, uint8_t func, 
    uint16_t start_reg, uint16_t reg_count) 
{
    uint8_t *p = buf;
    *p++ = ConvertPhysicalToProtocol(addr);
    *p++ = func;
    *p++ = (start_reg >> 8);
    *p++ = (start_reg & 0xFF);
    *p++ = (reg_count >> 8);
    *p++ = (reg_count & 0xFF);

    uint16_t crc = modbus_crc16(buf, p - buf);
    *p++ = crc & 0xFF;
    *p++ = crc >> 8;

    pgRS485_2->uartxSendArray(buf, p - buf);
}

// 专用写入命令构造
void BuildWriteFrame(uint8_t *buf, uint8_t addr,
    uint16_t start_reg, uint16_t reg_count, 
    const uint8_t *data, uint8_t byte_count)
{
    uint8_t *p = buf;
    *p++ = ConvertPhysicalToProtocol(addr);
    *p++ = FUNC_CODE_SET_USER_PARAM;
    *p++ = (start_reg >> 8);
    *p++ = (start_reg & 0xFF);
    *p++ = (reg_count >> 8);
    *p++ = (reg_count & 0xFF);
    *p++ = byte_count;

    memcpy(p, data, byte_count);
    p += byte_count;

    uint16_t crc = modbus_crc16(buf, p - buf);
    *p++ = crc & 0xFF;
    *p++ = crc >> 8;

    pgRS485_2->uartxSendArray(buf, p - buf);
}

// 批量读取命令
void SendBatchRead(uint8_t addr) {
    uint8_t buf[32];
    BuildReadFrame(buf, addr, FUNC_CODE_BATCH_READ_DATA, VOLTAGE_REGISTER, 0x10);
}

// 参数读取命令
void SendParamGet(uint8_t addr, uint16_t regAddr) {
    uint8_t buf[32];
    BuildReadFrame(buf, addr, FUNC_CODE_READ_DATA, regAddr, 0x0A); // 读取10个寄存器
}

// 参数设置命令
void SendParamSet(uint8_t addr, const QueueData *cmd) {
    uint8_t buf[32];
    uint8_t data[4] = {0};
    switch(cmd->value_type)
    {
        case DATA_U8: 
            data[0] = cmd->value.u8;
            break;
        case DATA_U16: 
            data[0] = (cmd->value.u16 >> 8) & 0xFF;
            data[1] = cmd->value.u16 & 0xFF;
            break;
        case DATA_U32:
            data[0] = (cmd->value.u32 >> 24) & 0xFF;
            data[1] = (cmd->value.u32 >> 16) & 0xFF;
            data[2] = (cmd->value.u32 >> 8) & 0xFF;
            data[3] = cmd->value.u32 & 0xFF;
            break;
        default:
            break;
    }
    
    BuildWriteFrame(buf, addr, cmd->registerAddr, cmd->registerCount, data, cmd->value_type);
}

void RefreshSystemStatus() {
    // 计算总电流、总功率和系统电压
    int32_t totalCurrent = 0;
    int32_t totalPower = 0;
    uint32_t sysEnergyOut = 0;
    uint32_t systemVoltage = 0;
    u8 batteryConnected = 0;

    for (int i = 0; i < MAX_MODULES; i++) {
        if (switchModule.moduleStates[i].onlineStatus) {
            if(switchModule.moduleStates[i].current < 0) {
                // 如果电流为负值,表示有电池接入
                batteryConnected |= 1;
            }
            totalCurrent += switchModule.moduleStates[i].current;
            totalPower += switchModule.moduleStates[i].power;
            sysEnergyOut += switchModule.moduleStates[i].energyOut;
            if(systemVoltage == 0) {
                systemVoltage = switchModule.moduleStates[i].voltage;
            }
        }
    }
    if (batteryConnected == 1) {
        switchModule.powerSourceFlags.bits.battery = 1;
    } else {
        switchModule.powerSourceFlags.bits.battery = 0;
    }

    switchModule.sysTotalEnergyOut = sysEnergyOut;
    switchModule.totalCurrent = totalCurrent;
    switchModule.totalPower = totalPower;
    switchModule.systemVoltage = systemVoltage;
}

/**
 * @brief 将槽位号转换为模块号（顺序索引）
 * @param slotAddr 槽位号（物理地址）
 * @return 模块号（顺序索引），INVALID_INDEX表示无效输入
 */
uint8_t SlotToModuleIndex(uint8_t slotAddr)
{
    // 检查输入有效性
    if(slotAddr == 0 || slotAddr > MAX_SLOT_NUM) {
        return INVALID_INDEX;
    }
    
    // 使用映射表直接获取顺序索引
    uint8_t moduleIndex = switchModule.physicalToOrderedIndex[slotAddr - 1];
    
    // 验证索引有效性
    if(moduleIndex >= switchModule.onlineCount) {
        return INVALID_INDEX;
    }
    
    return moduleIndex;
}

/**
 * @brief 将模块号（顺序索引）转换为槽位号
 * @param moduleIndex 模块号（顺序索引）
 * @return 槽位号（物理地址），0表示无效输入
 */
uint8_t ModuleIndexToSlot(uint8_t moduleIndex)
{
    // 检查输入有效性
    if(moduleIndex >= switchModule.onlineCount) {
        return 0;
    }
    
    // 直接从在线映射表获取槽位号
    return switchModule.onlineIndexMap[moduleIndex];
}

void RefreshOnlineMap() {
    u8 tempAddrList[MAX_MODULES] = {0};
    u8 validCount = 0;

    // 第一步：收集所有在线地址
    // for(u8 physAddr = 1; physAddr <= MAX_MODULES; physAddr++) {
    //     u8 index = physAddr - 1;
    //     if(switchModule.moduleStates[index].onlineStatus) {
    //         tempAddrList[validCount++] = physAddr;
    //     }
    // }

    for(u8 slotIndex = 0; slotIndex < MAX_SLOT_NUM; slotIndex++) {
        if(switchModule.moduleStates[slotIndex].onlineStatus) {
            tempAddrList[validCount++] = slotIndex + 1;
        }
    }

    // 第二步：对临时列表进行冒泡排序（升序）
    for(int i = 0; i < validCount-1; i++) {
        for(int j = 0; j < validCount-i-1; j++) {
            if(tempAddrList[j] > tempAddrList[j+1]) {
                u8 temp = tempAddrList[j];
                tempAddrList[j] = tempAddrList[j+1];
                tempAddrList[j+1] = temp;
            }
        }
    }

    // 第三步：更新到系统状态
    switchModule.onlineCount = validCount;
    memcpy(switchModule.onlineIndexMap, tempAddrList, validCount);

    // 初始化映射表
    memset(switchModule.physicalToOrderedIndex, INVALID_INDEX, 
           sizeof(switchModule.physicalToOrderedIndex));
    
    // 填充映射表
    for(u8 orderIdx = 0; orderIdx < validCount; orderIdx++) {
        u8 physAddr = tempAddrList[orderIdx];
        if(physAddr > 0 && physAddr <= MAX_SLOT_NUM) {
            switchModule.physicalToOrderedIndex[physAddr - 1] = orderIdx;
        }
    }
}
u16 currentTmp = 500;
static void HandleBatchReadResponse(void *frame)
{
    AlarmStatusWord1 alarmStatusWord1 = {0};
    AlarmStatusWord2 alarmStatusWord2 = {0};
    /* 1. 类型转换与数据校验 */
    ResponseFrame *resp = (ResponseFrame*)frame;
	u8 databytes = sizeof(ResponseFrame) - sizeof(resp->address) - sizeof(resp->crc) - sizeof(resp->functionCode) - sizeof(resp->dataBytes);
    if (resp->dataBytes < databytes) {
        // LOG_ERROR("数据长度不足，预期 %zu 字节，实际 %d 字节", 
        //         sizeof(ResponseFrame), frame->data_length);
        return;
    }

    /* 2. 地址转换与有效性检查 */
    uint8_t slotAddress = ConvertProtocolToPhysical(resp->address);

    uint8_t moduleIndex = slotAddress - 1;
    ModuleState &state = switchModule.moduleStates[moduleIndex];
    state.slotAddr = slotAddress;
    
    if(state.isCommunicationFailed == true)
    {
        state.isCommunicationFailed = false;
    }
    state.onlineStatus = ONLINE;
    state.lastUpdateTick = xTaskGetTickCount();
    /* 3. 大端序转换与数据解析 */
    // 电压/电流/功率
    state.voltage = ConvertByte(resp->voltage); 

    u32 tmpI = ConvertByte(resp->current);
    state.current = convert_signed_31bit(tmpI);
    
    u32 tmpP = ConvertByte(resp->power);
    state.power = convert_signed_31bit(tmpP);

    /* 4. 电量数据解析 */
    // state.energyOut为上电后的电量输出
    state.totalEnergyOut = ConvertByte(resp->accumulatedOutput);

#ifdef MANUAL_CALCULATE_ENERGY
    // 处理电量输出逻辑
    if(state.lastEnergyOut == 0) {
        // 如果上次记录为0，说明是第一次读取或重置
        state.lastEnergyOut = state.totalEnergyOut; // 初始化上次记录
        state.energyOut = 0; // 重置电量输出
    } else {
        // 正常情况下进行增量计算
        if(state.totalEnergyOut < state.lastEnergyOut) {
            // 如果当前电量小于上次记录，说明发生了重置或归零
            state.lastEnergyOut = state.totalEnergyOut; // 更新上次记录
        } else if(state.totalEnergyOut == state.lastEnergyOut) {
            // 如果相等，说明没有变化
            state.lastEnergyOut = state.totalEnergyOut;
        } else {
            state.energyOut += state.totalEnergyOut - state.lastEnergyOut; // 增量计算
        }
    }
#else
    state.energyOut = ConvertByte(resp->outputEnergyWeekly);
#endif
    // switchModule.moduleStates[moduleAddr].toalEnergyIn = ntohl(resp->accumulatedInput);

    /* 5. 状态位解析（基于结构体字段优化）*/
    // 运行状态（位域操作）
    state.statusWord.value = Convert2Byte(resp->operationalStatus);
    state.alarmFlags.switchAlarm = state.statusWord.bits.alarmState;
    // 解析报警状态字
    alarmStatusWord1.value = Convert2Byte(resp->alarmStatus1);
    state.alarmFlags.overcurrentTrip = 
        (alarmStatusWord1.value & 0x0080) ? 1 : 0;
    state.alarmFlags.shortFault = 
        (alarmStatusWord1.value & 0x000A) ? 1 : 0;
    alarmStatusWord2.value = Convert2Byte(resp->alarmStatus2);
    if(alarmStatusWord2.bits.overcurrentAlarm) {
        state.alarmFlags.overcurrentAlarm = true;
    }
    else {
        state.alarmFlags.overcurrentAlarm = false;
    }
    /* 6. 设备参数解析 */
    // 开关宽度（通过结构体成员直接访问）
    state.switchType = 
        (resp->currentSetting.switchWidth == WIDER_SWITCH) ? SWITCH_BIDIR : SWITCH_UNIDIR;
    
    // 额定电流（复合字段解析）
    state.ratedCurrent = resp->voltageSetting.ratedCurrent;
    if(state.ratedCurrent * 115 != state.overCurrentStatus.overcurrentAlarmThreshold)
    {
        state.overCurrentStatus.overcurrentAlarmThreshold = state.ratedCurrent * 115;
        // 发送设置命令到队列
        SendCommandToQueue(slotAddress, FUNC_CODE_SET_USER_PARAM,
            OVERCURRENT_ALARM_THRESHOLD, 1, DATA_U16, state.overCurrentStatus.overcurrentAlarmThreshold);
    }
    RefreshSystemStatus(); // 更新系统状态
}

// 处理读取控制寄存器响应
static void HandleReadResponse(void *frame) {
    /* 1. 类型转换与基础校验 */
    ControlRegistersResponse *resp = (ControlRegistersResponse*)frame;
    
    // 检查数据长度 (10个寄存器 * 2字节 = 20字节)
    if (resp->dataBytes != 20) {
        // LOG_ERROR("无效数据长度，预期20字节，实际%d字节", resp->dataBytes);
        return;
    }
    
    /* 2. 地址转换与有效性检查 */
    uint8_t slotAddress = ConvertProtocolToPhysical(resp->address);
    if (slotAddress == 0 || slotAddress > MAX_SLOT_NUM) return;
    
    uint8_t moduleIndex = slotAddress - 1;
    ModuleState &state = switchModule.moduleStates[moduleIndex];
    state.slotAddr = slotAddress;
    
    /* 3. 解析寄存器值 (注意大端序转换) */
    // 0x3000: 开关控制设置
    uint16_t switchCtrl = Convert2Byte(resp->switchControl);
    // SwitchControlReg ctrl = *(SwitchControlReg*)&switchCtrl;
    // state.closePriority = ctrl.closePriority;
    // state.switchControl = ctrl.switchControl;
    
    // 0x3001: 无通讯告警延时(秒)
    // state.commLossDelay = Convert2Byte(resp->commLossDelay);
    
    // 0x3002: 过流告警阈值
    state.overCurrentStatus.overcurrentAlarmThreshold = Convert2Byte(resp->overcurrentAlarmThres);
    
    // 0x3003: 过流保护参数
    uint16_t ocParams = resp->overcurrentParams;
    OvercurrentParamReg ocParam = *(OvercurrentParamReg*)&ocParams;
    state.overCurrentStatus.overcurrentParams.recoveryCount = ocParam.recoveryCount;
    state.overCurrentStatus.overcurrentParams.recoveryInterval = ocParam.recoveryInterval;
    
    // 0x3004: 过流保护使能
    state.overCurrentStatus.overcurrentProtectionEnable = 
        (Convert2Byte(resp->overcurrentEnable) == 0x00AA) ? true : false;
    
    // 0x3005: 过流保护阈值(A)
    state.overCurrentStatus.overcurrentThreshold = Convert2Byte(resp->overcurrentThreshold);
    
    // 0x3006: 过流保护延时(0.1s)
    state.overCurrentStatus.overcurrentDelay = Convert2Byte(resp->overcurrentDelay);
    
    // 0x3007: 欠压保护使能
    // state.undervoltageProtectionEnable = 
    //     (Convert2Byte(resp->undervoltageEnable) == 0x00AA) ? true : false;
    
    // 0x3008: 欠压保护阈值(V)
    // state.undervoltageThreshold = Convert2Byte(resp->undervoltageThreshold);
    
    // 0x3009: 欠压保护延时(0.1s)
    // state.undervoltageDelay = Convert2Byte(resp->undervoltageDelay);
    
    /* 4. 更新模块状态 */
    state.lastUpdateTick = xTaskGetTickCount();
    RefreshSystemStatus();
}

static void HandleWriteResponse(void *frame) 
{
    // 写入成功时更新本地配置标记
    // if(frame->reg_addr >= 0x1000 && frame->reg_addr <= 0x10FF) {
    //     uint8_t module_addr = frame->addr - 1;
    //     GetSystemStatus()->modules[module_addr].dirty_flag = 0;
    // }
}

void DealWithJinGuiData(void *databuf, u16 lenth)
{
    u8 *frame = (u8*)databuf;
    //SystemStatus *sys = GetSystemStatus();

    u8 slotAddr = ConvertProtocolToPhysical(frame[0]);
    if (slotAddr == 0 || slotAddr > MAX_SLOT_NUM) return; // 地址无效不处理

    if(switchModule.moduleStates[slotAddr-1].onlineStatus == OFFLINE)
    {
        switchModule.moduleStates[slotAddr-1].onlineStatus = ONLINE;
        RefreshOnlineMap(); // 确保收到数据后立即刷新列表
    }
    u8 funcCode = frame[1];
    
    // 判断功能码类型
    switch(funcCode) 
    {
        case FUNC_CODE_BATCH_READ_DATA:
            HandleBatchReadResponse(databuf);
            break;
        case FUNC_CODE_READ_DATA:
            HandleReadResponse(databuf);
            break;
        case FUNC_CODE_SET_USER_PARAM:
            HandleWriteResponse(databuf);
            break;
            
        default:
            // LogWarn("未知功能码: 0x%02X", frame->func_code);
            return;
    }    
}
