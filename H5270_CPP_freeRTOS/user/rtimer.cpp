#include "stm32f10x_tim.h"
#include "common.h"
// #include "GolabelPara.h"
#ifdef __cplusplus
extern "C" {
#endif

// volatile unsigned int ulHighFrequencyTimerTicks = 0UL;
u16 gcount                                      = 0;
u32 sysTickCount_1s                             = 0; // 系统滴答计数
u8 first = 1;
void TIM2_IRQHandler(void) // 定时1ms
{
    if (TIM_GetITStatus(TIM2, TIM_IT_Update) != RESET) {
        TIM_ClearITPendingBit(TIM2, TIM_FLAG_Update); // 定时5ms
        gcount++;
        if(gcount >= 1000) {
            sysTickCount_1s++;
            gcount = 0;
        }
        if(gTimer.hour == 0 && gTimer.min == 0 && first == 1)
        {
            first = 0;
            HistoryRecord();
        }
        else if(gTimer.hour != 0 || gTimer.min != 0) {
            first = 1;
        }
    }
}

#ifdef __cplusplus
}
#endif

void TIM2_Init(void) // 1ms中断一次
{
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
    NVIC_InitTypeDef NVIC_InitStructure;
    SystemInit();
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
    NVIC_InitStructure.NVIC_IRQChannel                   = TIM2_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority        = 0;
    NVIC_InitStructure.NVIC_IRQChannelCmd                = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
    // 基础设置，时基和比较输出设置，由于这里只需定时，所以不用OC比较输出
    // RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2,ENABLE);
    // TIM_OCInitTypeDef TIM_OCInitStructure;
    // reset TIM2
    TIM_DeInit(TIM2);
    // a period is 10000 times
    TIM_TimeBaseStructure.TIM_Period = 1000 - 1; // 1000为1ms进一次中断，2000为2ms进一次中断
    // prescaler is 1200,that is 72000000/72/1000=1000Hz;
    TIM_TimeBaseStructure.TIM_Prescaler = 72; // division number   is 72
    // set clock division
    TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1; // or TIM_CKD_DIV2 or TIM_CKD_DIV4
    // count up
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;

    TIM_TimeBaseInit(TIM2, &TIM_TimeBaseStructure);
    // clear the TIM2 overflow interrupt flag
    TIM_ClearFlag(TIM2, TIM_FLAG_Update);
    // TIM2 overflow interrupt enable
    TIM_ITConfig(TIM2, TIM_IT_Update, ENABLE);
    // enable TIM2

    TIM_Cmd(TIM2, ENABLE);
}
