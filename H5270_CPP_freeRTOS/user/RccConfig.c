#include"RccConfig.h"

/*************************************************
名称：RccClockConfig
功能描述:外设时钟使能配置
由RccConfig.h   define USE_XXX 来使能某一外设时钟
输入:无
返回:无
**************************************************/
void RccClockConfig(void)
{
/**********GPIO RCC***********************************/	
#ifdef USE_GPIOA	
		RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
#endif												
#ifdef USE_GPIOB	
		RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);	
#endif	
#ifdef USE_GPIOC	
		RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC,ENABLE);		
#endif	
#ifdef USE_GPIOD	
		RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOD,ENABLE);		
#endif		
#ifdef USE_GPIOE	
		RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOE,ENABLE);		
#endif	
#ifdef USE_GPIOF	
		RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOF,ENABLE);		
#endif		
#ifdef USE_GPIOG	
		RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOG,ENABLE);		
#endif
/**********AFIO*****************************************/
#ifdef USE_AFIO
RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO,ENABLE);
#endif

/**********SPI*****************************************/	

#ifdef USE_SPI1	
		RCC_APB2PeriphClockCmd(RCC_APB2Periph_SPI1,ENABLE);		
#endif

#ifdef USE_SPI2	
		RCC_APB1PeriphClockCmd(RCC_APB1Periph_SPI2,ENABLE);		
#endif

#ifdef USE_SPI3	
		RCC_APB1PeriphClockCmd(RCC_APB1Periph_SPI3,ENABLE);		
#endif

/**********CAN*****************************************/

#ifdef USE_CAN1	
		RCC_APB1PeriphClockCmd(RCC_APB1Periph_CAN1,ENABLE);		
#endif

#ifdef USE_CAN2	
		RCC_APB1PeriphClockCmd(RCC_APB1ENR_CAN2EN,ENABLE);	
#endif
/**********ADC*****************************************/
#ifdef USE_ADC1	
RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1,ENABLE);
#endif

#ifdef USE_ADC2
RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC2,ENABLE);
#endif

#ifdef USE_ADC3
RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC3,ENABLE);
#endif


/**********USART****************************************/
#ifdef USE_USART1
RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1,ENABLE);
#endif

#ifdef USE_USART2
RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2,ENABLE);
#endif

#ifdef USE_USART3
RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3,ENABLE);
#endif

#ifdef USE_UART4
RCC_APB1PeriphClockCmd(RCC_APB1Periph_UART4,ENABLE);
#endif

#ifdef USE_UART5
RCC_APB1PeriphClockCmd(RCC_APB1Periph_UART5,ENABLE);
#endif

/**********TIMER*****************************************/
#ifdef USE_TIM1
RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1,ENABLE);
#endif

#ifdef USE_TIM2
RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2,ENABLE);
#endif

#ifdef USE_TIM3
RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3,ENABLE);
#endif

#ifdef USE_TIM4
RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4,ENABLE);
#endif

#ifdef USE_TIM5
RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM5,ENABLE);
#endif

#ifdef USE_TIM6
RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM6,ENABLE);
#endif


#ifdef USE_TIM7
RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM7,ENABLE);
#endif

#ifdef USE_TIM8
RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM8,ENABLE);
#endif

/**********WWDG*****************************************/
#ifdef USE_WWDG
RCC_APB1PeriphClockCmd(RCC_APB1Periph_WWDG,ENABLE);
#endif

/**********DMA*****************************************/
#ifdef USE_DMA1
RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1,ENABLE);
#endif

#ifdef USE_DMA2
RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA2,ENABLE);
#endif
/**********OTHERS*****************************************/


#ifdef USE_BKP
RCC_APB1PeriphClockCmd(RCC_APB1Periph_BKP,ENABLE);
#endif

#ifdef USE_PWR
RCC_APB1PeriphClockCmd(RCC_APB1Periph_PWR,ENABLE);
#endif

#ifdef USE_DAC
RCC_APB1PeriphClockCmd(RCC_APB1Periph_DAC,ENABLE);
#endif

#ifdef USE_USB
RCC_APB1PeriphClockCmd(RCC_APB1Periph_USB,ENABLE);
#endif

#ifdef USE_I2C1
RCC_APB1PeriphClockCmd(RCC_APB1Periph_I2C1,ENABLE);
#endif

#ifdef USE_I2C2
RCC_APB1PeriphClockCmd(RCC_APB1Periph_I2C2,ENABLE);
#endif



}

