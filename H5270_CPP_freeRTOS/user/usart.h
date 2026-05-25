#ifndef __USART_H
#define __USART_H
#include <stdlib.h>

#include "myqueue.h"
#include <string.h>

#define UART1_EN_PORT GPIOA
#define UART1_EN_PIN  GPIO_Pin_8

#define UART2_EN_PORT GPIOA
#define UART2_EN_PIN  GPIO_Pin_1

#define UART3_EN_PORT GPIOB
#define UART3_EN_PIN  GPIO_Pin_12

#define UART4_EN_PORT GPIOC
#define UART4_EN_PIN  GPIO_Pin_12

#define maxlen        1024
#define UPLIN_RECEIVE_DATA_MAX_LENGTH 2048
typedef void *(*PTRFUN1)(void *, void *);

class UartPort
{

private:
    USART_TypeDef *_USARTx;
    u16 _bouad;

    uint32_t USART_BaseAddr;
    u8 *uart_RecvData; // 接收数据缓冲区
    u8 *uart_SendData; // 发送数据缓冲区

    DMA_Channel_TypeDef *DMA_TX_Channelx;
    DMA_Channel_TypeDef *DMA_RX_Channelx;

    GPIO_TypeDef *_ctrlPORT; // 485使能引脚
    u16 _gpio;

public:
    UartPort();
    // 初始化函数
    void USARTx_Init(USART_TypeDef *USARTx = USART1, u32 bouad = 9600);
    // 发送数据
    void uartxSendArray(uint8_t *arr, uint16_t len);

    // 485使能引脚
    void Uart_TxEnable(void);
    void Uart_RxEnable(void);
    // 清除DMA的传输数量寄存器
    void uartxDmaClear(void);
		void uartxDmaClearForUpgrade(void);
    // 中断函数

    void USART1_IRQpfn(void);
    void USART2_IRQpfn(void);
    void USART3_IRQpfn(void);
    void UART4_IRQpfn(void);
    void CRCcheck(u8 *pdat, u8 len);

protected:
};

extern uint8_t uart4RecvData[maxlen];
extern uint8_t uart4RecvFlag;
extern uint16_t uart4RecvLen;

extern uint8_t uart2RecvData[maxlen];
extern uint8_t uart2RecvFlag;
extern uint16_t uart2RecvLen;

extern uint8_t uart1RecvData[UPLIN_RECEIVE_DATA_MAX_LENGTH];
extern uint8_t uart1RecvFlag;
extern uint16_t uart1RecvLen;

#endif
