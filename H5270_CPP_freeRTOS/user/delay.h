#ifndef __DELAY_H
#define __DELAY_H
#include "stm32f10x.h"
#include "oled_display.h"
#ifdef __cplusplus
 extern "C" {
#endif

/*--------------------------------- 
描  述：参数1即为1ms，1000即为1s；只有几
   us的误差；
-----------------------------------*/

extern void delayms(u16 t);
///*---------------------------------
//描  述：参数1即为1us，1000即为1ms；只有几
//   us的误差；
//-----------------------------------*/
//extern void delayus(__IO uint32_t nTime);
///*---------------------------------
//函数名：延时调整形式的delaynus函数, 
//描  述：参数1即为1us，1000即为1ms；
//-----------------------------------*/
//extern void delaynus(unsigned long n);
//extern uint32_t  SystemCoreClock;
//extern void DelayLED(u32 uiDly);


extern u8 delaystart;
extern u32 tims;
extern u8 timeout;

#ifdef __cplusplus
}
#endif	
extern OLED gOled;
#endif

