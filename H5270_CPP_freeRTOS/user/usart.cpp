#include "usart.h"
#include "delay.h"
#include "UsePeripheral.h"

uint8_t uart1RecvData[UPLIN_RECEIVE_DATA_MAX_LENGTH] = {0}; // 接收数据缓冲区
uint8_t uart1RecvFlag         = 0;   // 接收完成标志位
uint16_t uart1RecvLen         = 0;   // 接收的数据长度

uint8_t uart1SendData[maxlen] = {0}; // 发送数据缓冲区
uint8_t uart1SendFlag         = 0;   // 发送完成标志位

uint8_t uart2RecvData[maxlen] = {0}; // 接收数据缓冲区
uint8_t uart2RecvFlag         = 0;   // 接收完成标志位
uint16_t uart2RecvLen         = 0;   // 接收的数据长度

uint8_t uart2SendData[maxlen] = {0}; // 发送数据缓冲区
uint8_t uart2SendFlag         = 0;   // 发送完成标志位

uint8_t uart3RecvData[maxlen] = {0}; // 接收数据缓冲区
uint8_t uart3RecvFlag         = 0;   // 接收完成标志位
uint16_t uart3RecvLen         = 0;   // 接收的数据长度

uint8_t uart3SendData[maxlen] = {0}; // 发送数据缓冲区
uint8_t uart3SendFlag         = 0;   // 发送完成标志位

uint8_t uart4RecvData[maxlen] = {0}; // 接收数据缓冲区
uint8_t uart4RecvFlag         = 0;   // 接收完成标志位
uint16_t uart4RecvLen         = 0;   // 接收的数据长度

uint8_t uart4SendData[maxlen] = {0}; // 发送数据缓冲区
uint8_t uart4SendFlag         = 0;   // 发送完成标志位

u8 addr; // 模块地址
#ifdef __cplusplus
extern "C" {
#endif

UartPort *gIRQport[4] = {NULL};

#ifdef USE_USART1
void USART1_IRQHandler(void)
{
    gIRQport[0]->USART1_IRQpfn();
}
#endif

#ifdef USE_USART2
void USART2_IRQHandler(void)
{
    gIRQport[1]->USART2_IRQpfn();
}
#endif

#ifdef USE_USART3
void USART3_IRQHandler(void)
{
    gIRQport[2]->USART3_IRQpfn();
}
#endif

#ifdef USE_UART4
void UART4_IRQHandler(void)
{
    gIRQport[3]->UART4_IRQpfn();
}
#endif

#ifdef __cplusplus
}
#endif

UartPort::UartPort()
{
}
/************ ↓ RS485 相关 ↓ ************/
/* 使能485发送 */
void UartPort::Uart_TxEnable(void)
{
    GPIO_WriteBit(_ctrlPORT, _gpio, Bit_SET); // 485的使能引脚，高电平为使能发送
    gOled.delayms(5);
}
void UartPort::Uart_RxEnable(void)
{
    GPIO_WriteBit(_ctrlPORT, _gpio, Bit_RESET); // 485的使能引脚，高电平为使能发送
    gOled.delayms(5);
}

/* 清除DMA的传输数量寄存器 */
void UartPort::uartxDmaClear(void)
{
    DMA_Cmd(DMA_RX_Channelx, DISABLE);               // 关闭 DMA1_Channel5 通道
    DMA_SetCurrDataCounter(DMA_RX_Channelx, maxlen); // 重新写入要传输的数据数量
    DMA_Cmd(DMA_RX_Channelx, ENABLE);                // 使能 DMA1_Channel5 通道
}

void UartPort::uartxDmaClearForUpgrade(void)
{
    DMA_Cmd(DMA_RX_Channelx, DISABLE);               // 关闭 DMA1_Channel5 通道
    DMA_SetCurrDataCounter(DMA_RX_Channelx, UPLIN_RECEIVE_DATA_MAX_LENGTH); // 重新写入要传输的数据数量
    DMA_Cmd(DMA_RX_Channelx, ENABLE);                // 使能 DMA1_Channel5 通道
}

void UartPort::USARTx_Init(USART_TypeDef *USARTx, u32 bouad)
{ // 串口初始化

    _USARTx = USARTx;
    _bouad  = bouad;
    if (_USARTx == USART1) {
        _ctrlPORT       = UART1_EN_PORT; // 485使能引脚
        _gpio           = UART1_EN_PIN;
        gIRQport[0]     = this; // 配置中断服务函数
        uart_RecvData   = uart1RecvData;
        uart_SendData   = uart1SendData;
        USART_BaseAddr  = USART1_BASE;
        DMA_TX_Channelx = DMA1_Channel4; // DMA通道配置、TX、RX
        DMA_RX_Channelx = DMA1_Channel5;
    } else if (_USARTx == USART2) {
        _ctrlPORT       = UART2_EN_PORT;
        _gpio           = UART2_EN_PIN;
        gIRQport[1]     = this; // 配置中断服务函数
        uart_RecvData   = uart2RecvData;
        uart_SendData   = uart2SendData;
        USART_BaseAddr  = USART2_BASE;
        DMA_TX_Channelx = DMA1_Channel7; // DMA通道配置、TX、RX
        DMA_RX_Channelx = DMA1_Channel6;
    } else if (_USARTx == USART3) {
        _ctrlPORT       = UART3_EN_PORT;
        _gpio           = UART3_EN_PIN;
        gIRQport[2]     = this; // 配置中断服务函数
        uart_RecvData   = uart3RecvData;
        uart_SendData   = uart3SendData;
        USART_BaseAddr  = USART3_BASE;
        DMA_TX_Channelx = DMA1_Channel2; // DMA通道配置、TX、RX
        DMA_RX_Channelx = DMA1_Channel3;
    } else if (_USARTx == UART4) {
        _ctrlPORT       = UART4_EN_PORT;
        _gpio           = UART4_EN_PIN;
        gIRQport[3]     = this; // 配置中断服务函数
        uart_RecvData   = uart4RecvData;
        uart_SendData   = uart4SendData;
        USART_BaseAddr  = UART4_BASE;
        DMA_TX_Channelx = DMA2_Channel5; // DMA通道配置、TX、RX
        DMA_RX_Channelx = DMA2_Channel3;
    } else // 其它情况按串口1配置
    {
        _USARTx     = USART1;
        _ctrlPORT   = UART1_EN_PORT;
        _gpio       = UART1_EN_PIN;
        gIRQport[0] = this;

        DMA_TX_Channelx = DMA1_Channel2; // DMA通道配置、TX、RX
        DMA_RX_Channelx = DMA1_Channel3;
    }

    USART_InitTypeDef USART_InitStruct; // 串口配置
    DMA_InitTypeDef DMA_InitStruct;     // DMA 配置

    USART_DeInit(_USARTx); // 寄存器恢复默认值

    /* 串口参数配置 */
    USART_InitStruct.USART_BaudRate            = _bouad;                         // 波特率：9600
    USART_InitStruct.USART_HardwareFlowControl = USART_HardwareFlowControl_None; // 无流控
    USART_InitStruct.USART_Mode                = USART_Mode_Tx | USART_Mode_Rx;  // 收发
    USART_InitStruct.USART_Parity              = USART_Parity_No;                // 无校验位
    USART_InitStruct.USART_StopBits            = USART_StopBits_1;               // 1个停止位
    USART_InitStruct.USART_WordLength          = USART_WordLength_8b;            // 8个数据位
    USART_Init(_USARTx, &USART_InitStruct);
    USART_Cmd(_USARTx, ENABLE); // 使能串口

    USART_ITConfig(_USARTx, USART_IT_TC, ENABLE);   // 使能串口发送中断，发送完成产生 USART_IT_TC 中断
    USART_ITConfig(_USARTx, USART_IT_IDLE, ENABLE); // 使能串口空闲中断，接收一帧数据产生 USART_IT_IDLE 空闲中断

    /* 串口DMA配置 */
    DMA_DeInit(DMA_TX_Channelx); // DMA1 通道4，寄存器复位TX
    DMA_DeInit(DMA_RX_Channelx); // DMA1 通道5，寄存器复位RX

    //    RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1, ENABLE); // 使能 DMA1 时钟
    RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA2, ENABLE); // 使能 DMA2 时钟

    // RX DMA1 通道5
    DMA_InitStruct.DMA_BufferSize         = UPLIN_RECEIVE_DATA_MAX_LENGTH;  // 定义了接收的最大长度
    DMA_InitStruct.DMA_DIR                = DMA_DIR_PeripheralSRC;       // 串口接收，方向是外设->内存
    DMA_InitStruct.DMA_M2M                = DMA_M2M_Disable;             // 本次是外设到内存，所以关闭内存到内存
    DMA_InitStruct.DMA_MemoryBaseAddr     = (uint32_t)uart_RecvData;     // 内存的基地址，要存储在哪里
    DMA_InitStruct.DMA_MemoryDataSize     = DMA_MemoryDataSize_Byte;     // 内存数据宽度，按照字节存储
    DMA_InitStruct.DMA_MemoryInc          = DMA_MemoryInc_Enable;        // 内存递增，每次串口收到数据存在内存中，下次收到自动存储在内存的下一个位置
    DMA_InitStruct.DMA_Mode               = DMA_Mode_Normal;             // 正常模式
    DMA_InitStruct.DMA_PeripheralBaseAddr = USART_BaseAddr + 0x04;       // 外设的基地址，串口的数据寄存器
    DMA_InitStruct.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Byte; // 外设的数据宽度，按照字节存储，与内存的数据宽度一致
    DMA_InitStruct.DMA_PeripheralInc      = DMA_PeripheralInc_Disable;   // 接收只有一个数据寄存器 RDR，所以外设地址不递增
    DMA_InitStruct.DMA_Priority           = DMA_Priority_High;           // 优先级
    DMA_Init(DMA_RX_Channelx, &DMA_InitStruct);

    // TX DMA1 通道4
    DMA_InitStruct.DMA_BufferSize     = 0;                       // 发送缓冲区的大小，初始化为0不发送
    DMA_InitStruct.DMA_DIR            = DMA_DIR_PeripheralDST;   // 发送是方向是外设到内存，外设作为目的地
    DMA_InitStruct.DMA_MemoryBaseAddr = (uint32_t)uart_SendData; // 发送内存地址，从哪里发送
    DMA_Init(DMA_TX_Channelx, &DMA_InitStruct);

    USART_DMACmd(_USARTx, USART_DMAReq_Tx | USART_DMAReq_Rx, ENABLE); // 使能DMA串口发送和接受请求
    DMA_Cmd(DMA_RX_Channelx, ENABLE);                                 // 使能接收
    DMA_Cmd(DMA_TX_Channelx, DISABLE);                                // 禁止发送
}

void UartPort::CRCcheck(u8 *pdat, u8 len)
{ // 计算CRC校验值
    u16 regcrc = 0xFFFF;
    for (u8 i = 0; i < len - 2; i++) {
        regcrc = regcrc ^ (u16)pdat[i];
        for (u8 j = 0; j < 8; j++) {
            if ((regcrc & 0x0001) == 0x0001) {
                regcrc = regcrc >> 1;
                regcrc = regcrc ^ 0xA001;

            } else {
                regcrc = regcrc >> 1;
            }
        }
    }

    *(u16 *)&pdat[len - 2] = regcrc;
}

void UartPort::uartxSendArray(uint8_t *arr, uint16_t len)
{                 // 发送字符
    if (len == 0) // 判断长度是否有效
        return;

    uint16_t sendLen = len > maxlen ? maxlen : len; // 防止越界

    /************ ↓ RS485 相关 ↓ ************/
    Uart_TxEnable(); // 使能发送
    /************ ↑ RS485 相关 ↑ ************/

    while (DMA_GetCurrDataCounter(DMA_TX_Channelx)); // 检查DMA发送通道内是否还有数据
    if (arr)
        memcpy(uart_SendData, arr, sendLen);

    // DMA发送数据-要先关 设置发送长度 开启DMA
    DMA_Cmd(DMA_TX_Channelx, DISABLE);
    DMA_SetCurrDataCounter(DMA_TX_Channelx, sendLen); // 重新写入要传输的数据数量
    DMA_Cmd(DMA_TX_Channelx, ENABLE);                 // 启动DMA发送
}
void UartPort::USART1_IRQpfn(void)
{
    uint8_t clear;
    if (USART_GetITStatus(_USARTx, USART_IT_IDLE) != RESET) // 空闲中断
    {
        clear         = _USARTx->SR;                                                   // 清除空闲中断
        clear         = _USARTx->DR;                                                   // 清除空闲中断
        uart1RecvFlag = 1;                                                             // 置接收标志位
				uart1RecvLen  = sizeof(uart1RecvData) - DMA_GetCurrDataCounter(DMA1_Channel5); // 总的buf长度减去剩余buf长度，得到接收到数据的长度
        
				addr          = uart1RecvData[0];
    }

    if (USART_GetITStatus(_USARTx, USART_IT_TC) != RESET) // 发送完成
    {
        memset(uart1SendData, '\0', sizeof(uart1SendData)); // 清空发送缓冲区
        USART_ClearITPendingBit(_USARTx, USART_IT_TC);      // 清除完成标记
        DMA_Cmd(DMA1_Channel4, DISABLE);                    // 关闭DMA
        uart1SendFlag = 1;                                  // 设置发送完成标志位
        gIRQport[0]->Uart_RxEnable();
    }
}

void UartPort::USART2_IRQpfn(void)
{
    uint8_t clear;
    if (USART_GetITStatus(_USARTx, USART_IT_IDLE) != RESET) // 空闲中断
    {
        clear         = _USARTx->SR;                                                   // 清除空闲中断
        clear         = _USARTx->DR;                                                   // 清除空闲中断
        uart2RecvFlag = 1;                                                             // 置接收标志位
        uart2RecvLen  = sizeof(uart2RecvData) - DMA_GetCurrDataCounter(DMA1_Channel6); // 总的buf长度减去剩余buf长度，得到接收到数据的长度
    }

    if (USART_GetITStatus(_USARTx, USART_IT_TC) != RESET) // 发送完成
    {
        memset(uart2SendData, '\0', sizeof(uart2SendData)); // 清空发送缓冲区
        USART_ClearITPendingBit(_USARTx, USART_IT_TC);      // 清除完成标记
        DMA_Cmd(DMA1_Channel7, DISABLE);                    // 关闭DMA
        uart2SendFlag = 1;                                  // 设置发送完成标志位
    }
}

void UartPort::USART3_IRQpfn(void)
{
    uint8_t clear;
    if (USART_GetITStatus(_USARTx, USART_IT_IDLE) != RESET) // 空闲中断
    {
        uart3RecvFlag = 1;                                                             // 置接收标志位
        uart3RecvLen  = sizeof(uart3RecvData) - DMA_GetCurrDataCounter(DMA1_Channel3); // 总的buf长度减去剩余buf长度，得到接收到数据的长度
    }
    if (USART_GetITStatus(_USARTx, USART_IT_TC) != RESET) // 发送完成
    {
        memset(uart3SendData, '\0', sizeof(uart3SendData)); // 清空发送缓冲区
        USART_ClearITPendingBit(_USARTx, USART_IT_TC);      // 清除完成标记
        DMA_Cmd(DMA1_Channel2, DISABLE);                    // 关闭DMA
        uart3SendFlag = 1;                                  // 设置发送完成标志位
    }
}

void UartPort::UART4_IRQpfn(void)
{
    uint8_t clear;
    if (USART_GetITStatus(_USARTx, USART_IT_IDLE) != RESET) // 空闲中断
    {
        clear         = _USARTx->SR;                                                   // 清除空闲中断
        clear         = _USARTx->DR;                                                   // 清除空闲中断
        uart4RecvFlag = 1;                                                             // 置接收标志位
        uart4RecvLen  = sizeof(uart4RecvData) - DMA_GetCurrDataCounter(DMA2_Channel3); // 总的buf长度减去剩余buf长度，得到接收到数据的长度
    }
    if (USART_GetITStatus(_USARTx, USART_IT_TC) != RESET) // 发送完成
    {
        memset(uart4SendData, '\0', sizeof(uart4SendData)); // 清空发送缓冲区
        USART_ClearITPendingBit(_USARTx, USART_IT_TC);      // 清除完成标记
        DMA_Cmd(DMA2_Channel5, DISABLE);                    // 关闭DMA
        uart4SendFlag = 1;                                  // 设置发送完成标志位
        gIRQport[3]->Uart_RxEnable();
    }
}
