#include "GolabelPara.h"
#include "JinGui.h"

CanPort gcan, *pgcan = &gcan;

// UartPort gUART4(&uart4RecvFlag, uart4RecvData, &uart4RecvLen);
UartPort gUART4, *pgRS485_2  = &gUART4;
UartPort gUSART1, *pgRS485_1 = &gUSART1;

// gpio gIO,*pgIO=&gIO;
OLED gOled, *pgoled = &gOled;

Screen gScreen(&pDCDMenu, &pMainMenu);
Screen *pScreen = &gScreen;

SpeakFlag ACRunMode = RUNNULL; // 错峰模式

//***智能京硅***************
SwitchData gSwitchData[TOTALNB];
SwitchParameters gSwitchPara[TOTALNB];
u8 stopPowrSupply = 0;

u32 gSwOnlineStatus   = 0;
SW_TABLE gSwTable[24] = {
    {GPIOB, GPIO_Pin_0}, {GPIOB, GPIO_Pin_1}, {GPIOB, GPIO_Pin_2}, {GPIOB, GPIO_Pin_3}, {GPIOB, GPIO_Pin_4}, {GPIOB, GPIO_Pin_5}, {GPIOB, GPIO_Pin_6}, {GPIOB, GPIO_Pin_7}, // ADDR1~ADDR8
    {GPIOB, GPIO_Pin_8},
    {GPIOB, GPIO_Pin_9},
    {GPIOB, GPIO_Pin_10},
    {GPIOB, GPIO_Pin_11},
    {GPIOB, GPIO_Pin_12},
    {GPIOB, GPIO_Pin_13},
    {GPIOB, GPIO_Pin_14},
    {GPIOB, GPIO_Pin_15}, // ADDR9~ADDR16
    {GPIOA, GPIO_Pin_1},
    {GPIOA, GPIO_Pin_2},
    {GPIOA, GPIO_Pin_3},
    {GPIOA, GPIO_Pin_4},
    {GPIOA, GPIO_Pin_5},
    {GPIOA, GPIO_Pin_6},
    {GPIOA, GPIO_Pin_7},
    {GPIOA, GPIO_Pin_15} // ADDR17~ADDR24
};

u8 GetOnlineSwitch(u8 swnb)
{
    u8 sn       = swnb - 1;
    u8 swStatus = 0;
    swStatus    = GPIO_ReadInputDataBit(gSwTable[sn].GPIOx, gSwTable[sn].GPIO_Pin);
    if (swStatus == 1) {
        gSwOnlineStatus &= ~((u16)1 << sn);

    } else if (swStatus == 0) {

        gSwOnlineStatus |= (u16)1 << sn;
    }
    return swStatus;
}
//***智能京硅**************

void DeviceInit(void)
{

    RccClockConfig();
    PeriphGpioConfig();
    InitNVIC(NVIC_PriorityGroup_4); // 设置中断分组为16个抢占式优先级

    pgcan->Init(CAN1, 125000);
    NvicIRQInit(USB_HP_CAN1_TX_IRQn, 2, 0);
    NvicIRQInit(USB_LP_CAN1_RX0_IRQn, 1, 0);

    pgRS485_2->USARTx_Init(UART4, 9600);
    pgRS485_1->USARTx_Init(USART1, 9600);



    NvicIRQInit(UART4_IRQn, 4, 0);
    NvicIRQInit(USART1_IRQn, 3, 0);

	
    pgoled->Init();
    pScreen->SetOled(pgoled);

    // palarmtable=(u16*)pvPortMalloc(sizeof(u16)*101);
    gpSysData       = (MonitorData *)pvPortMalloc(sizeof(MonitorData));
    pgSysPara       = (SysPara *)pvPortMalloc(sizeof(SysPara));
    pdisPlayItem    = (Item *)pvPortMalloc(sizeof(Item) * (32));
    pdisDisPlayData = (u8 *)pvPortMalloc(sizeof(u8) * (40));
    pParaLimitBuff  = (u8 *)pvPortMalloc(sizeof(u8) * (48));
    pgACmointor     = (ACdistribution *)pvPortMalloc(sizeof(ACdistribution));
    // pSwitchModule   = (SystemStatus *)pvPortMalloc(sizeof(SystemStatus));

    *pgSysPara = gSysParaDefult; // 加载默认参数
    u8 tmp[17]={"123456789abcdefg"};//加载默认系统信息
    memcpy(gpSysData->ssn,tmp,17);
    memcpy(gpSysData->csn,tmp,17);
    gpSysData->softwareVer=108;
    gpSysData->hardwareVer=100;

    pScreen->SetScreenFun((PTRFUN)setMenu); // 绑定显示函数处更理函数
    pScreen->SetKey(&pgh5270->m_io.m_vkey); // 绑定按键
    pgh5270->Init(gmodulemange);
    pgh5270->InitPara();
    // gmoduledata=pcanruleln->ApplyModuleMen(gmodulemange);//雷能模块伸请内存
    pMer048_30->Init(gmodulemange); // 自产30A整流模块
    pModule->SetPara(gmodulemange);
    pbattCap->Init(gmodulemange);
    pMonitor->Init(gmodulemange);
    pgAlarmAndRecord->Init(gmodulemange);
    RTC_Init();

    // NvicIRQInit(USB_LP_CAN1_RX0_IRQn,1,0);

    AdcInit();
}

void HexToBCD16(u16 &rdat)
{
    rdat = ((rdat % 10000 / 1000) << 12) |
           ((rdat % 1000 / 100) << 8) |
           ((rdat % 100 / 10) << 4) |
           (rdat % 10);
}

void BCDToHex16(u16 &rdat)
{
    rdat = ((rdat & 0xf000) >> 12) * 1000 +
           ((rdat & 0x0f00) >> 8) * 100 +
           ((rdat & 0x00f0) >> 4) * 10 +
           (rdat & 0x000f);
}

u16 getBufData(u8 *buf)
{
    u8 tmp;
    tmp    = buf[0];
    buf[0] = buf[1];
    buf[1] = tmp;

    BCDToHex16(_GETBUF16(buf[0]));

    return _GETBUF16(buf[0]);
}

void setBufData(u8 *buf, u16 dat)
{
    HexToBCD16(dat);

    buf[0] = *((u8 *)((u8 *)&dat + 1));
    buf[1] = *((u8 *)((u8 *)&dat + 0));
}

void HexToBCD8(u8 &rdat)
{
    rdat = ((rdat % 100 / 10) << 4) |
           (rdat % 10);
}

void BCDToHex8(u8 &rdat)
{
    rdat = ((rdat & 0xf0) >> 4) * 10 +
           (rdat & 0x0f);
}
