#ifndef  __USE_PERIPH_H
#define  __USE_PERIPH_H

#ifdef __cplusplus
 extern "C" {
#endif

/************************************/
/***请将要使用到的外设的注释去掉*****/
/************************************/

/****************GPIO****************/

					#define USE_GPIOA 
					#define USE_GPIOB 
					#define USE_GPIOC 
					#define USE_GPIOD 
					#define USE_GPIOE 
					//#define USE_GPIOF
					//#define USE_GPIOG 

/*****************SPI****************/

					//#define USE_SPI1 
					//#define USE_SPI2 
				  #define USE_SPI3 

/*****************CAN****************/

					#define USE_CAN1
//					#define USE_CAN2

/*****************ADC****************/

					#define USE_ADC1
					//#define USE_ADC2
					//#define USE_ADC3

/****************USART**************/
					#define USE_USART1
//					#define USE_USART2
//					#define USE_USART3
					#define USE_UART4
					//#define USE_UART5

/*****************TIMER*************/
					//#define USE_TIM1
					//#define USE_TIM2
					//#define USE_TIM3
					//#define USE_TIM4
					//#define USE_TIM5
					//#define USE_TIM6
					//#define USE_TIM7
					//#define USE_TIM8

/******************WWDG*************/

					//#define USE_WWDG

/*******************DMA*************/

					#define USE_DMA1
					//#define USE_DMA2

/******************OTHERS***********/

					//#define USE_BKP
					//#define USE_PWR
					//#define USE_DAC
					//#define USE_USB
					//#define USE_I2C1
					//#define USE_I2C2
					#define USE_I2C    //模拟I2C
					#define USE_AFIO
#ifdef __cplusplus
}
#endif

#endif

