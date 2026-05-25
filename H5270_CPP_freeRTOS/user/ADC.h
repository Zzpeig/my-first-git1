#ifndef  __ADC_H
#define  __ADC_H

#include "stm32f10x.h"

#ifdef __cplusplus
 extern "C" {
#endif

#define NUMOFADCBUF 64
#define NUMOFADCCHN 8
#define	ADC1_DR_Address		((u32)0x4001244C)

void AdcInit(void);
//void StartAdc(void);
//void StopAdc(void);
void ReadADCResult(void);

extern u32 AD_channel[NUMOFADCCHN];

 
#ifdef __cplusplus
}
#endif	 

#endif

