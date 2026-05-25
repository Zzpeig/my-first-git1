#include "nvic_config.h"

void InitNVIC( u32 NVIC_PriorityGroup )
{
	 NVIC_PriorityGroupConfig(NVIC_PriorityGroup);
}

void NvicIRQInit(u8 IRQn,u8 PreemptionPriority,u8 SubPriority)
{
NVIC_InitTypeDef NVIC_InitStructure; 
	
NVIC_InitStructure.NVIC_IRQChannel = IRQn; //使能串口 2 中断 
NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = PreemptionPriority; //先占优先级
NVIC_InitStructure.NVIC_IRQChannelSubPriority = SubPriority; //从优先级 
NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE; //使能外部中断通道 
NVIC_Init(&NVIC_InitStructure); //根据指定的参数初始化 NVIC 寄存器 
}

