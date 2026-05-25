#ifndef __JINGUI_H_
#define __JINGUI_H_

#include "GolabelPara.h"

// #define MODULE_CONFIG_OFFSET(index, member) \
//     (offsetof(SystemStatus, moduleConfig) + \ 
//     (index) * sizeof(ModuleConfig) + \
//     offsetof(ModuleConfig, member))

#define MODULE_CONFIG_OFFSET(index, member) \
    ((index) * sizeof(ModuleConfig) + \
    offsetof(ModuleConfig, member))

#define MODULE_COFIG_PERIOD_OFFSET(index, member) \
    ((index) * sizeof(SchedulePeriod) + \
    offsetof(SchedulePeriod, member))

#define QUEUE_LEN 10

#define MAX_MODULES 25
#define MAX_SLOT_NUM 25
#define MAX_TENANTS 7
#define MAX_SCHEDULE_PERIODS 5
#define HIS_RECORD_NUM 10

#define INVALID_INDEX 0xFF   // 无效索引标识

#define MAX_PHYSICAL_ADDR  48  // 最大物理地址
#define GROUP_SIZE   12        // 每组的地址数量
#define BASE_ADDR    0x10      // 起始基地址
#define MAX_GROUP    3         // 最大组索引 (0-3 对应 4 组)
#define INVALID_ADDR 0xFF      // 无效协议地址标识

#define WIDER_SWITCH 0x0F // NARROWER 0x0A

#define ONLINE_COUNT_MAX 10
#define DELAY_CHECK_MAX  60

#define BROADCAST_ADDR        0x00

#define FUNC_CODE_READ_DATA         0x03  // 读数据
#define FUNC_CODE_SET_USER_PARAM    0x10  // 设置用户参数
#define FUNC_CODE_BATCH_READ_DATA   0x16  // 批量读取关键数据包
#define FUNC_CODE_ERROR_FLAG        0x80  // 功能码错误标志（高位为1）

#define MAX_DATA_BYTES        9       // 协议限制单帧最多设置9字节数据

#define VOLTAGE_REGISTER 0x1804
#define AUTHORIZE_REGISTER 0x3022
#define RATE_CURRENT_REGISTER 0x190D
#define SWITCH_CONTROL_REGISTER 0x3000
#define OVERCURRENT_ALARM_THRESHOLD 0x3002
#define OVER_I_PROT_VAL_REG 0x3005 
#define OUTPUT_ELECTRICTY_THIS_CYCLE_REG 0x180A
#define ALARM_STATUS1_REGISTER 0x1825
#define ALARM_STATUS2_REGISTER 0x1826

typedef enum {
    DATA_U8  = 1,
    DATA_U16 = 2,
    DATA_U32 = 4
} ValueType;

typedef enum {
    SCHEDULE_POWER_OFF = 0,
    EXEMPT_POWER_OFF
}PowerOffType;

typedef struct{
    u8 addr;
    u8 functionCode;
    u16 registerAddr;
    ValueType value_type;
    union {
        uint8_t  u8;
        uint16_t u16;
        uint32_t u32;
    } value;
	u8 registerCount;
}QueueData;

typedef enum{
    OFFLINE = 0,
    ONLINE = 1
}OnlineType;

extern QueueHandle_t xQueue;

typedef enum {
    SWITCH_OFF,
    SWITCH_UNIDIR,
    SWITCH_BIDIR
} SwitchType;

// typedef enum {
//     POWEROFF_VOLTAGE,
//     POWEROFF_TIME,
//     POWEROFF_ENERGY
// } PoweroffMode;

typedef enum {
    POWEROFF_TIME,
    POWEROFF_ENERGY,
    POWEROFF_VOLTAGE
} PoweroffMode;

// typedef enum {
//     USER_UNDEFINED,
//     USER_CMCC_5G,
//     USER_CMCC_OTHER,
//     USER_CUCC_5G,
//     USER_CUCC_OTHER,
//     USER_CTCC_5G,
//     USER_CTCC_OTHER,
//     USER_GDTV_5G,
//     USER_GDTV_OTHER,
//     USER_TOWER,
//     USER_INDUSTRY
// } BranchUserType;

typedef enum {
    NO_NETWORK = 0x00,
    MOBILE_5G = 0x02,
    UNION_5G = 0x03,
    TELECOM_5G = 0x04,
    BROADCAST_5G = 0x05,
    MOBILE_OTHER = 0x06,
    UNION_OTHER = 0x07,
    TELECOM_OTHER = 0x08,
    BROADCAST_OTHER = 0x09,
    OUT_INDUSTRY = 0x10,
    FLAT_RATE = 0x11,
    METERED = 0x12,
    MOBILE_2G = 0x13,
    MOBILE_3G = 0x14,
    MOBILE_4G = 0x15,
    MOBILE_MICROWAVE = 0x16,
    MOBILE_TRANSMISSION = 0x17,
    MOBILE_PRIVATE_NETWORK = 0x18,
    UNION_2G = 0x19,
    UNION_3G = 0x1A,
    UNION_4G = 0x1B,
    UNION_MICROWAVE = 0x1C,
    UNION_TRANSMISSION = 0x1D,
    UNION_PRIVATE_NETWORK = 0x1E,
    TELECOM_2G = 0x1F,
    TELECOM_3G = 0x20,
    TELECOM_4G = 0x21,
    TELECOM_MICROWAVE = 0x22,
    TELECOM_TRANSMISSION = 0x23,
    TELECOM_PRIVATE_NETWORK = 0x24,
    BROADCAST_2G = 0x25,
    BROADCAST_3G = 0x26,
    BROADCAST_4G = 0x27,
    BROADCAST_MICROWAVE = 0x28,
    BROADCAST_TRANSMISSION = 0x29,
    BROADCAST_PRIVATE_NETWORK = 0x2A,
    FSU = 0x2B,
    SEISMOGRAPH = 0x2C,
    IDU = 0x2D,
    PUBLIC_SECURITY_HALL = 0x2E,
    PUBLIC_SECURITY_BUREAU = 0x2F,
    MARITIME_BUREAU = 0x30,
    CHINA_OIL = 0x31,
    DRONE_WAREHOUSE = 0x32,
    EMERGENCY_BUREAU = 0x33,
    HAILANXIN = 0x34,
    SIXTH_DIVISION_TECHNOLOGY = 0x35,
    MILITARY_CIVIL_INTEGRATION_OFFICE = 0x36,
    CABLE_TV = 0x37,
    TRAFFIC_POLICE_MONITORING = 0x38,
    QIANXUN_NETWORK = 0x39,
    BUOY_SERVICE = 0x3A,
    PHOTOVOLTAIC = 0x3B,
    CUSTOM = 0x3C
} BranchUserType;

// typedef enum {
//     TENANT_ALL,
//     TENANT_CMCC,
//     TENANT_CUCC,
//     TENANT_CTCC,
//     TENANT_GDTV,
//     TENANT_TOWER,
//     TENANT_INDUSTRY
// } TenantCategory;

typedef enum {
    TENANT_CMCC,
    TENANT_CUCC,
    TENANT_CTCC,
    TENANT_GDTV,
    TENANT_INDUSTRY,
    TENANT_TOWER,
    TENANT_PHOTOVOLTAIC
} TenantCategory;

#pragma pack(push, 1)  // 精确字节对齐
typedef struct {
    // uint16_t year;   // 年
    // uint8_t month;   // 月
    uint8_t day;     // 日
    uint8_t hour;    // 时
    uint8_t minute;  // 分
    uint8_t second;  // 秒
} DateTimingStruct;

typedef struct {
    DateTimingStruct start; // 开始时间
    DateTimingStruct end;   // 结束时间
    uint16_t startTime;  // 开始时间
    uint16_t endTime;    // 结束时间
    // uint32_t duration;   // 持续时间
    uint8_t isActive;    // 是否启用
} SchedulePeriod;

/* 模块配置参数结构 */
typedef struct {
    uint8_t addr;
    PoweroffMode powerOffMode;
    BranchUserType branchUser;
    uint16_t maxOverloadCurrent;
    uint16_t overCurrentAlarm; // 分路过流告警值，单位为0.01A
    uint16_t powerOffVoltage;
    uint16_t recoveryVoltage;
    uint8_t authorized;
    uint16_t powerOffTime;
    uint16_t powerOffEnergy;

    // uint8_t schedulePowerOffEnable;
    // uint32_t scheduledPowerOffStart;
    // uint32_t scheduledPowerOffDuration;
    uint8_t scheduledPowerOffPeriod; // 当前选中的定时下电时段索引
    SchedulePeriod scheduledPowerOffPeriods[MAX_SCHEDULE_PERIODS]; // 定时下电

    // uint8_t exemptPowerOffEnable;
    // uint32_t exemptPowerOffStart;
    // uint32_t exemptPowerOffDuration;
    SchedulePeriod exemptPowerOffPeriods[MAX_SCHEDULE_PERIODS]; // 免责下电时段

    uint8_t ratedCurrent;
    uint32_t energyCapacity;
} ModuleConfig;
#pragma pack(pop)  // 恢复默认对齐

typedef union {
    uint16_t value;
    struct {
        // 基础状态位 (bit0-bit7)
        uint16_t remoteCtrl      : 4;  // bit0-3: 远程开关指令
        uint16_t emergency       : 1;  // bit4: 紧急开关
        uint16_t allOff          : 1;  // bit5: 全部断开状态
        uint16_t standby         : 1;  // bit6: 待机状态
        uint16_t allOn           : 1;  // bit7: 全合状态

        // 告警状态位 (bit8-bit14)
        uint16_t alarmState     : 1;  // bit8: 告警状态
        uint16_t protectState   : 1;  // bit9: 故障保护状态
        uint16_t rentAuthorization      : 1;  // bit10: 起租授权状态
        uint16_t offline        : 1;  // bit11: 离线运行状态
        uint16_t selfTest       : 1;  // bit12: 开关自检通过
        uint16_t gasDischarge   : 1;  // bit13: 气体放电管放电
        uint16_t batteryDischg  : 1;  // bit14: 电池放电

        // 最高保留位
        uint16_t                : 1;  // bit15: 保留位
    } bits;
} StatusWord;

typedef union {
    uint16_t value;
    struct {
        // 低字节 (bit0-bit7)
        uint16_t tripCoilFault        : 1;  // bit0: 脱扣线圈故障
        uint16_t hardwareShortFault   : 1;  // bit1: 硬件短路故障
        uint16_t hardwareOvercurrent   : 1;  // bit2: 硬件过流故障
        uint16_t shortLockout         : 1;  // bit3: 短路故障锁定
        uint16_t undervoltTrip        : 1;  // bit4: 欠压故障脱扣
        uint16_t overvoltageTrip1     : 1;  // bit5: 一级过压故障脱扣
        uint16_t overvoltageTrip2     : 1;  // bit6: 二级过压故障脱扣
        uint16_t overcurrentTrip1     : 1;  // bit7: 一级过流故障脱扣

        // 高字节 (bit8-bit15)
        uint16_t overcurrentTrip2     : 1;  // bit8: 二级过流故障脱扣
        uint16_t overcurrentTrip3     : 1;  // bit9: 三级过流故障脱扣
        uint16_t tempTripA            : 1;  // bit10: 检测点A过温故障脱扣
        uint16_t tempTripB            : 1;  // bit11: 检测点B过温故障脱扣
        uint16_t esdOvercurrentTrip   : 1;  // bit12: 电子开关失效过流故障脱扣
        uint16_t esdOvertempTrip      : 1;  // bit13: 电子开关失效过温故障脱扣
        uint16_t reverseWiringTrip    : 1;  // bit14: 空开反接故障脱扣
        uint16_t overloadTrip         : 1;  // bit15: 过载故障脱扣
    } bits;
} AlarmStatusWord1;

/* 设备告警状态字2 (寄存器地址 1826H) */
typedef union {
    uint16_t value;
    struct {
        // 低字节 (bit0-bit7)
        uint16_t undervoltAlarm       : 1;  // bit0: 欠压告警
        uint16_t overvoltageAlarm     : 1;  // bit1: 过压告警
        uint16_t overcurrentAlarm     : 1;  // bit2: 过流告警
        uint16_t tempAlarmA           : 1;  // bit3: 检测点A过温告警
        uint16_t tempAlarmB           : 1;  // bit4: 检测点B过温告警
        uint16_t esdShortAlarm        : 1;  // bit5: 电子开关短路故障告警
        uint16_t esdOpenAlarm         : 1;  // bit6: 电子开关开路故障告警
        uint16_t switchStickAlarm     : 1;  // bit7: 机械开关粘连故障告警

        // 高字节 (bit8-bit15)
        uint16_t switchOpenAlarm      : 1;  // bit8: 机械开关开路故障告警
        uint16_t gasDischargeAlarm    : 1;  // bit9: 气体放电管击穿告警
        uint16_t powerLossAlarm       : 1;  // bit10: 掉电告警
        uint16_t crcErrorAlarm        : 1;  // bit11: 数据校验错误告警
        uint16_t memoryErrorAlarm     : 1;  // bit12: 存储器错误告警
        uint16_t addrErrorAlarm       : 1;  // bit13: 开关地址错误告警
        uint16_t switchFailAlarm      : 1;  // bit14: 分合闸失败告警
        uint16_t commLossAlarm        : 1;  // bit15: 通讯丢失告警
    } bits;
} AlarmStatusWord2;

typedef union {
    struct {
        uint8_t isScheduledPowerOffRunning : 1; // 定时下电运行标志，占1位
        uint8_t isExemptPowerOffRunning    : 1; // 免责下电运行标志，占1位
        uint8_t isVoltagePowerOffRunning   : 1; // 电压下电运行标志，占1位
        uint8_t isTimePowerOffRunning      : 1; // 时间下电运行标志，占1位
        uint8_t isEnergyPowerOffRunning    : 1; // 电量下电运行标志，占1位
        uint8_t reserved                   : 3; // 保留位，占3位，确保对齐
    } bits;
    uint8_t value; // 整体值，占1字节
} PowerOffFlags;

typedef struct {
    uint8_t overcurrentAlarm : 1; // 过流告警
    uint8_t overcurrentTrip : 1; // 过流脱扣
    uint8_t shortFault : 1;       // 短路故障
    uint8_t switchAlarm : 1;      // 开关告警
    uint8_t reserved1 : 4;       // 保留位
}AlarmFlags;

// 开关控制参数结构 (用于解析0x3000寄存器)
typedef struct {
    uint8_t closePriority : 1;      // 高字节位0: 闭合优先 (0:禁用, 1:启用)
    uint8_t reserved      : 7;      // 高字节保留位
    uint8_t switchControl;          // 低字节: 开关控制指令
} SwitchControlReg;

// 过流保护参数结构 (用于解析0x3003寄存器)
typedef struct {
    uint8_t recoveryCount;          // 高字节: 自恢复次数
    uint8_t recoveryInterval;       // 低字节: 自恢复间隔时间(min)
} OvercurrentParamReg;

typedef struct {
    u16 overcurrentAlarmThreshold; // 过流告警阈值 (单位A)
    OvercurrentParamReg overcurrentParams; // 过流保护参数
    bool overcurrentProtectionEnable; // 过流保护使能 (0:禁用, 1:启用)
    u16 overcurrentThreshold; // 过流保护阈值 (单位A)
    u16 overcurrentDelay;     // 过流保护延时 (单位0.1秒)
} OverCurrentStatus;

/* 模块实时状态 */
typedef struct {
    u8 slotAddr;
    u32 voltage;
    s32 current;
    s32 power;
    u32 totalEnergyOut;
    // u32 lastEnergyOut;
    u32 energyOut;
    u32 powerFailureStartEnergy;
    u32 powerFailureEnergyOut; // 停电期间的输出电量
    TickType_t powerFailureStartTime;
    u16 powerFailureDuration; // 停电持续时间 (单位分)
    bool isInPowerFailure;
    AlarmFlags alarmFlags; // 告警标志位
    PowerOffFlags powerOffFlags;
    OverCurrentStatus overCurrentStatus; // 过流保护状态
    StatusWord statusWord;
    u8 switchWidth;
    u8 ratedCurrent;
    // u16 temperature;
    // uint32_t last_update;
    BranchUserType user;
    SwitchType switchType;
    OnlineType onlineStatus;
    bool isCommunicationFailed; // 通信失败标志
	TickType_t lastUpdateTick;
} ModuleState;

/* 租户统计结构 */
typedef struct {
    // TenantCategory category;
    u16 currentSum;
    u32 energySum;
    u16 percentage;
    u32 power; // 功率
    u8 switchStatus; // 开关状态
} TenantStats;

typedef struct {
    u8 slotAddr; // 槽位号
    u32 switchVoltage; // 开关电压 (单位: 0.01V)
    s32 switchCurrent; // 开关电流 (单位: 0.01A
    s32 switchPower;   // 开关功率 (单位: 0.01kW)
    u32 switchEnergyOut; // 开关输出电量 (单位: 0.01kWh)
} SwitchHistory;

typedef struct {
    u8 userName;
    u16 userCurrent; // 用户电流 (单位: 0.01A)
    u32 userPower;   // 用户功率 (单位: 0.01kW)
    u32 userEnergyOut; // 用户输出电量 (单位: 0.01kWh)
} UserHistory;
typedef struct {
    u16 UpdateTimeYear; // 最后更新时间
    u8 UpdateTimeMonth; // 最后更新时间
    u8 UpdateTimeDay;   // 最后更新时间
    u8 UpdateTimeHour;  // 最后更新时间
    u8 UpdateTimeMinute; // 最后更新时间
    u8 UpdateTimeSecond; // 最后更新时间
    u32 systemVoltage; // 系统总电压 (单位: 0.01V)
    s32 totalCurrent;  // 系统总电流 (单位: 0.01A)
    s32 totalPower;    // 系统总功率 (单位: 0.01kW)
    u32 totalEnergyOut; // 系统总输出电量 (单位: 0.01kWh)
    u8 onlineCount;    // 在线模块数量
    u8 powerSource;    // 电源类型 (0: 市电, 1: 交流油机, 2: 直流发电, 3: 电池供电)
    SwitchHistory switchHistory[MAX_MODULES]; // 开关历史记录
    UserHistory userHistory[MAX_TENANTS]; // 用户历史记录
} SystemHistory;

// 无符号数；00H:市电 01H:交流油机 02H:直流发电 03H:电池供电
typedef enum {
    POWER_SOURCE_MAINS = 0x00, // 市电
    POWER_SOURCE_AC_GENERATOR = 0x01, // 交流油机
    POWER_SOURCE_DC_GENERATOR = 0x02, // 直流发电
    POWER_SOURCE_BATTERY = 0x03 // 电池供电
} PowerSourceType;

typedef union {
    uint8_t value;
    struct {
        uint8_t mains : 1; // 市电
        uint8_t acGenerator : 1; // 交流油机
        uint8_t dcGenerator : 1; // 直流发电
        uint8_t battery : 1; // 电池供电
        uint8_t reserved : 4; // 保留位
    } bits;
} PowerSourceFlags;

/* 系统全局状态 */
typedef struct {
    ModuleConfig moduleConfig[MAX_MODULES];
    ModuleState moduleStates[MAX_MODULES];
    u8 onlineIndexMap[MAX_MODULES]; // 顺序索引 → 槽位号
    u8 physicalToOrderedIndex[MAX_SLOT_NUM]; // 槽位号 → 顺序索引
    OnlineType onlineState[MAX_SLOT_NUM];
    PowerSourceType powerSource; // 电源类型
    PowerSourceFlags powerSourceFlags; // 电源状态标志
    u32 systemVoltage; /* 系统总电压 */
    s32 totalCurrent;  /* 系统总电流 */
    s32 totalPower;    /* 系统总功率 */
    bool isPowerOff;   /* 系统是否停电 */
    u32 sysTotalEnergyOut; /* 系统总输出电量 */
    u8 onlineCount;    /* 总在线数 */
    u8 powerOffEnabled; /* 是否启用下电 */
    TenantStats tenantStats[MAX_TENANTS];
    SystemHistory systemHistory[HIS_RECORD_NUM]; /* 系统历史记录 */
} SystemStatus;

#pragma pack(push, 1)  // 精确字节对齐
typedef struct {
    uint8_t   address;                // 字段0，1字节 (0x00广播地址)
    uint8_t   functionCode;           // 字段1，1字节 (固定0x10)
    uint8_t   dataBytes;              // 字段2，1字节 (数据字节数)
    
    // 测量值部分 (注意大端序存储需转换)
    uint32_t  voltage;               // 字段3-6，4字节 (单位V，保留2位小数)
    uint32_t  current;               // 字段7-10，4字节 (单位A，保留2位小数)
    uint32_t  power;                 // 字段11-14，4字节 (单位kW，保留2位小数)
    
    // 电量相关
    uint32_t  outputEnergyWeekly;    // 字段15-18，4字节 (本周输出电量kWh)
    uint32_t  previousOutputEnergy;  // 字段19-22，4字节 (上周输出电量kWh)
    uint32_t  accumulatedOutput;     // 字段23-26，4字节 (累计输出电量kWh)
    uint32_t  accumulatedInput;      // 字段27-30，4字节 (累计输入电量kWh)
    
    // 状态监测
    uint16_t  temperature;           // 字段31-32，2字节 (温度值)
    uint16_t  proximityTemp;         // 字段33-34，2字节 (邻近温度)
    uint16_t  operationalStatus;     // 字段35-36，2字节 (运行状态)
    uint16_t  alarmStatus1;          // 字段37-38，2字节 (告警状态1)
    uint16_t  alarmStatus2;          // 字段39-40，2字节 (告警状态2)
    
    // 设备参数
    struct {
        uint8_t factoryCurrent;     // 高字节：额定电流
        uint8_t switchWidth;         // 低字节：开关宽度
    } currentSetting;               // 字段41-42，2字节
    
    struct {
        uint8_t ratedVoltage;       // 高字节：额定电压
        uint8_t ratedCurrent;        // 低字节：额定电流
    } voltageSetting;               // 字段43-44，2字节
    
    uint16_t  crc;                   // 字段45-46，2字节 (CRC校验)
} ResponseFrame;
#pragma pack(pop)  // 恢复默认对齐

#pragma pack(push, 1)  // 精确字节对齐
typedef struct {
    uint8_t   address;                // 字段0: 1字节 (设备地址)
    uint8_t   functionCode;           // 字段1: 1字节 (功能码 0x03)
    uint8_t   dataBytes;              // 字段2: 1字节 (数据字节数)
    
    // 控制寄存器数据 (每个寄存器2字节)
    uint16_t  switchControl;         // 字段3-4: 2字节 (0x3000: 开关控制设置)
    uint16_t  commLossDelay;         // 字段5-6: 2字节 (0x3001: 无通讯告警延时)
    uint16_t  overcurrentAlarmThres; // 字段7-8: 2字节 (0x3002: 过流告警阈值)
    uint16_t  overcurrentParams;     // 字段9-10: 2字节 (0x3003: 过流保护参数)
    uint16_t  overcurrentEnable;     // 字段11-12: 2字节 (0x3004: 过流保护使能)
    uint16_t  overcurrentThreshold;  // 字段13-14: 2字节 (0x3005: 过流保护阈值)
    uint16_t  overcurrentDelay;      // 字段15-16: 2字节 (0x3006: 过流保护延时)
    uint16_t  undervoltageEnable;    // 字段17-18: 2字节 (0x3007: 欠压保护使能)
    uint16_t  undervoltageThreshold; // 字段19-20: 2字节 (0x3008: 欠压保护阈值)
    uint16_t  undervoltageDelay;     // 字段21-22: 2字节 (0x3009: 欠压保护延时)
    
    uint16_t  crc;                   // 字段23-24: 2字节 (CRC校验)
} ControlRegistersResponse;
#pragma pack(pop)  // 恢复默认对齐

// typedef struct {
//     uint8_t address;          // 从机地址 (1字节)
//     uint8_t functionCode;     // 功能码 (03)
//     uint8_t dataLength;       // 数据字节数 (寄存器数量×2)
//     uint8_t data[];           // 寄存器数据 (变长)
// } SingleReadFrame;            // CRC校验码在帧末尾

typedef struct {
    uint16_t overCurrentProtectionThreshold; // 过流保护阈值 (0x3005)
    uint16_t overCurrentProtectionDelay;     // 过流保护延时时间 (0x3006)
    uint16_t overCurrentProtectionEnable;    // 过流保护使能 (0x3007)
} OverCurrentProtection;

// 静态断言确保结构体尺寸正确
// static_assert(sizeof(ResponseFrame) == 47, "ResponseFrame结构体大小应为47字节");

typedef struct {
    uint8_t   address;                // 字段0，1字节 (0x00广播地址)
    uint8_t   functionCode;           // 字段1，1字节 (固定0x10)
    uint8_t   dataBytes;              // 字段2，1字节 (数据字节数)
} ModbusFrame;

extern SystemStatus switchModule;
// extern SystemStatus *pSwitchModule;

void SendParamSet(uint8_t addr, const QueueData *cmd);
void SendParamGet(uint8_t addr, uint16_t regAddr);
void SendBatchRead(uint8_t addr);
bool SendCommandToQueue(uint8_t moduleIndex, uint8_t functionCode, uint16_t registerAddr, 
                       uint8_t registerCount, ValueType valueType, uint32_t value);
void RefreshOnlineMap();
uint8_t SlotToModuleIndex(uint8_t slotAddr);
uint8_t ModuleIndexToSlot(uint8_t moduleIndex);
#endif
