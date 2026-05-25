/*---------------------------------
      延时模块函数
说明：只需在工程中加入delay.c和delay.h
      文件，即可用 Delayms(__IO uint32_t nTime)；
   Delayus(__IO uint32_t nTime)
-----------------------------------*/

#include"delay.h"
//#include "FreeRTOS.h"
//#include "task.h"

//const uint32_t SystemFrequency = 72000000; 
 
u8 delaystart=0; 
 
//static __IO uint32_t TimingDelay;
/* Private function prototypes -----------------------------------------------*/
/*---------------------------------
函数名：ms延时函数 
描  述：参数1即为1ms，1000即为1s；只有几
   us的误差；
-----------------------------------*/

u8 delaystart;
u32 tims;
u8 timeout;



void delayms(u16 t)
{ u16 i,j;
    for(i=0;i<t; i++) 
	for(j=0;j<1000;j++);
 // vTaskDelay(t / portTICK_RATE_MS);
 }	

