#ifndef  __NVIC_CONFIG_H
#define  __NVIC_CONFIG_H

#include "stm32f10x.h"
#ifdef __cplusplus
 extern "C" {
#endif
void InitNVIC( u32 NVIC_PriorityGroup );
void NvicIRQInit(u8 IRQn, u8 PreemptionPriority, u8 SubPriority);
#ifdef __cplusplus
}
#endif
#endif
