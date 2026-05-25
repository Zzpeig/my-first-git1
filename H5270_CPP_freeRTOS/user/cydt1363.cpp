#include "cydt1363.h"

CYDT1363 com1363;

// Order5642Struct order5642Data;
// Order5643Struct order5643Data;
// Order5644Struct order5644Data;
// Order5645Struct Order5645Data;
// Order5647Struct Order5647Data;
Order5649Struct Order5649Data;
// Order564DStruct Order564DData;
// Order564EStruct Order564EData;
Order5651Struct Order5651Data = {"1", "2", "3", "4"};
Order5652Struct Order5652Data = {DEVICE_TYPE_DIFFERENTIAL_BACKUP_BRANCH, 0x01, 0x02};
Order5681Struct Order5681Data;
// Order5682Struct Order5682Data;
// Order5688Struct Order5688Data;
// Order5683Struct Order5683Data;
// Order5684Struct Order5684Data;

CYDT1363::CYDT1363(void)
{
//    memset(&order5642Data, 0, sizeof(order5642Data));
}

CYDT1363::~CYDT1363(void)
{
}
/***********************************************************/
// Ascii码转16进制数
// op:接收数据缓冲区
// pdat:待转换数据缓冲区
// 返回:0转换失败,1转换成功
/***********************************************************/
u8 CYDT1363::AsciitoHex(u8 *op, u8 *pdat) // Ascii码转16进制数
{
    u8 i = 2, tmp;
    if (*pdat < 0x30 || *pdat > 0x46) return 0;
    if (*(pdat + 1) < 0x30 || *(pdat + 1) > 0x46) return 0;
    *op = 0;
    while (i--) {
        if (*pdat < 0x40) {
            tmp = *pdat - 0x30;
        }
        if (*pdat > 0x40) {
            tmp = *pdat - 0x37;
        }
        pdat++;

        *op = *op | (tmp << (i * 4));
    }
    return 1;
}

/***********************************************************/
// Ascii码转半字节十六进制数
// op:接收数据缓冲区
// pdat:待转换数据缓冲区
// 返回:0转换失败,1转换成功
/***********************************************************/
u8 CYDT1363::AsciitoHexOneByte(u8 *op, u8 *pdat) // Ascii码转半字节十六进制数
{
    if (*pdat < 0x30 || *pdat > 0x46) return 0;
    if (*pdat < 0x40) {
        *op = *pdat - 0x30;
    }
    if (*pdat > 0x40) {
        *op = *pdat - 0x37;
    }
    return 1;
}

/***********************************************************/
// Ascii码转两字节16进制数
// op:接收数据缓冲区
// pdat:待转换数据缓冲区
// 返回:0转换失败,1转换成功
/***********************************************************/
u8 CYDT1363::AsciitoHex16(u16 *op, u8 *pdat) // 16位ASCii码转为16进制码
{
    u8 i = 4, tmp;
    if (*pdat < 0x30 || *pdat > 0x46) return 0;
    if (*(pdat + 1) < 0x30 || *(pdat + 1) > 0x46) return 0;
    if (*(pdat + 2) < 0x30 || *(pdat + 2) > 0x46) return 0;
    if (*(pdat + 3) < 0x30 || *(pdat + 3) > 0x46) return 0;
    u16 result = 0;
    while (i--) {
        if (*pdat < 0x40) {
            tmp = *pdat - 0x30;
        }
        if (*pdat > 0x40) {
            tmp = *pdat - 0x37;
        }
        pdat++;

        result = result | (tmp << (i * 4));
    }
    *op = result;
    return 1;
}

/***********************************************************/
// Ascii码转4字节浮点数（小端模式）
// op32:接收数据缓冲区
// pdat:待转换数据缓冲区
// 返回:0转换失败,1转换成功
/***********************************************************/
u8 CYDT1363::AsciitoHex32L(u32 *op32, u8 *pdat) // Ascii码转4字节浮点数（小端模式）
{
    if (*pdat < 0x30 || *pdat > 0x46) return 0;
    if (*(pdat + 1) < 0x30 || *(pdat + 1) > 0x46) return 0;
    if (*(pdat + 2) < 0x30 || *(pdat + 2) > 0x46) return 0;
    if (*(pdat + 3) < 0x30 || *(pdat + 3) > 0x46) return 0;
    if (*(pdat + 4) < 0x30 || *(pdat + 4) > 0x46) return 0;
    if (*(pdat + 5) < 0x30 || *(pdat + 5) > 0x46) return 0;
    if (*(pdat + 6) < 0x30 || *(pdat + 6) > 0x46) return 0;
    if (*(pdat + 7) < 0x30 || *(pdat + 7) > 0x46) return 0;

    u32 tmp32 = 0;

    AsciitoHex(((u8 *)&tmp32 + 3), &pdat[6]);
    AsciitoHex(((u8 *)&tmp32 + 2), &pdat[4]);
    AsciitoHex(((u8 *)&tmp32 + 1), &pdat[2]);
    AsciitoHex(((u8 *)&tmp32 + 0), &pdat[0]);

    *op32 = tmp32;

    return 1;
}

/***********************************************************/
// 16进制数码转两字节Ascii码
// op:接收数据缓冲区
// pdat:待转换数据缓冲区
// 返回:无
// 注：转换结果为两字节，注意偏移量为2
/***********************************************************/
void CYDT1363::HextoAscii(u8 *op, u8 dat) // 16进制码A转为ASCii码
{
    u8 i = 2, tmp;

    while (i--) {
        tmp = (dat >> (4 * i)) & 0x0f;
        if (tmp < 10) {
            *op = tmp + 0x30;
        } else {
            *op = tmp + 0x37;
        }
        op++;
    }
}
/***********************************************************/
// 设置单字节数据到1363发送缓冲区
// dat:待转换数据
// def:默认取1,正常发送,非1发送0x20
// 返回:无
// 注：转换结果为两字节，注意偏移量为2
/***********************************************************/
void CYDT1363::SetOneByteData(u8 dat, u8 def) // 设置单字节数据
{
    if (def == 1) {
        HextoAscii(&m_senddata[13 + m_sdatlen], dat);
    } else {
        m_senddata[13 + m_sdatlen]     = 0x20;
        m_senddata[13 + m_sdatlen + 1] = 0x20;
    }
    m_sdatlen += 2;
}
/***********************************************************/
// 设置双字节数据到1363发送缓冲区（大端模式）
// dat:待转换数据
// def:默认取1,正常发送,非1发送0x20
// 返回:无
// 注：转换结果为两字节，注意偏移量为4
/***********************************************************/
void CYDT1363::SetTwoByteData(u16 dat, u8 def)
{

    SetOneByteData(*((u8 *)&dat + 1), def);
    SetOneByteData(*((u8 *)&dat), def);
}
/***********************************************************/
// 设置双字节数据到1363发送缓冲区（小端模式）
// dat:待转换数据
// def:默认取1,正常发送,非1发送0x20
// 返回:无
// 注：转换结果为两字节，注意偏移量为4
/***********************************************************/
void CYDT1363::SetTwoByteDataL(u16 dat, u8 def)
{

    SetOneByteData(*((u8 *)&dat), def);
    SetOneByteData(*((u8 *)&dat + 1), def);
}

void CYDT1363::SetThreeByteData(u32 dat, u8 def) // 设置3字节数据（整数）
{
    SetOneByteData(*((u8 *)&dat + 2), def);
    SetOneByteData(*((u8 *)&dat + 1), def);
    SetOneByteData(*((u8 *)&dat + 0), def);
}


void CYDT1363::SetFourByteDataInterger(u32 dat, u8 def)
{
    SetOneByteData(*((u8 *)&dat + 3), def);
    SetOneByteData(*((u8 *)&dat + 2), def);
    SetOneByteData(*((u8 *)&dat + 1), def);
    SetOneByteData(*((u8 *)&dat), def);
}

/***********************************************************/
// 设置4字节数据(浮点数)到1363发送缓冲区
// dat:待转换数据（浮点数）
// def:默认取1,正常发送,非1发送0x20
// 返回:无
// 注：转换结果为8字节，注意偏移量为8
/***********************************************************/
void CYDT1363::SetFourByteData(float dat, u8 def) // 设置4字节数据（浮点数）
{

    for (u8 j = 0; j < 4; j++) {
        SetOneByteData(*((u8 *)&dat + j), def);
    }
}
/***********************************************************/
// 设置开关量单字节到1363发送缓冲区
// dat:为logic非零时的发送值，
// logic：为非零时，发送值为dat,为0时发送值为0
// def:默认取1,正常发送,非1发送0x20
// 注：转换结果为2字节，注意偏移量为2
/***********************************************************/
void CYDT1363::SetOneByteSwitchStatus(u8 dat, u32 logic, u8 def) // 设置开关量单字节到1363发送缓冲区
{
    if (def == 1) {
        if (logic != 0) {
            HextoAscii(&m_senddata[13 + m_sdatlen], dat);
        } else {
            HextoAscii(&m_senddata[13 + m_sdatlen], 0);
        }
    } else {
        m_senddata[13 + m_sdatlen]     = 0x20;
        m_senddata[13 + m_sdatlen + 1] = 0x20;
    }

    m_sdatlen += 2;
}

/***********************************************************/
// 无效响应返回
// rtn:异常的rtn值
/***********************************************************/
void CYDT1363::ReturnVailData(u8 rtn) // 无效响应
{
    m_rtn = rtn;
    SetDataLen(m_sdatlen);
    Set1363Packet();
}

/***********************************************************/
// 获取数据长度
// op:接收数据缓冲区
// pdat:待转换数据缓冲区
// 返回:0获取失败,1获取成功
/************************************************************/
u8 CYDT1363::Getdatalen(u16 *op, u8 *pdat) // 获取数据长度
{

    u8 lensum[4];
    // lensum=pdat[9];
    AsciitoHexOneByte(&lensum[0], &pdat[0]);
    AsciitoHexOneByte(&lensum[1], &pdat[1]);
    AsciitoHexOneByte(&lensum[2], &pdat[2]);
    AsciitoHexOneByte(&lensum[3], &pdat[3]);

    if (((lensum[0] + lensum[1] + lensum[2] + lensum[3]) & 0x0F) != 0) return 0;

    u16 result = 0;
    AsciitoHex16(&result, &pdat[0]);

    *op = result & 0x0FFF;

    return 1;
}

/***********************************************************/
// 设置数据长度到1363发送缓冲区
// datlen:待设置长度
// 返回:无
/************************************************************/
void CYDT1363::SetDataLen(u16 datlen) // 设置数据长度到1363发送缓冲区
{
    u8 L1 = 0, L2 = 0, L3 = 0, LCHKSUM = 0, tmp = 0;
    u16 tmpdat = 0;

    L1      = (u8)(datlen >> 8) & 0x0F;
    L2      = (((u8)datlen) & 0xF0) >> 4;
    L3      = (u8)datlen & 0x0F;
    LCHKSUM = ~((L1 + L2 + L3) % 16) + 1;
    LCHKSUM <<= 4;
    tmpdat = (LCHKSUM << 8) | datlen;

    tmp = (tmpdat & 0xff00) >> 8;
    HextoAscii(&m_senddata[9], tmp); // Len1
    tmp = (u8)tmpdat;
    HextoAscii(&m_senddata[11], tmp); // Len2
}

/***********************************************************/
// 设置发送缓冲区指针 设置版本号
// pdat:发送缓冲区指针
/************************************************************/
void CYDT1363::Init(u8 *pdat) // 初始化
{
    m_senddata     = pdat;
    m_dataflag     = 0;
    m_MyVer        = 0x20;
    m_BigVer       = 0;
    m_warnCount[0] = 0;
    m_warnCount[1] = 0;
    monitor_addr   = 1;
}
/***********************************************************/
// 设置版本号
// pdat:0 H52c0_F,1 H52C0_F0 2 TA2.0(铁塔2.0）
// 返回：无
/************************************************************/
void CYDT1363::SetVersion(u8 dat) // 设置协议版本
{

    if (dat == 0) {
        m_MyVer  = 0x22;
        m_BigVer = 0;
    } else if (dat == 1) {
        m_MyVer  = 0x22;
        m_BigVer = 1;
    } else if (dat == 2) {
        m_MyVer  = 0x12;
        m_BigVer = 2;
    }
}

/***********************************************************/
// 最终打包1363数据
// 返回：无
/************************************************************/
void CYDT1363::Set1363Packet(void) // 最终打包1363数据
{
    u16 tmp_sum = 0;

    m_senddata[0] = 0x7E;
    HextoAscii(&m_senddata[1], m_MyVer);
    HextoAscii(&m_senddata[3], monitor_addr);
    HextoAscii(&m_senddata[5], m_cid1);
    HextoAscii(&m_senddata[7], m_rtn);

    for (u16 i = 1; i < m_sdatlen + 13; i++) {
        tmp_sum += m_senddata[i];
    }

    tmp_sum = ~(tmp_sum % 65536) + 1; // 校验码

    u8 tmp = (tmp_sum & 0xff00) >> 8;
    HextoAscii(&m_senddata[m_sdatlen + 13], tmp); // Len1  高字节
    tmp = (u8)tmp_sum;
    HextoAscii(&m_senddata[m_sdatlen + 15], tmp); // Len2  低字节

    m_senddata[m_sdatlen + 17] = 0x0D;
    m_senddata[m_sdatlen + 18] = '\0';
}

/***********************************************************/
// 获得1363请求
// pdat:待转换数据缓冲区
// 返回:0获取失败（长度错误,校验错误）,
// 1获取成功（取得 CID1，CID2,版本号,设置参数指针等信息）
/************************************************************/
u8 CYDT1363::Get1363Data(u8 *pdat) // 获得1363设求
{

    m_senddata[0] = '\0'; // 清空发送内容
    m_sdatlen     = 0;    // 清空发送数数据长度
    m_rtn         = 0;    // 复位rtn

    // 取得基本数据信息
    AsciitoHex(&m_cid2, &pdat[7]); // CID2
    AsciitoHex(&m_cid1, &pdat[5]); // CID1
    AsciitoHex(&m_addr, &pdat[3]); // 地址
    AsciitoHex(&m_ver, &pdat[1]);  // 版本号

    if (Getdatalen(&m_datlen, &pdat[9]) == 0) // 验证数据长度是否正常
    {
        m_rtn = 3; // 长度错误
        SetDataLen(m_sdatlen);
        Set1363Packet();
        return 0;
    }

    u16 tmp_sum = 0;

    AsciitoHex16(&tmp_sum, &pdat[m_datlen + 13]); // 获取数据校验和

    for (u16 i = 1; i < m_datlen + 13; i++) // 计算数据校验和
    {
        tmp_sum += pdat[i];
    }

    if (tmp_sum != 0) // 验证校验和是否正确
    {
        m_rtn = 2; // 校验和错误
        SetDataLen(m_sdatlen);
        Set1363Packet();
        return 0;
    }

    ///////////////////////////获取接收数据////////////////////////////////

    m_recvdata = &pdat[13];

    return 1;
}

/***********************************************************/
// 1363协议打包处理
// 返回：无
/************************************************************/
void CYDT1363::DuleWith1363Data(void) // 1363协议打包处理
{
    if (m_cid2 == 0x4F) // 请求版本号
    {

        m_rtn = 0;
        SetDataLen(m_sdatlen);
        Set1363Packet();

    } else if (m_cid2 == 0x50) // 请求设备地址
    {
        m_rtn = 0;
        SetDataLen(m_sdatlen);
        Set1363Packet();

    } else if (m_ver == m_MyVer) // 检查版本号
    {
        if (m_addr == monitor_addr) // 检查通信地址 若通信地址不正确时不返回数据
        {
            // 其它指令
            if (m_BigVer == 0) // 最新版协议F
            {
                if (m_cid1 == 0x56) // 模拟量指令
                {
                    if (m_cid2 == 0x42) {
                        set5642F(); // 获取模拟量
                    } else if (m_cid2 == 0x43) {
                        set5643F(); // 获取开关输入状态
                    } else if (m_cid2 == 0x44) {
                        set5644F(); // 获取告警状态
                    } else if (m_cid2 == 0x45) {
                        set5645F(); // 遥控
                    } else if (m_cid2 == 0x47) {
                        set5647F(); // 获取系统参数（定点数）
                    } else if (m_cid2 == 0x49) {
                        set5649F(); // 设定系统参数（定点数）
                    } else if (m_cid2 == 0x4D) {
                        set564DF(); // 获取设备时间
                    } else if (m_cid2 == 0x4E) {
                        set564EF(); // 设定设备时间
                    } else if (m_cid2 == 0x4F) {
                        set564FF(); // 获取通信协议版本号
                    } else if (m_cid2 == 0x51) {
                        set5651F(); // 获取设备厂家信息
                    } else if (m_cid2 == 0x52) {
                        set5652F(); // 获取设备地址
                    } else if (m_cid2 == 0x80) {
                        set5680F(); // 获取基站差异化备电设备历史数据记录
                    } else if (m_cid2 == 0x81) {
                        set5681F(); // 获取系统状态数据
                    } else if (m_cid2 == 0x82) {
                        set5682F(); // 获取分路定时关闭时段
                    } else if (m_cid2 == 0x83) {
                        set5683F(); // 设置分路定时关闭时段
                    } else if (m_cid2 == 0x84) {
                        set5684F(); // 获取分路定时关闭功能状态
                    } else if (m_cid2 == 0x85) {
                        set5685F(); // 设置分路定时关闭功能状态
                    } else if (m_cid2 == 0x86) {
                        set5686F(); // 获取分路免责时间段
                    } else if (m_cid2 == 0x87) {
                        set5687F(); // 设置分路免责时间段
                    } else if (m_cid2 == 0x88) {
                        set5688F(); // 获取分路免责功能状态
                    } else if (m_cid2 == 0x89) {
                        set5689F(); // 设置分路免责功能状态
                    } else if (m_cid2 == 0x8A) {
                        set568AF(); // 获取设备每月抄表日的时间参数
                    } else if (m_cid2 == 0x8B) {
                        set568BF(); // 设置设备每月抄表日的时间参数
                    } else if (m_cid2 == 0x8C) {
                        set568CF(); // 获取分路定时和免责时间参数
                    }
                }
            }
        } else if (m_BigVer == 1) // 初版协议F0
        {
        } else if (m_BigVer == 2) // 铁塔协议2.0
        {
        }
    } else {
        m_rtn = 1; // rtn=1;版本号不对
        SetDataLen(m_sdatlen);
        Set1363Packet();
    }
}

void *CYDT1363::DuleWithData(u8 *pdat, u16 *plen)
{
		u8* psend = NULL;
	
		if(programUpgrade.upgradeFlag == 1)
		{
			if(*plen < programUpgrade.upgradePackLen)
				return NULL;
			
			psend = programUpgrade.UpdateFlash(pdat,plen,1);		//刚进来plen是0
			pgRS485_1->uartxSendArray(psend, *plen);
			return psend;
			
		}
		else if (pdat[0] == 0x7E) 
		{
        if (com1363.Get1363Data(pdat) == 0)
            return com1363.m_senddata; // 返回错误信息(长度或校验错误）
        com1363.DuleWith1363Data();
        // return com1363.m_senddata;//返回打包信息
        pgRS485_1->uartxSendArray(com1363.m_senddata, com1363.m_sdatlen + 13 + 5);
    }
		else if((pdat[0]=='M')&&(pdat[1]=='N')&&(pdat[2]=='C')&&(pdat[3]=='-')&&(pdat[4]=='E')&&(pdat[5]=='N'))
		{
			if(programUpgrade.upgradeFlag == 0)//未执行升级时才执行
			{
				psend = programUpgrade.UpdateFlash(pdat,plen,1);		//刚进来plen是0
				pgRS485_1->uartxSendArray(psend, *plen);
				memset(pdat,0,UPLIN_RECEIVE_DATA_MAX_LENGTH);
				return psend;
			}
			else
			{
					psend[0]='\0';//使数据长度为0
					return psend;
			}
		}

    return 0;
}

////////////////////////////////////  功能函数  ////////////////////////////////////
// 7E 32 30 30 31 35 36 34 32 30 30 30 30 46 44 41 43 0D
void CYDT1363::set5642F(void) // 获取模拟量数据
{
    u8 tenantMap[TENANT_MAX_NUM] = {2, 3, 4, 5, 6, 7, 8}; // 租户映射数组

    SetTwoByteData((u16)switchModule.systemVoltage);
    SetTwoByteData((u16)switchModule.totalCurrent);
    SetTwoByteData((u16)switchModule.totalPower);
    SetFourByteDataInterger(switchModule.sysTotalEnergyOut);
    SetFourByteDataInterger(switchModule.sysTotalEnergyOut);
    SetFourByteDataInterger(switchModule.sysTotalEnergyOut);
    SetOneByteData(TENANT_MAX_NUM);

    u8 tenantCount = TENANT_MAX_NUM;
    if (tenantCount > TENANT_MAX_NUM)
        tenantCount = TENANT_MAX_NUM;

    if (tenantCount != 0) {
        for (u8 i = 0; i < tenantCount; i++) {
            SetOneByteData(tenantMap[i]); // 租户名称类型
            SetTwoByteData((u16)switchModule.systemVoltage); // 租户电压
            SetTwoByteData(switchModule.tenantStats[i].currentSum); // 租户电流
            u16 tenantPower = switchModule.systemVoltage * switchModule.tenantStats[i].currentSum / 100;
            SetTwoByteData(tenantPower); // 租户功率
            SetFourByteDataInterger(switchModule.tenantStats[i].energySum); // 租户累计电量
            SetFourByteDataInterger(switchModule.tenantStats[i].energySum);
            SetFourByteDataInterger(switchModule.tenantStats[i].energySum);
        }
    }

    u8 branchCount = switchModule.onlineCount;
    SetOneByteData(branchCount); // 分路数量

    if (branchCount > BRANCH_MAX_NUM)
        branchCount = BRANCH_MAX_NUM;

    if (branchCount != 0) {
        for (u8 i = 0; i < branchCount; i++) {
            u8 slotAddr = switchModule.onlineIndexMap[i];
            SetTwoByteData(switchModule.moduleStates[slotAddr - 1].voltage / 10); // 分路电压
            SetTwoByteData(switchModule.moduleStates[slotAddr - 1].current); // 分路电流
            SetFourByteDataInterger(switchModule.moduleStates[slotAddr - 1].power); // 分路功率
            SetFourByteDataInterger(switchModule.moduleStates[slotAddr - 1].energyOut); // 分路累计电量
            SetTwoByteData(switchModule.moduleStates[slotAddr - 1].powerFailureDuration); // 分路备电时长(分钟) 这里暂时置零
            SetFourByteDataInterger(switchModule.moduleStates[slotAddr - 1].powerFailureEnergyOut); // 分路备电电量 这里暂时置零
            SetOneByteData(switchModule.moduleStates[slotAddr - 1].slotAddr); // 分路槽位号
        }
    }

    SetDataLen(m_sdatlen);
    Set1363Packet();
}

void CYDT1363::set5643F(void)
{
    SetOneByteData(m_dataflag);
    SetOneByteData(TENANT_MAX_NUM);

    u8 count = TENANT_MAX_NUM;
    if (count > TENANT_MAX_NUM)
        count = TENANT_MAX_NUM;

    u8 tenantMap[TENANT_MAX_NUM] = {2, 3, 4, 5, 6, 7, 8}; // 租户映射数组
    for (u8 i = 0; i < count; i++) {
        SetOneByteData(tenantMap[i]); // 租户名称类型
        SetOneByteData(switchModule.tenantStats[i].switchStatus); // 租户状态
    }

    u8 branchCount = switchModule.onlineCount;
    SetOneByteData(branchCount); // 分路数量

    if (branchCount > BRANCH_MAX_NUM)
        branchCount = BRANCH_MAX_NUM;

    for (u8 i = 0; i < branchCount; i++) {
        u8 slotAddr = switchModule.onlineIndexMap[i];
        SetOneByteData(switchModule.moduleStates[slotAddr - 1].statusWord.bits.allOn);
        SetOneByteData(switchModule.moduleStates[slotAddr - 1].statusWord.bits.allOn);
        SetOneByteData(switchModule.moduleStates[slotAddr - 1].slotAddr); // 分路槽位号
    }

    SetDataLen(m_sdatlen);
    Set1363Packet();
}

void CYDT1363::set5644F(void)
{
    SetOneByteData(m_dataflag);
    SetOneByteData(TENANT_MAX_NUM);

    u8 count = TENANT_MAX_NUM;
    if (count > TENANT_MAX_NUM)
        count = TENANT_MAX_NUM;

    u8 tenantMap[TENANT_MAX_NUM] = {2, 3, 4, 5, 6, 7, 8}; // 租户映射数组
    for (u8 i = 0; i < count; i++) {
        SetOneByteData(tenantMap[i]); // 租户名称类型
        SetOneByteData(!switchModule.tenantStats[i].switchStatus); // 租户状态
    }

    u8 branchCount = switchModule.onlineCount;
    SetOneByteData(branchCount); // 分路数量

    if (branchCount > BRANCH_MAX_NUM)
        branchCount = BRANCH_MAX_NUM;

    for (u8 i = 0; i < branchCount; i++) {
        u8 slotAddr = switchModule.onlineIndexMap[i];
        SetOneByteData(switchModule.moduleStates[slotAddr - 1].statusWord.bits.allOn);
        SetOneByteData(switchModule.moduleStates[slotAddr - 1].statusWord.bits.allOn);
        // 断电原因
        u8 powerOffReason = 0;
        if(switchModule.moduleStates[slotAddr - 1].powerOffFlags.bits.isTimePowerOffRunning)
        {
            powerOffReason = 0x01; // 时间下电
        } else if (switchModule.moduleStates[slotAddr - 1].powerOffFlags.bits.isEnergyPowerOffRunning) {
            powerOffReason = 0x02; // 电量下电
        } else if (switchModule.moduleStates[slotAddr - 1].powerOffFlags.bits.isVoltagePowerOffRunning) {
            powerOffReason = 0x03; // 电压下电
        } else if (switchModule.moduleStates[slotAddr - 1].powerOffFlags.bits.isScheduledPowerOffRunning) {
            powerOffReason = 0x04; // 定时下电
        } else if (switchModule.moduleStates[slotAddr - 1].powerOffFlags.bits.isExemptPowerOffRunning) {
            powerOffReason = 0x05; // 免责下电
        } else if (switchModule.moduleStates[slotAddr - 1].alarmFlags.overcurrentTrip) {
            powerOffReason = 0x07; // 手动下电
        } else if (switchModule.moduleStates[slotAddr - 1].statusWord.bits.rentAuthorization == 0) {
            powerOffReason = 0x09; // 未授权下电
        }
        SetOneByteData(powerOffReason); // 分路断电原因
        SetOneByteData(switchModule.moduleStates[slotAddr - 1].alarmFlags.overcurrentAlarm);
        u8 switchFault = 0;
        if(switchModule.moduleStates[slotAddr - 1].isCommunicationFailed)
        {
            switchFault = 0x01; // 通信故障
        } 
        // else if (switchModule.moduleStates[slotAddr - 1].isPowerOff) {
        //     switchFault = 0x02; // 执行单元故障
        // } 
        else if (switchModule.moduleStates[slotAddr - 1].alarmFlags.overcurrentTrip) {
            switchFault = 0x03; // 过流故障
        }
        SetOneByteData(switchFault);
        SetOneByteData(switchModule.moduleStates[slotAddr - 1].slotAddr); // 分路槽位号
    }

    SetDataLen(m_sdatlen);
    Set1363Packet();
}

void CYDT1363::set5645F(void)
{
    u8 cmdType = 0;

    // 获取commandType
    AsciitoHex(&cmdType, &m_recvdata[0]);
    u8 branch = cmdType >> 4;
    if (branch < 1 || branch > BRANCH_MAX_NUM) {
        ReturnVailData(6); // 无效命令
        return;
    }

    u8 setType = cmdType & 0x0F;

    if (setType == 0x0E || setType == 0x01)
        branch += 15;

    BranchControlStatus controlType = BRANCH_ON;

    if (setType == 0x00 || setType == 0x0E)
        controlType = BRANCH_ON;
    else if (setType == 0x01 || setType == 0x0F)
        controlType = BRANCH_OFF;

    // branch 第几个分路
    // controlType 控制状态
    // Order5645Data.branchArray[branch - 1] = controlType;
	// u8 slotAddr = switchModule.onlineIndexMap[branch - 1];
	bool turnOn = controlType == BRANCH_ON ? true : false;
	SendCommandToQueue(branch, FUNC_CODE_SET_USER_PARAM, 
                            SWITCH_CONTROL_REGISTER, 1, DATA_U16, turnOn ? 0x00AA : 0x0033);
    SetDataLen(m_sdatlen);
    Set1363Packet();
}

void CYDT1363::set5647F(void)
{
    u8 count = switchModule.onlineCount;
    SetOneByteData(count);

    if (count > BRANCH_MAX_NUM)
        count = BRANCH_MAX_NUM;

    for (u8 i = 0; i < count; i++) {
        u8 slotAddress = switchModule.onlineIndexMap[i];
        SetOneByteData(0x01); // 控制模式
        SetOneByteData(switchModule.moduleConfig[slotAddress - 1].powerOffMode); // 备电类型
        SetTwoByteData(switchModule.moduleConfig[slotAddress - 1].powerOffTime); // 备电时长
        SetFourByteDataInterger(switchModule.moduleConfig[slotAddress - 1].powerOffEnergy); // 备电电量
        SetTwoByteData(switchModule.moduleConfig[slotAddress - 1].powerOffVoltage / 10); // 备电电压
        SetOneByteData(switchModule.moduleConfig[slotAddress - 1].branchUser); // 分路名称
        SetOneByteData(0x01); // 油服务
        SetTwoByteData(switchModule.moduleConfig[slotAddress - 1].overCurrentAlarm / 10); // 分路过流告警值
        SetOneByteData(switchModule.moduleConfig[slotAddress - 1].authorized); // 分路授权状态
        SetOneByteData(switchModule.moduleStates[slotAddress - 1].slotAddr); // 分路槽位号
    }

    SetDataLen(m_sdatlen);
    Set1363Packet();
}

void CYDT1363::set5649F(void)
{
    u8 cmdGroup = 0, cmdType = 0;
    u8 singleByteData = 0;
    u16 twoByteData   = 0;
    AsciitoHex(&cmdGroup, &m_recvdata[0]);
    if (cmdGroup < 1 || cmdGroup > MAX_MODULES) {
        ReturnVailData(6); // 无效命令
        return;
    }

    u8 moduleIndex = cmdGroup - 1;
    ModuleConfig& moduleSetting = switchModule.moduleConfig[moduleIndex];

    AsciitoHex(&cmdType, &m_recvdata[2]);

    if (cmdType < BRANCH_CONTROL_MODE || cmdType > AUTH_STATE) {
        ReturnVailData(6); // 无效命令
        return;
    }

    switch (cmdType) {
        case BRANCH_CONTROL_MODE: {
            AsciitoHex(&singleByteData, &m_recvdata[4]);
            if (singleByteData > BRANCH_CONTROL_MANUAL_TO_AUTO) {
                ReturnVailData(6); // 无效命令
                return;
            }

            Order5649Data.branchSetArray[moduleIndex].controlMode = (BranchControlMode)singleByteData;
        } break;
        case BRANCH_RESERVE_TYPE: {
            AsciitoHex(&singleByteData, &m_recvdata[4]);
            if (singleByteData > VOLTAGE_OFF) {
                ReturnVailData(6); // 无效命令
                return;
            }

            // Order5649Data.branchSetArray[cmdGroup - 1].reserveType = (BranchReserveType)singleByteData;
			switchModule.moduleConfig[moduleIndex].powerOffMode = (PoweroffMode)singleByteData; // 更新分路备电类型
            size_t offset = MODULE_CONFIG_OFFSET(moduleIndex, powerOffMode);
            pgh5270->writeI2C(SWITCH_PARA_ADDRESS + offset, (u8*)&moduleSetting.powerOffMode, sizeof(moduleSetting.powerOffMode));
        } break;
        case DC_RESERVE_TIME: {
            AsciitoHex16(&twoByteData, &m_recvdata[4]);
            // Order5649Data.branchSetArray[cmdGroup - 1].dcReserveTime = twoByteData;
			switchModule.moduleConfig[moduleIndex].powerOffTime = twoByteData; // 更新分路备电时长
            size_t offset = MODULE_CONFIG_OFFSET(moduleIndex, powerOffTime);
            pgh5270->writeI2C(SWITCH_PARA_ADDRESS + offset, (u8*)&moduleSetting.powerOffTime, sizeof(moduleSetting.powerOffTime));
        } break;
        case DC_RESERVE_ELEC: {
            u32 elec = 0;
            AsciitoHex16(&twoByteData, &m_recvdata[4]);
            elec = twoByteData << 16;

            AsciitoHex16(&twoByteData, &m_recvdata[8]);
            elec |= twoByteData;

            if (elec > 100000)
            {
                ReturnVailData(6); // 无效命令
                return;
            }

            // Order5649Data.branchSetArray[cmdGroup - 1].dcReserveTime = elec;
			switchModule.moduleConfig[moduleIndex].powerOffEnergy = elec; // 更新分路备电电量
            size_t offset = MODULE_CONFIG_OFFSET(moduleIndex, powerOffEnergy);
            pgh5270->writeI2C(SWITCH_PARA_ADDRESS + offset, (u8*)&moduleSetting.powerOffEnergy, sizeof(moduleSetting.powerOffEnergy));
        } break;
        case DC_RESERVE_VOLTAGE: {
            AsciitoHex16(&twoByteData, &m_recvdata[4]);
            if (twoByteData > 1000)
            {
                ReturnVailData(6); // 无效命令
                return;
            }

            // Order5649Data.branchSetArray[cmdGroup - 1].dcReserveVoltage = twoByteData;
			switchModule.moduleConfig[moduleIndex].powerOffVoltage = twoByteData * 10; // 更新分路备电电压
            size_t offset = MODULE_CONFIG_OFFSET(moduleIndex, powerOffVoltage);
            pgh5270->writeI2C(SWITCH_PARA_ADDRESS + offset, (u8*)&moduleSetting.powerOffVoltage, sizeof(moduleSetting.powerOffVoltage));
        } break;
        case BRANCH_NAME: {
            AsciitoHex(&singleByteData, &m_recvdata[4]);
            if (singleByteData > CUSTOM)
            {
                ReturnVailData(6); // 无效命令
                return;
            }

            // Order5649Data.branchSetArray[cmdGroup - 1].branchName = (BranchEnum)singleByteData;
			switchModule.moduleConfig[moduleIndex].branchUser = (BranchUserType)singleByteData; // 更新分路名称
            size_t offset = MODULE_CONFIG_OFFSET(moduleIndex, branchUser);
            pgh5270->writeI2C(SWITCH_PARA_ADDRESS + offset, (u8*)&moduleSetting.branchUser, sizeof(moduleSetting.branchUser));
        } break;
        case OIL_SERVICE: {
            AsciitoHex(&singleByteData, &m_recvdata[4]);
            if (singleByteData > OIL_SERVICE_PURCHASED)
            {
                ReturnVailData(6); // 无效命令
                return;
            }

            Order5649Data.branchSetArray[moduleIndex].oilService = (OilServiceEnum)singleByteData;
        } break;
        case OVER_CURRENT_ALARM: {
            AsciitoHex16(&twoByteData, &m_recvdata[4]);
            if (twoByteData < 10 || twoByteData > 1000)
            {
                ReturnVailData(6); // 无效命令
                return;
            }

            // Order5649Data.branchSetArray[cmdGroup - 1].overCurrentAlarm = twoByteData;
			switchModule.moduleConfig[moduleIndex].overCurrentAlarm = twoByteData * 10; // 更新分路过流告警值

			// 发送到分路
			// u8 slotAddr = switchModule.onlineIndexMap[cmdGroup - 1];
			SendCommandToQueue(cmdGroup, FUNC_CODE_SET_USER_PARAM, 
							OVERCURRENT_ALARM_THRESHOLD, 1, DATA_U16, twoByteData * 10);
        } break;
        case AUTH_STATE: {
            AsciitoHex(&singleByteData, &m_recvdata[4]);
            if (singleByteData != AUTH_UNAUTHORIZED && singleByteData != AUTH_AUTHORIZED)
            {
                ReturnVailData(6); // 无效命令
                return;
            }

            // Order5649Data.branchSetArray[cmdGroup - 1].authState = (AuthStateEnum)singleByteData;
			switchModule.moduleConfig[moduleIndex].authorized = singleByteData; // 更新分路授权状态
			// u8 slotAddr = switchModule.onlineIndexMap[cmdGroup - 1];
			SendCommandToQueue(cmdGroup, FUNC_CODE_SET_USER_PARAM, 
                              AUTHORIZE_REGISTER, 1, DATA_U16, singleByteData ? 0x0100 : 0x0000);
                              
            size_t offset = MODULE_CONFIG_OFFSET(moduleIndex, authorized);
            pgh5270->writeI2C(SWITCH_PARA_ADDRESS + offset, (u8*)&moduleSetting.authorized, sizeof(moduleSetting.authorized));

			// 如果授权状态为未授权，则关闭分路
			// if (singleByteData == AUTH_UNAUTHORIZED) {
			// 	Order5645Data.branchArray[cmdGroup - 1] = BRANCH_OFF;
			// }
        } break;
        default:
            break;
    }

    SetDataLen(m_sdatlen);
    Set1363Packet();
}

void CYDT1363::set564DF(void)	
{
    SetTwoByteData(gTimer.year);
    SetOneByteData(gTimer.mon);
    SetOneByteData(gTimer.day);
    SetOneByteData(gTimer.hour);
    SetOneByteData(gTimer.min);
    SetOneByteData(gTimer.sec);

    SetDataLen(m_sdatlen);
    Set1363Packet();
}

bool CYDT1363::checkSetDateTime(u16 *year, u8 *month, u8 *day)
{
    AsciitoHex16(year, &m_recvdata[0]);
    if (*year < 2000 || *year > 2099) {
        ReturnVailData(6); // 无效命令
        return false;
    }

    AsciitoHex(month, &m_recvdata[4]);
    if (*month < 1 || *month > 12) {
        ReturnVailData(6); // 无效命令
        return false;
    }

    AsciitoHex(day, &m_recvdata[6]);
    if (*day < 1 || *day > 31) {
        ReturnVailData(6); // 无效命令
        return false;
    }

    return true;
}

bool CYDT1363::checkSetTime(u8 *hour, u8 *minute, u8 *sec)
{
    AsciitoHex(hour, &m_recvdata[6]);
    if (*hour > 24) {
        ReturnVailData(6); // 无效命令
        return false;
    }

    AsciitoHex(minute, &m_recvdata[8]);
    if (*minute > 60) {
        ReturnVailData(6); // 无效命令
        return false;
    }

    AsciitoHex(sec, &m_recvdata[10]);
    if (*sec > 60) {
        ReturnVailData(6); // 无效命令
        return false;
    }

    return true;
}

void CYDT1363::set564EF(void)	// 设定设备时间
{
    u16 recYear  = 0;
    u8 recMonth  = 0;
    u8 recDay    = 0;
    u8 recHour   = 0;
    u8 recMinute = 0;
    u8 recSecond = 0;

    if (!(checkSetDateTime(&recYear, &recMonth, &recDay))) {
        ReturnVailData(6); // 无效命令
        return;
    }

    if (!(checkSetTime(&recHour, &recMinute, &recSecond))) {
        ReturnVailData(6); // 无效命令
        return;
    }

	RTC_Set(recYear, recMonth, recDay, recHour, recMinute, recSecond); // 设置RTC时间

	SetDataLen(m_sdatlen);
    Set1363Packet();
}

void CYDT1363::set564FF(void)
{
    SetDataLen(m_sdatlen);
    Set1363Packet();
}

void CYDT1363::set5651F(void)	// 获取设备厂家信息
{
    for (u8 i = 0; i < DEVICE_NAME_BYTES; i++) {
		// if(Order5651Data.deviceName[i] == '\0')
		// 	break;
        SetOneByteData(Order5651Data.deviceName[i]);
    }

    for (u8 i = 0; i < DEVICE_TYPE_BYTES; i++) {
		// if(Order5651Data.deviceType[i] == '\0')
		// 	break;
        SetOneByteData(Order5651Data.deviceType[i]);
    }

    for (u8 i = 0; i < SOFTWARE_VERSION_BYTES; i++) {
		// if(Order5651Data.softWareVersion[i] == '\0')
		// 	break;
        SetOneByteData(Order5651Data.softWareVersion[i]);
    }

    for (u8 i = 0; i < MANUFACTURER; i++) {
		// if(Order5651Data.manufacturer[i] == '\0')
		// 	break;
        SetOneByteData(Order5651Data.manufacturer[i]);
    }

    SetDataLen(m_sdatlen);
    Set1363Packet();
}

void CYDT1363::set5652F(void) // 获取设备地址
{
    SetOneByteData(Order5652Data.deviceType);
    SetOneByteData(Order5652Data.softWareVersion);
    SetOneByteData(Order5652Data.manufacturerCode);

    SetDataLen(m_sdatlen);
    Set1363Packet();
}

void CYDT1363::set5680F(void) // 获取基站差异化备电设备历史数据记录
{
    // 获取数据长度Length
    if (m_datlen != 1 || m_datlen != 3)
    {
        ReturnVailData(6); // 无效命令
        return;
    }

    u8 commandGroup = 0;
    u16 dataNum     = 0;

    if (m_datlen == 1) {
        AsciitoHex(&commandGroup, &m_recvdata[0]);
    } else {
        AsciitoHex(&commandGroup, &m_recvdata[0]);
        AsciitoHex16(&dataNum, &m_recvdata[0]);
    }
    if(commandGroup == 0XFF) {
        for(u8 i = 0; i < dataNum; i++) {
            SetOneByteData(commandGroup);
            SetTwoByteData(i); // 数据条数
            SetTwoByteData(gTimer.year);
            SetOneByteData(gTimer.mon);
            SetOneByteData(gTimer.day);
            SetOneByteData(gTimer.hour);
            SetOneByteData(gTimer.min);
            SetOneByteData(gTimer.sec);
            SetTwoByteData(0x0005); // 记录原因
            SetOneByteData(0x00); // 基站供电类型
            SetOneByteData(switchModule.moduleConfig[0].branchUser); // 分路名称
            SetTwoByteData(switchModule.moduleStates[0].powerFailureDuration); // 分路已备电时长
            SetFourByteDataInterger(switchModule.moduleStates[0].powerFailureEnergyOut); // 分路已备电电量
            SetTwoByteData(switchModule.moduleStates[0].voltage); // 分路电压
        }
    }
    else {
        SetOneByteData(commandGroup);
        SetTwoByteData(1); // 数据条数 1
        SetTwoByteData(gTimer.year);
        SetOneByteData(gTimer.mon);
        SetOneByteData(gTimer.day);
        SetOneByteData(gTimer.hour);
        SetOneByteData(gTimer.min);
        SetOneByteData(gTimer.sec);
        SetTwoByteData(0x0005); // 记录原因
        SetOneByteData(0x00); // 基站供电类型
        SetOneByteData(switchModule.moduleConfig[0].branchUser); // 分路名称
        SetTwoByteData(switchModule.moduleStates[0].powerFailureDuration); // 分路已备电时长
        SetFourByteDataInterger(switchModule.moduleStates[0].powerFailureEnergyOut); // 分路已备电电量
        SetTwoByteData(switchModule.moduleStates[0].voltage); // 分路电压
    }

    SetDataLen(m_sdatlen);
    Set1363Packet();
}

void CYDT1363::set5681F(void) // 获取系统状态数据
{
    u8 faultCode = 0;
    if(sensorWarning.sensor_AI1_Fault || sensorWarning.sensor_AI2_Fault || sensorWarning.sensor_AI3_Fault) {
       faultCode = 0x01; // 有故障
    } else {
        faultCode = 0x00; // 无故障
    }
    SetOneByteData(faultCode);
    SetOneByteData((u8)switchModule.powerSource); // 供电类型
    
    u16 AI1Voltage = 0, AI2Voltage = 0, AI3Voltage = 0;
    if(sensorWarning.sensor_AI1_PowerOff)
        AI1Voltage = 250; // AI1分路断电
    else if(!sensorWarning.sensor_AI1_Fault && 
    !sensorWarning.sensor_AI1_PowerOff && 
    !sensorWarning.noSensor_AI1_Or_Fault) {
        AI1Voltage = 500; // AI1分路正常
    }
    SetTwoByteData(AI1Voltage);
    if(sensorWarning.sensor_AI2_PowerOff)
        AI2Voltage = 250; // AI2分路断电
    else if(!sensorWarning.sensor_AI2_Fault && 
    !sensorWarning.sensor_AI2_PowerOff && 
    !sensorWarning.noSensor_AI2_Or_Fault) {
        AI2Voltage = 500; // AI2分路正常
    }
    SetTwoByteData(AI2Voltage);
    if(sensorWarning.sensor_AI3_PowerOff)
        AI3Voltage = 250; // AI3分路断电
    else if(!sensorWarning.sensor_AI3_Fault &&
    !sensorWarning.sensor_AI3_PowerOff &&
    !sensorWarning.noSensor_AI3_Or_Fault) {
        AI3Voltage = 500; // AI3分路正常
    }
    SetTwoByteData(AI3Voltage);

    SetDataLen(m_sdatlen);
    Set1363Packet();
}

bool CYDT1363::CheckBranchTimingSetPara(u8 *branchNum, u8 *timeSlot, u8 *controlType)
{
    AsciitoHex(branchNum, &m_recvdata[0]);
    if (*branchNum < 1 || *branchNum > BRANCH_MAX_NUM) {
        ReturnVailData(6); // 无效命令
        return false;
    }
    AsciitoHex(timeSlot, &m_recvdata[2]);
    if (*timeSlot < 1 || *timeSlot > BRANCH_TIME_PERIOD_NUM) {
        ReturnVailData(6); // 无效命令
        return false;
    }

    // 控制类型
    if( *controlType == 0)
    {
    }
    else {
        AsciitoHex(controlType, &m_recvdata[4]);
        if (*controlType != BRANCH_CLOSE && *controlType != BRANCH_OPEN && *controlType != PERIOD_START && *controlType != PERIOD_END)
        {
            ReturnVailData(6); // 无效命令
            return false;
        }
    }
    
    return true;
}

bool CYDT1363::CheckBranchExemptionSetPara(u8 *branchNum, u8 *timeSlot, u8 *controlType)
{
    AsciitoHex(branchNum, &m_recvdata[0]);
    if (*branchNum < 1 || *branchNum > BRANCH_MAX_NUM) {
        ReturnVailData(6); // 无效命令
        return false;
    }

    AsciitoHex(timeSlot, &m_recvdata[2]);
    if (*timeSlot < 1 || *timeSlot > BRANCH_EXEMPTION_NUM) {
        ReturnVailData(6); // 无效命令
        return false;
    }

    AsciitoHex(controlType, &m_recvdata[4]);
    if (*controlType != PERIOD_END && *controlType != PERIOD_START) {
        ReturnVailData(6); // 无效命令
        return false;
    }

    return true;
}

void CYDT1363::set5682F(void) // 获取分路定时时段参数
{
    u8 recBranchNumber = 0;
    u8 recTimeSlot     = 0;
    u8 controlType     = 3;

    if (!CheckBranchTimingSetPara(&recBranchNumber, &recTimeSlot, &controlType))
        return;

    SetOneByteData(recBranchNumber); // 分路号
    SetOneByteData(recTimeSlot);     // 时段号
    SetOneByteData(controlType);     // 控制类型

    u8 index = recBranchNumber - 1;
    u8 periodIndex = recTimeSlot - 1;
    if(controlType == PERIOD_START) {
        SetOneByteData(switchModule.moduleConfig[index].scheduledPowerOffPeriods[periodIndex].start.hour); // 开始时间时
        SetOneByteData(switchModule.moduleConfig[index].scheduledPowerOffPeriods[periodIndex].start.minute); // 开始时间分
        SetOneByteData(switchModule.moduleConfig[index].scheduledPowerOffPeriods[periodIndex].start.second); // 开始时间秒
    } else if(controlType == PERIOD_END) {
        SetOneByteData(switchModule.moduleConfig[index].scheduledPowerOffPeriods[periodIndex].end.hour); // 结束时间时
        SetOneByteData(switchModule.moduleConfig[index].scheduledPowerOffPeriods[periodIndex].end.minute); // 结束时间分
        SetOneByteData(switchModule.moduleConfig[index].scheduledPowerOffPeriods[periodIndex].end.second); // 结束时间秒
    }

    SetDataLen(m_sdatlen);
    Set1363Packet();
}

void CYDT1363::set5683F(void) // 设置分路定时时段参数
{
    u8 recBranchNumber   = 0;
    u8 recTimePeriodSlot = 0;
    u8 recControlData    = 3;

    u8 recHour = 0, recMinute = 0, recSecond = 0;

    if (!CheckBranchTimingSetPara(&recBranchNumber, &recTimePeriodSlot, &recControlData))
        return;

    u8 moduleIndex = recBranchNumber - 1;
    u8 periodIndex = recTimePeriodSlot - 1;
    SchedulePeriod& moduleSetting = switchModule.moduleConfig[moduleIndex].scheduledPowerOffPeriods[periodIndex];

    if (!checkSetTime(&recHour, &recMinute, &recSecond))
        return;

    // Order5682Data.getBranchTimingArray[recBranchNumber - 1].branchTimingParaArray[recTimePeriodSlot - 1].control      = (PeriodControlType)recControlData;
	if(recControlData == PERIOD_START) {
		// Order5682Data.getBranchTimingArray[recBranchNumber - 1].branchTimingParaArray[recTimePeriodSlot - 1].startTime.hour   = recHour;
		// Order5682Data.getBranchTimingArray[recBranchNumber - 1].branchTimingParaArray[recTimePeriodSlot - 1].startTime.minute = recMinute;
		// Order5682Data.getBranchTimingArray[recBranchNumber - 1].branchTimingParaArray[recTimePeriodSlot - 1].startTime.second = recSecond;

		moduleSetting.start.hour   = recHour;
		moduleSetting.start.minute = recMinute;
		moduleSetting.start.second = recSecond;
        moduleSetting.startTime = recHour * 60 + recMinute; // 计算时段开始时间
        size_t offset = MODULE_CONFIG_OFFSET(moduleIndex, scheduledPowerOffPeriods) + periodIndex * sizeof(SchedulePeriod);
        pgh5270->writeI2C(SWITCH_PARA_ADDRESS + offset, (u8*)&moduleSetting, 
        sizeof(moduleSetting));
	}
	else if(recControlData == PERIOD_END) {
		// Order5682Data.getBranchTimingArray[recBranchNumber - 1].branchTimingParaArray[recTimePeriodSlot - 1].endTime.hour   = recHour;
		// Order5682Data.getBranchTimingArray[recBranchNumber - 1].branchTimingParaArray[recTimePeriodSlot - 1].endTime.minute = recMinute;
		// Order5682Data.getBranchTimingArray[recBranchNumber - 1].branchTimingParaArray[recTimePeriodSlot - 1].endTime.second = recSecond;

		moduleSetting.end.hour   = recHour;
		moduleSetting.end.minute = recMinute;
		moduleSetting.end.second = recSecond;
        moduleSetting.endTime = recHour * 60 + recMinute; // 计算时段结束时间
        size_t offset = MODULE_CONFIG_OFFSET(moduleIndex, scheduledPowerOffPeriods);
        pgh5270->writeI2C(SWITCH_PARA_ADDRESS + offset, (u8*)&moduleSetting, 
        sizeof(moduleSetting));
	}
	
    SetOneByteData(recBranchNumber);             // 分路编号
    SetOneByteData(recTimePeriodSlot);           // 时段编号
    SetOneByteData((ControlType)recControlData); // 控制状态

    SetDataLen(m_sdatlen);
    Set1363Packet();
}

void CYDT1363::set5684F(void) // 获取分路定时功能状态
{
    u8 recBranchNumber   = 0;
    u8 recTimePeriodSlot = 0;
    u8 recControlData    = 0;

    if (!CheckBranchTimingSetPara(&recBranchNumber, &recTimePeriodSlot, &recControlData))
        return;

    SetOneByteData(recBranchNumber); // 分路号

    u8 index = recBranchNumber - 1;
	// u8 slotAddr = switchModule.onlineIndexMap[index];

    SetOneByteData(recTimePeriodSlot);                                                                              // 时段号
    // SetOneByteData(Order5682Data.getBranchTimingArray[index].branchTimingParaArray[recTimePeriodSlot - 1].control); // 控制类型
	SetOneByteData(switchModule.moduleConfig[index].scheduledPowerOffPeriods[recTimePeriodSlot - 1].isActive);   // 控制类型

    SetDataLen(m_sdatlen);
    Set1363Packet();
}

void CYDT1363::set5685F(void) // 设置分路定时功能状态
{
    u8 recBranchNumber   = 0;
    u8 recTimePeriodSlot = 0;
    u8 recControlData    = 3;

    if (!CheckBranchTimingSetPara(&recBranchNumber, &recTimePeriodSlot, &recControlData))
        return;

    u8 branchIndex                                                                                 = recBranchNumber - 1;
    u8 timePeriodIndex                                                                             = recTimePeriodSlot - 1;
    // Order5682Data.getBranchTimingArray[branchIndex].branchTimingParaArray[timePeriodIndex].control = (ControlType)recControlData;

	// u8 slotAddr = switchModule.onlineIndexMap[branchIndex];
	// 开启定时功能，需要将同一个定时时段的开通和关闭时间设置为不一样数据，否则无法开启
	if (switchModule.moduleConfig[branchIndex].scheduledPowerOffPeriods[timePeriodIndex].startTime ==
    switchModule.moduleConfig[branchIndex].scheduledPowerOffPeriods[timePeriodIndex].endTime) {
	}
	else {
		switchModule.moduleConfig[branchIndex].scheduledPowerOffPeriods[timePeriodIndex].isActive = recControlData;
        size_t offset = MODULE_CONFIG_OFFSET(branchIndex, scheduledPowerOffPeriods) + timePeriodIndex * sizeof(SchedulePeriod);
        pgh5270->writeI2C(SWITCH_PARA_ADDRESS + offset, (u8*)&switchModule.moduleConfig[branchIndex].scheduledPowerOffPeriods[timePeriodIndex].isActive, 
        sizeof(switchModule.moduleConfig[branchIndex].scheduledPowerOffPeriods[timePeriodIndex].isActive));
    }
    SetOneByteData(recBranchNumber);             // 分路编号
    SetOneByteData(recTimePeriodSlot);           // 时段编号
    SetOneByteData(switchModule.moduleConfig[branchIndex].scheduledPowerOffPeriods[timePeriodIndex].isActive); // 控制状态

    SetDataLen(m_sdatlen);
    Set1363Packet();
}

void CYDT1363::set5686F(void) // 获取分路免责时段参数
{
    u8 recBranchNumber   = 0;
    u8 recTimePeriodSlot = 0;
    u8 recControlData    = 3;

    if (!CheckBranchTimingSetPara(&recBranchNumber, &recTimePeriodSlot, &recControlData))
        return;

    SetOneByteData(recBranchNumber); // 分路号
    SetOneByteData(recTimePeriodSlot);  // 时段号
    SetOneByteData(recControlData); 	// 控制类型

    u8 index = recBranchNumber - 1;
    u8 periodIndex = recTimePeriodSlot - 1;
    if (recControlData == PERIOD_START) {
        SetOneByteData(switchModule.moduleConfig[index].exemptPowerOffPeriods[periodIndex].start.hour);   // 开始时间时
        SetOneByteData(switchModule.moduleConfig[index].exemptPowerOffPeriods[periodIndex].start.minute); // 开始时间分
        SetOneByteData(switchModule.moduleConfig[index].exemptPowerOffPeriods[recTimePeriodSlot].start.second); // 开始时间秒
    } else if (recControlData == PERIOD_END) {
        SetOneByteData(switchModule.moduleConfig[index].exemptPowerOffPeriods[periodIndex].end.hour);   // 结束时间时
        SetOneByteData(switchModule.moduleConfig[index].exemptPowerOffPeriods[periodIndex].end.minute); // 结束时间分
        SetOneByteData(switchModule.moduleConfig[index].exemptPowerOffPeriods[periodIndex].end.second); // 结束时间秒
    }

    SetDataLen(m_sdatlen);
    Set1363Packet();
}

void CYDT1363::set5687F(void) // 设置分路免责时段参数
{
    u8 recBranchNumber   = 0;
    u8 recTimePeriodSlot = 0;
    u8 recControlData    = 3;

    u8 recHour = 0, recMinute = 0, recSecond = 0;

    if (!CheckBranchTimingSetPara(&recBranchNumber, &recTimePeriodSlot, &recControlData))
        return;

    if (!(checkSetTime(&recHour, &recMinute, &recSecond)))
        return;

    u8 moduleIndex = recBranchNumber - 1;
    u8 periodIndex = recTimePeriodSlot - 1;
    SchedulePeriod& moduleSetting = switchModule.moduleConfig[moduleIndex].exemptPowerOffPeriods[periodIndex];
    // Order5688Data.getBranchExemptionArray[branchIndex].branchExemptionParaArray[timePeriodIndex].control      = (PeriodControlType)recControlData;

	// 分路号、时段号、控制状态
	if(recControlData == PERIOD_START) {
		// Order5688Data.getBranchExemptionArray[branchIndex].branchExemptionParaArray[timePeriodIndex].startTime.hour   = recHour;
		// Order5688Data.getBranchExemptionArray[branchIndex].branchExemptionParaArray[timePeriodIndex].startTime.minute = recMinute;
		// Order5688Data.getBranchExemptionArray[branchIndex].branchExemptionParaArray[timePeriodIndex].startTime.second = recSecond;

		moduleSetting.start.hour = recHour;
		moduleSetting.start.minute = recMinute;
		moduleSetting.start.second = recSecond;
        moduleSetting.startTime = recHour * 60 + recMinute; // 计算时段开始时间
        size_t offset = MODULE_CONFIG_OFFSET(moduleIndex, exemptPowerOffPeriods) + periodIndex * sizeof(SchedulePeriod);
        pgh5270->writeI2C(SWITCH_PARA_ADDRESS + offset, (u8*)&moduleSetting, 
        sizeof(moduleSetting));
	}
	else if(recControlData == PERIOD_END) {
		// Order5688Data.getBranchExemptionArray[branchIndex].branchExemptionParaArray[timePeriodIndex].endTime.hour   = recHour;
		// Order5688Data.getBranchExemptionArray[branchIndex].branchExemptionParaArray[timePeriodIndex].endTime.minute = recMinute;
		// Order5688Data.getBranchExemptionArray[branchIndex].branchExemptionParaArray[timePeriodIndex].endTime.second = recSecond;

		moduleSetting.end.hour = recHour;
		moduleSetting.end.minute = recMinute;
		moduleSetting.end.second = recSecond;
        moduleSetting.endTime = recHour * 60 + recMinute; // 计算时段结束时间
        size_t offset = MODULE_CONFIG_OFFSET(moduleIndex, exemptPowerOffPeriods) + periodIndex * sizeof(SchedulePeriod);
        pgh5270->writeI2C(SWITCH_PARA_ADDRESS + offset, (u8*)&moduleSetting, 
        sizeof(moduleSetting));
	}
	SetOneByteData(recBranchNumber);   // 分路号
    SetOneByteData(recTimePeriodSlot); // 时段号
    SetOneByteData(recControlData);    // 控制类型

    SetDataLen(m_sdatlen);
    Set1363Packet();
}

void CYDT1363::set5688F(void) // 获取分路免责时段功能状态
{
    u8 recBranchNumber   = 0;
    u8 recTimePeriodSlot = 0;
    u8 recControlData    = 0;

    if (!CheckBranchTimingSetPara(&recBranchNumber, &recTimePeriodSlot, &recControlData))
        return;

    u8 branchIndex     = recBranchNumber - 1;
    u8 timePeriodIndex = recTimePeriodSlot - 1;

	// u8 slotAddr = switchModule.onlineIndexMap[branchIndex];

    SetOneByteData(recBranchNumber);                                                                                      // 分路编号
    SetOneByteData(recTimePeriodSlot);                                                                                    // 时段编号
	SetOneByteData(switchModule.moduleConfig[branchIndex].exemptPowerOffPeriods[timePeriodIndex].isActive); // 控制状态

    SetDataLen(m_sdatlen);
    Set1363Packet();
}

void CYDT1363::set5689F(void) // 设置分路免责时段功能状态
{
    u8 recBranchNumber   = 0;
    u8 recTimePeriodSlot = 0;
    u8 recControlData    = 3;

    if (!CheckBranchTimingSetPara(&recBranchNumber, &recTimePeriodSlot, &recControlData))
        return;

    u8 branchIndex     = recBranchNumber - 1;
    u8 timePeriodIndex = recTimePeriodSlot - 1;

	// u8 slotAddr = switchModule.onlineIndexMap[branchIndex];

	// 开启免责功能，需要将同一个免责时段的开通和关闭时间设置为不一样数据，否则无法开启
	// if (switchModule.moduleConfig[slotAddr - 1].exemptPowerOffPeriods[timePeriodIndex].start.hour == 
	// 	switchModule.moduleConfig[slotAddr - 1].exemptPowerOffPeriods[timePeriodIndex].end.hour &&
	// 	switchModule.moduleConfig[slotAddr - 1].exemptPowerOffPeriods[timePeriodIndex].start.minute == 
	// 	switchModule.moduleConfig[slotAddr - 1].exemptPowerOffPeriods[timePeriodIndex].end.minute &&
	// 	switchModule.moduleConfig[slotAddr - 1].exemptPowerOffPeriods[timePeriodIndex].start.second == 
	// 	switchModule.moduleConfig[slotAddr - 1].exemptPowerOffPeriods[timePeriodIndex].end.second) {
	// }
    if (switchModule.moduleConfig[branchIndex].exemptPowerOffPeriods[timePeriodIndex].startTime ==
        switchModule.moduleConfig[branchIndex].exemptPowerOffPeriods[timePeriodIndex].endTime) {
	}
	else {
		switchModule.moduleConfig[branchIndex].exemptPowerOffPeriods[timePeriodIndex].isActive = recControlData;
        size_t offset = MODULE_CONFIG_OFFSET(branchIndex, exemptPowerOffPeriods) + timePeriodIndex * sizeof(SchedulePeriod);
        pgh5270->writeI2C(SWITCH_PARA_ADDRESS + offset, (u8*)&switchModule.moduleConfig[branchIndex].exemptPowerOffPeriods[timePeriodIndex], 
        sizeof(switchModule.moduleConfig[branchIndex].exemptPowerOffPeriods[timePeriodIndex]));
    }
    SetOneByteData(recBranchNumber);                                                                                      // 分路编号
    SetOneByteData(recTimePeriodSlot);                                                                                    // 时段编号
    SetOneByteData(switchModule.moduleConfig[branchIndex].exemptPowerOffPeriods[timePeriodIndex].isActive); // 控制状态

    SetDataLen(m_sdatlen);
    Set1363Packet();
}

void CYDT1363::set568AF(void)
{
    // 抄表时间参数获取
    SetOneByteData(0x00); 
    SetOneByteData(0x00); 
    SetOneByteData(0x00); 
    SetOneByteData(0x00); 
    SetDataLen(m_sdatlen);
    Set1363Packet();
}

void CYDT1363::set568BF(void)
{
    SetDataLen(m_sdatlen);
    Set1363Packet();
}

// void TimeChange(u8 *timeData, u8 hour, u8 minute, u8 second)
// {
//     timeData[2] = hour;
//     timeData[1] = minute;
//     timeData[0] = second;
// }

void TimeChange(u8 *timeData, u8 hour, u8 minute, u8 second)
{
    timeData[0] = hour;
    timeData[1] = minute;
    timeData[2] = second;
}

void CYDT1363::set568CF(void)
{
    u8 branchNum = 0;
    AsciitoHex(&branchNum, &m_recvdata[0]);
    if (branchNum < 1 || branchNum > MAX_MODULES) {
        ReturnVailData(6); // 无效命令
        return;
    }
    u8 slotIndex = branchNum - 1;
    
    for(u8 i = 0; i < BRANCH_TIME_PERIOD_NUM; i++) {
        SchedulePeriod& period = switchModule.moduleConfig[slotIndex].scheduledPowerOffPeriods[i];
        // 分路1定时段1开关状态
        SetOneByteData(period.isActive);
        // 分路1定时段1分路关闭时间
        // 时间数据组成为 0xHHMMSS 转换函数
        u32 timeData = 0;
        // time = switchModule.moduleConfig[slotIndex].scheduledPowerOffPeriods[i].start.hour <<16 |
        //        switchModule.moduleConfig[slotIndex].scheduledPowerOffPeriods[i].start.minute << 8 |
        //        switchModule.moduleConfig[slotIndex].scheduledPowerOffPeriods[i].start.second;
        TimeChange((u8*)&timeData, 
               period.end.hour,
               period.end.minute,
               period.end.second);
        SetThreeByteData(timeData);
        // 分路1定时段1分路开通时间
        TimeChange((u8*)&timeData, 
               period.start.hour,
               period.start.minute,
               period.start.second);
        SetThreeByteData(timeData);
    }
    for(u8 i = 0; i < BRANCH_EXEMPTION_NUM; i++) {
        SchedulePeriod& period = switchModule.moduleConfig[slotIndex].exemptPowerOffPeriods[i];
        // 分路1免责时段1开关状态
        SetOneByteData(period.isActive);
        // 分路1免责时段1结束时间
        // 时间数据组成为 0xHHMMSS 转换函数
        u32 timeData = 0;
        TimeChange((u8*)&timeData,
               period.end.hour,
               period.end.minute,
               period.end.second);
        SetThreeByteData(timeData);
        // 分路1免责时段1开始时间
        TimeChange((u8*)&timeData,
               period.start.hour,
               period.start.minute,
               period.start.second);
        SetThreeByteData(timeData);
    }
    SetDataLen(m_sdatlen);
    Set1363Packet();
}
