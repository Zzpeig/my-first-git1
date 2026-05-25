#ifndef CYDT1363_H
#define CYDT1363_H

// #include "globalval.h"
// #include "GolabelPara.h"
#include "JinGui.h"
#include "h5270.h"
#include "programUpdate.h"

#define BRANCH_MAX_NUM         25 // 分路最大数量
#define TENANT_MAX_NUM         7

#define DEVICE_NAME_BYTES      30
#define DEVICE_TYPE_BYTES      20
#define SOFTWARE_VERSION_BYTES 20
#define MANUFACTURER           20

#define BRANCH_TIME_PERIOD_NUM 5
#define BRANCH_EXEMPTION_NUM   5

typedef enum {
    MobileTenant    = 0x02, // 移动租户
    UnicomTenant    = 0x03, // 联通租户
    TelecomTenant   = 0x04, // 电信租户
    GuangdianTenant = 0x05, // 广电租户
    IndustryTenant  = 0x06  // 行业外租户
} TenantEnum;

typedef enum {
    // ======================== 通用/保留 ========================
    BRANCH_NAME_NONE = 0x00, // 00H: 无

    // ======================== 5G 相关 ========================
    BRANCH_NAME_MOBILE_5G    = 0x02, // 02H: 移动5G
    BRANCH_NAME_UNICOM_5G    = 0x03, // 03H: 联通5G
    BRANCH_NAME_TELECOM_5G   = 0x04, // 04H: 电信5G
    BRANCH_NAME_GUANGDIAN_5G = 0x05, // 05H: 广电5G

    // ======================== 其它/通用 ========================
    BRANCH_NAME_MOBILE_OTHER    = 0x06, // 06H: 移动其它
    BRANCH_NAME_UNICOM_OTHER    = 0x07, // 07H: 联通其它
    BRANCH_NAME_TELECOM_OTHER   = 0x08, // 08H: 电信其它
    BRANCH_NAME_GUANGDIAN_OTHER = 0x09, // 09H: 广电其它
    BRANCH_NAME_INDUSTRY_OUT    = 0x0A, // 10H: 行业外（注：表格写10H，这里用0x0A）

    // ======================== 特殊类型（包干型、计量型等） ========================
    BRANCH_NAME_BAO_GAN   = 0x0B, // 11H: 包干型
    BRANCH_NAME_JI_LIANG  = 0x0C, // 12H: 计量型
    BRANCH_NAME_MOBILE_2G = 0x0D, // 13H: 移动2G
    BRANCH_NAME_MOBILE_3G = 0x0E, // 14H: 移动3G
    BRANCH_NAME_MOBILE_4G = 0x0F, // 15H: 移动4G

    // ======================== 移动专项 ========================
    BRANCH_NAME_MOBILE_MICROWAVE = 0x10, // 16H: 移动微波
    BRANCH_NAME_MOBILE_TRANSPORT = 0x11, // 17H: 移动传输
    BRANCH_NAME_MOBILE_PRIVATE   = 0x12, // 18H: 移动专网

    // ======================== 联通专项 ========================
    BRANCH_NAME_UNICOM_2G        = 0x13, // 19H: 联通2G
    BRANCH_NAME_UNICOM_3G        = 0x14, // 1AH: 联通3G（注：1AH=0x1A）
    BRANCH_NAME_UNICOM_4G        = 0x15, // 1BH: 联通4G（0x1B）
    BRANCH_NAME_UNICOM_MICROWAVE = 0x16, // 1CH: 联通微波（0x1C）
    BRANCH_NAME_UNICOM_TRANSPORT = 0x17, // 1DH: 联通传输（0x1D）
    BRANCH_NAME_UNICOM_PRIVATE   = 0x18, // 1EH: 联通专网（0x1E）

    // ======================== 电信专项 ========================
    BRANCH_NAME_TELECOM_2G        = 0x19, // 1FH: 电信2G（0x1F）
    BRANCH_NAME_TELECOM_3G        = 0x1A, // 20H: 电信3G（0x20）
    BRANCH_NAME_TELECOM_4G        = 0x1B, // 21H: 电信4G（0x21）
    BRANCH_NAME_TELECOM_MICROWAVE = 0x1C, // 22H: 电信微波（0x22）
    BRANCH_NAME_TELECOM_TRANSPORT = 0x1D, // 23H: 电信传输（0x23）
    BRANCH_NAME_TELECOM_PRIVATE   = 0x1E, // 24H: 电信专网（0x24）

    // ======================== 广电专项 ========================
    BRANCH_NAME_GUANGDIAN_2G        = 0x1F, // 25H: 广电2G（0x25）
    BRANCH_NAME_GUANGDIAN_3G        = 0x20, // 26H: 广电3G（0x26）
    BRANCH_NAME_GUANGDIAN_4G        = 0x21, // 27H: 广电4G（0x27）
    BRANCH_NAME_GUANGDIAN_MICROWAVE = 0x22, // 28H: 广电微波（0x28）
    BRANCH_NAME_GUANGDIAN_TRANSPORT = 0x23, // 29H: 广电传输（0x23 → 表格写29H？需核对）
    BRANCH_NAME_GUANGDIAN_PRIVATE   = 0x24, // 2AH: 广电专网（0x2A）

    // ======================== 特殊业务（FSU、地震仪等） ========================
    BRANCH_NAME_FSU               = 0x25, // 2BH: FSU（0x2B）
    BRANCH_NAME_EARTHQUAKE        = 0x26, // 2CH: 地震仪（0x2C）
    BRANCH_NAME_IDU               = 0x27, // 2DH: IDU（0x2D）
    BRANCH_NAME_PUBLIC_SECURITY   = 0x28, // 2EH: 公安厅（0x2E）
    BRANCH_NAME_PUBLIC_SECURITY_B = 0x29, // 2FH: 公安B（表格写2FH，需确认）
    BRANCH_NAME_MARITIME          = 0x2A, // 30H: 海事局（0x30）
    BRANCH_NAME_CNOOC             = 0x2B, // 31H: 中海油（0x31）
    BRANCH_NAME_DRONE_WAREHOUSE   = 0x2C, // 32H: 无人机仓库（0x32）
    BRANCH_NAME_EMERGENCY         = 0x2D, // 33H: 应急局（0x33）
    BRANCH_NAME_HAILANXIN         = 0x2E, // 34H: 海兰信（0x34）
    BRANCH_NAME_LIUFEN            = 0x2F, // 35H: 六分科技（0x35）
    BRANCH_NAME_MILITARY_CIVIL    = 0x30, // 36H: 军民融合办（0x36）
    BRANCH_NAME_CABLE_TV          = 0x31, // 37H: 有线电视（0x37）
    BRANCH_NAME_TRAFFIC_POLICE    = 0x32, // 38H: 交警监控（0x38）
    BRANCH_NAME_QIANXUN_NET       = 0x33, // 39H: 千寻网络（0x39）
    BRANCH_NAME_NAVIGATION        = 0x34, // 3AH: 航标处（0x3A）
    BRANCH_NAME_PV                = 0x35, // 3BH: 光伏（0x3B）
    BRANCH_NAME_SELF_DEFINE       = 0x36  // 3CH: 自定义（0x3C）
    // 若有更多编码，继续补充...
} BranchEnum; // 分路名称

typedef struct
{
    TenantEnum tenantNameType; // 对应 02H、03H 等租户类型
    // 9. 租户*直流负载电压
    u16 tenantDcLoadVoltage; // 无符号数;精度: 0.01V；范围 1~100V
    // 10. 租户*直流负载电流
    u16 tenantDcLoadCurrent; // 无符号数；精度: 0.01A；范围 1~600A；
    // 11. 租户*直流负载功率
    u16 tenantDcLoadPower; // 无符号数；精度: 0.01kw；范围 1~50kw；
    // 12. 租户*直流负载电量
    u32 tenantDcLoadElectricity; // 无符号数；精度:0.01kwh；累计用电量；超限自动回0
    // 13. 租户*直流当月电量
    u32 tenantDcCurrentMonthElectricity; // 无符号数； 精度:0.01kwh；
    // 14. 租户*直流上个月电量
    u32 tenantDcLastMonthElectricity; // 无符号数； 精度:0.01kwh；
} tenantMessageStruct;

typedef struct
{
    // 16. 分路*电压
    u16 branchVoltage; // 分辨率：0.01V，数字量范围：0~6000，物理量范围：0~60V；
    // 17. 分路*电流
    u16 branchCurrent; // 分辨率：0.01A，数字量范围：0~10000，物理量范围：0~100A
    // 18. 分路*功率
    u16 branchPower; // 分辨率：0.01kW
    // 19. 分路*电量
    u32 branchElectricity; // 无符号数；精度:0.01kwh；累计用电量；超限自动回0
    // 20. 分路*直流负载已备电时长
    u32 branchDcLoadBackupTime; // 无符号数；精度: 1Min；范围 1~65535Min；交流停电后开始记录的供电时间,交流上电后清除，交流不停电一直为 0。
    // 21. 分路*直流负载已备电电量
    u32 branchDcLoadBackupElectricity; // 无符号数；精度:0.01kwh； 交流停电后开始记录的供电时间,交流上电后清除，交流不停电一直为 0。
} branchMessageStruct;

typedef struct
{
    // 1. 直流总电压
    u16 dcTotalVoltage; // 无符号数；精度：0.01V；范围 1~200V
    // 2. 直流负载总电流
    u16 dcLoadTotalCurrent; // 无符号数；精度：0.01A；范围 1~600A
    // 3. 直流负载总功率
    u16 dcLoadTotalPower; // 无符号数；精度：0.01kw；范围 1~300kw
    // 4. 直流负载总用电量
    u32 dcLoadTotalElectricity; // 无符号数；精度:0.01kwh；累计用电量
    // 5. 直流负载当月用电量
    u32 dcLoadCurrentMonthElectricity; // 无符号数； 精度:0.01kwh；
    // 6. 直流负载上个月用电量
    u32 dcLoadLastMonthElectricity; // 无符号数； 精度:0.01kwh；
    // 7. 租户数量
    u8 tenantCount; // 无符号数； 范围:00H-FEH
    // 8. 租户*名称（这里用枚举结合可能的扩展，若直接存编码也可用 uint8_t，根据实际解析逻辑定）
    tenantMessageStruct tenantArray[TENANT_MAX_NUM];
    // 15. 分路数量M
    u8 branchCount; // 无符号数； 范围:00H-FFH；

    branchMessageStruct branchArray[BRANCH_MAX_NUM];
} Order5642Struct; // 获取模拟量化数据

typedef enum {
    TURN_OFF = 0,
    TURN_ON  = 1
} SwitchStaus;

typedef struct
{
    TenantEnum tenantName;
    SwitchStaus tenantStaus;

} TenantSwitchStatus;

typedef struct
{
    SwitchStaus execOrgStatus;
    SwitchStaus airSwitchStatus;
} BranchSwitchStatus;

typedef struct
{
    u8 tenantCount;                                 // 租户数量（序号1）
    TenantSwitchStatus tenantArray[TENANT_MAX_NUM]; // 租户信息数组
    u8 branchCount;                                 // 分路数M（序号4）
    BranchSwitchStatus branchArray[BRANCH_MAX_NUM]; // 分路信息数组
} Order5643Struct;                                  // 获取开关输入状态

typedef enum {
    ALARM   = 2,
    REGULAR = 0
} AlarmStaus;

typedef struct
{
    TenantEnum tenantName;
    SwitchStaus tenantStaus;
} TenantAlarmStatus;

typedef enum {
    POWER_OFF_REASON_NORMAL                = 0x00,
    POWER_OFF_REASON_BACKUP_TIME           = 0x01,
    POWER_OFF_REASON_BACKUP_ELEC           = 0x02,
    POWER_OFF_REASON_BACKUP_VOLT           = 0x03,
    POWER_OFF_REASON_TIMER_OFF             = 0x04,
    POWER_OFF_REASON_DISCLAIMER_TIME_START = 0x05,
    POWER_OFF_REASON_LOW_VOLTAGE_OFF       = 0x06,
    POWER_OFF_REASON_OVER_CURRENT_OFF      = 0x07,
    POWER_OFF_REASON_TELECONTROL_OFF       = 0x08,
    POWER_OFF_REASON_UNAUTHORIZED_OFF      = 0x09
} PowerOffReason;

typedef enum {
    BRANCH_BREAK_DOWN_NORMAL                = 0x00,
    BRANCH_BREAK_DOWN_COMMUNICATION_FAILURE = 0x01,
    BRANCH_BREAK_DOWN_EXECORG_FAILURE       = 0x02,
    BRANCH_BREAK_DOWN_OVER_CURRENT_FAILURE  = 0x03
} BranchBreakDown;

typedef struct
{
    AlarmStaus execOrgAlarmStatus;
    AlarmStaus airSwitchAlarmStatus;
    PowerOffReason powerOffReason;
    AlarmStaus overCurrentStatus;
    BranchBreakDown branchBreakDown;
} BranchAlarmStatus;

typedef struct
{
    u8 tenantCount;                                // 租户数量（序号1）
    TenantAlarmStatus tenantArray[TENANT_MAX_NUM]; // 租户信息数组
    u8 branchCount;                                // 分路数M（序号4）
    BranchAlarmStatus branchArray[BRANCH_MAX_NUM]; // 分路信息数组
} Order5644Struct;                                 // 获取告警状态

typedef enum {
    BRANCH_ON,
    BRANCH_OFF
} BranchControlStatus;

typedef struct
{
    BranchControlStatus branchArray[BRANCH_MAX_NUM];
} Order5645Struct; // 遥控

typedef enum {
    OIL_SERVICE_UNPURCHASED = 0x00, // 油机供电服务：未购
    OIL_SERVICE_PURCHASED   = 0x01, // 油机供电服务：购买
} OilServiceEnum;

typedef enum {
    AUTH_UNAUTHORIZED = 0x00, // 授权状态：未授权下电
    AUTH_AUTHORIZED   = 0x01  // 授权状态：授权上电
} AuthStateEnum;

typedef enum {
    BRANCH_CONTROL_AUTO           = 0x00,
    BRANCH_CONTROL_MANUAL         = 0x01,
    BRANCH_CONTROL_MANUAL_TO_AUTO = 0x02,
} BranchControlMode;

typedef enum {
    TIME_OFF        = 0x00,
    ELECTRICITY_OFF = 0x01,
    VOLTAGE_OFF     = 0x02,
} BranchReserveType;

typedef struct {

    u8 branchCount;

    BranchControlMode controlMode;

    BranchReserveType reserveType;
    // 4. 分路*直流预备电时长
    u16 dcReserveTime; // 无符号数；精度:1Min；范围:0~65535Min
    // 5. 分路*直流预备电电量
    u32 dcReserveElec; // 无符号数；精度:0.01kWh；范围:0~100000.00kWh
    // 6. 分路*直流预备电电压
    u16 dcReserveVoltage; // 无符号数；精度:0.1V；范围:0~1000 (对应0~100V)
    // 7. 分路*名称
    BranchEnum branchName; // 分路名称编码（映射表格中的02H、03H等）
    // 8. 分路*油机供电服务
    OilServiceEnum oilService; // 油机供电服务状态（00H未购 / 01H购买）
    // 9. 分路*过流告警值
    u16 overCurrentAlarm; // 无符号数；分辨率:0.1A；范围:10~1000 (对应1~100A)
    // 10. 分路*授权状态
    AuthStateEnum authState; // 授权状态（00H未授权下电 / 01H授权上电）
} Order5647Struct;

typedef enum {
    BRANCH_NUM          = 0x00, // 分路数量
    BRANCH_CONTROL_MODE = 0x01,
    BRANCH_RESERVE_TYPE = 0X02,
    DC_RESERVE_TIME     = 0x03,
    DC_RESERVE_ELEC     = 0x04,
    DC_RESERVE_VOLTAGE  = 0x05,
    BRANCH_NAME         = 0x06,
    OIL_SERVICE         = 0x07,
    OVER_CURRENT_ALARM  = 0x08,
    AUTH_STATE          = 0x09
} Order5649SetItem;

typedef struct
{
    Order5647Struct branchSetArray[BRANCH_MAX_NUM];
} Order5649Struct;

typedef struct
{
    u16 year;
    u8 month;
    u8 day;
    u8 hour;
    u8 minute;
    u8 second;
} Order564DStruct;

typedef struct
{
    Order564DStruct setTimeData;
} Order564EStruct;

typedef struct
{
    u8 deviceName[DEVICE_NAME_BYTES];
    u8 deviceType[DEVICE_TYPE_BYTES];
    u8 softWareVersion[SOFTWARE_VERSION_BYTES];
    u8 manufacturer[MANUFACTURER];
} Order5651Struct;

// 设备类型枚举
typedef enum {
    DEVICE_TYPE_DIFFERENTIAL_BACKUP_RESIDENTIAL = 0x00, // 差异化备电设备-分户型
    DEVICE_TYPE_DIFFERENTIAL_BACKUP_BRANCH      = 0x01  // 差异化备电设备-分路型
} DeviceType;

typedef struct
{
    DeviceType deviceType;
    u8 softWareVersion;
    u8 manufacturerCode;
} Order5652Struct;

// 设备硬件故障代码枚举
typedef enum {
    DEVICE_FAULT_NONE        = 0x00, // 无故障
    DEVICE_FAULT_ACQUISITION = 0x01, // 采集模块故障
    DEVICE_FAULT_STORAGE     = 0x02, // 存储模块故障
    DEVICE_FAULT_CLOCK       = 0x03, // 时钟模块故障
    DEVICE_FAULT_EXECUTION   = 0x04  // 执行单元故障
} DeviceHardwareFaultCode;

// 基站供电类型枚举
typedef enum {
    POWER_SUPPLY_MAINS         = 0x00, // 市电
    POWER_SUPPLY_AC_GENERATOR  = 0x01, // 交流油机
    POWER_SUPPLY_DC_GENERATION = 0x02, // 直流发电
    POWER_SUPPLY_BATTERY       = 0x03  // 电池供电
} BaseStationPowerType;

typedef struct
{
    DeviceHardwareFaultCode deviceHardwareFaultCode; // 设备硬件故障代码
    BaseStationPowerType baseStationPowerType;       // 基站供电类型
    u16 ai1Di1;                                      // AI1/DI1 数据，2字节无符号数，对应精度0.01V，范围0V - 5V
    u16 ai2Di2;                                      // AI2/DI2 数据，2字节无符号数，对应精度0.01V，范围0V - 5V
    u16 ai3Di3;                                      // AI3/DI3 数据，2字节无符号数，对应精度0.01V，范围0V - 5V
} Order5681Struct;

typedef enum {
    BRANCH_CLOSE = 0x00, // 分路关闭
    BRANCH_OPEN  = 0x01  // 分路开通
} ControlType;

typedef struct
{
    u8 hour;
    u8 minute;
    u8 second;
} TimingStruct;

typedef struct
{
    ControlType control; // 控制类型（1Byte）
	TimingStruct startTime; // 开始时间
	TimingStruct endTime;   // 结束时间
} BranchTimingParaStruct;

typedef struct
{
    BranchTimingParaStruct branchTimingParaArray[BRANCH_TIME_PERIOD_NUM];
} GetBranchTimingStruct;

typedef struct
{
    GetBranchTimingStruct getBranchTimingArray[BRANCH_MAX_NUM];
} Order5682Struct;

typedef enum {
    PERIOD_END   = 0x00,
    PERIOD_START = 0x01
} PeriodControlType;

typedef struct
{
    ControlType control; // 控制类型（1Byte）
    TimingStruct startTime; // 开始时间
	TimingStruct endTime;   // 结束时间
} BranchExemptionParaStruct;

typedef struct
{
    BranchExemptionParaStruct branchExemptionParaArray[BRANCH_EXEMPTION_NUM];
} GetBranchExemptionStruct;

typedef struct
{
    GetBranchExemptionStruct getBranchExemptionArray[BRANCH_MAX_NUM];
} Order5688Struct;

// typedef struct
//{
//	GetBranchTimingStruct setBranchTimingPara;
// } Order5683Struct;

// typedef struct
//{
//	GetBranchTimingStruct setBranchTimingPara;
// } Order5684Struct;

typedef struct
{
    Order5642Struct order5642Data;
    Order5643Struct order5643Data;
    Order5644Struct order5644Data;
    Order5645Struct Order5645Data;
    Order5647Struct Order5647Data;
    Order5649Struct Order5649Data;
    Order564DStruct Order564DData;
    Order564EStruct Order564EData;
    Order5651Struct Order5651Data;
    Order5652Struct Order5652Data;
    Order5681Struct Order5681Data;
    Order5682Struct Order5682Data;
    Order5688Struct Order5688Data;
    //	Order5683Struct Order5683Data;
    //	Order5684Struct Order5684Data;
} orderStruct;

class CYDT1363
{

    u8 *m_recvdata;
    // u8 *m_datapoint;

    u8 m_cid1;
    u8 m_cid2;
    u8 m_rtn;
    u8 m_addr;
    u8 m_ver;
    u8 m_dataflag;
    u8 m_MyVer;  //
    u8 m_BigVer; // 0:F 最新版协议 0x22 ,1:F0 最初版协议 0x22 ,2：TA2.0 铁塔2.0协议 0x10
    u16 m_datlen;
    u16 m_sdatlen;

    u16 m_warnCount[2]; // 获取告警计数
    u8 monitor_addr;

public:
    u8 *m_senddata;

    CYDT1363(void);
    ~CYDT1363(void);
    void Init(u8 *pdat);
    void SetVersion(u8 dat); // 设置协议版本

    void set1363Data(u8 dat_type, void *pdat); // 设置1363数据
    u8 Get1363Data(u8 *pdat);                  // 获得1363数据
    void DuleWith1363Data(void);
    void Set1363Packet(void);
    void ReturnVailData(u8 rtn);
    u8 Getdatalen(u16 *op, u8 *pdat);
    void SetDataLen(u16 datlen);

    void HextoAscii(u8 *op, u8 dat); // 16进制码A转为ASCii码
    void SetOneByteData(u8 dat, u8 def = 1);
    void SetTwoByteData(u16 dat, u8 def = 1);
    void SetTwoByteDataL(u16 dat, u8 def = 1);
    void SetThreeByteData(u32 dat, u8 def = 1);
    void SetFourByteData(float dat, u8 def = 1);
    void SetFourByteDataInterger(u32 dat, u8 def = 1);
    void SetOneByteSwitchStatus(u8 dat, u32 logic, u8 def = 1);
    void *DuleWithData(u8 *pdat, u16 *plen);

    u8 AsciitoHexOneByte(u8 *op, u8 *pdat);
    u8 AsciitoHex16(u16 *op, u8 *pdat); // 16位ASCii码转为16进制码
    u8 AsciitoHex(u8 *op, u8 *pdat);
    u8 AsciitoHex32L(u32 *op32, u8 *pdat); // ASCII码转为32位 小端模式（浮点数用）

    // 对应指令处理函数
    void set5642F(void);
    void set5643F(void);
    void set5644F(void);
    void set5645F(void);
    void set5647F(void);
    void set5649F(void);
    void set564DF(void);
    void set564EF(void);
    void set564FF(void);

    void set5650F(void);
    void set5651F(void);
    void set5652F(void);

    void set5680F(void);
    void set5681F(void);
    void set5682F(void);
    void set5683F(void);
    void set5684F(void);
    void set5685F(void);
    void set5686F(void);
    void set5687F(void);
    void set5688F(void);
    void set5689F(void);
    void set568AF(void);
    void set568BF(void);
    void set568CF(void);

    bool CheckBranchTimingSetPara(u8 *branchNum, u8 *timeSlot, u8 *controlType);
    bool CheckBranchExemptionSetPara(u8 *branchNum, u8 *timeSlot, u8 *controlType);
    bool checkSetDateTime(u16 *year, u8 *month, u8 *day);
    bool checkSetTime(u8 *hour, u8 *minute, u8 *sec);
};

extern CYDT1363 com1363;

#endif
