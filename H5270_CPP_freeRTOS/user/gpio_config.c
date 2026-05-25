#include "gpio_config.h"
#include "DiDo.h"

//串口配置
void Usart1Gpio(void)
{
		GPIO_InitTypeDef GPIO_InitStructure; 	

		GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8;          //PA 端口配置  控制接收模式 
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;        //推挽输出 
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; 
		GPIO_Init(GPIOA, &GPIO_InitStructure); 

		GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;  
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;  //复用推挽 
		GPIO_Init(GPIOA, &GPIO_InitStructure); 

		GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING; //浮空输入 
		GPIO_Init(GPIOA, &GPIO_InitStructure);  
	  GPIO_ResetBits(GPIOA,GPIO_Pin_8);
}

void Usart3Gpio(void)
{
//		GPIO_InitTypeDef GPIO_InitStructure; 	

//		GPIO_InitStructure.GPIO_Pin = GPIO_Pin_15;          //PE 端口配置  控制接收模式 
//		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;        //推挽输出 
//		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; 
//		GPIO_Init(GPIOE, &GPIO_InitStructure); 

//		GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;  
//		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;  //复用推挽 
//		GPIO_Init(GPIOB, &GPIO_InitStructure); 

//		GPIO_InitStructure.GPIO_Pin = GPIO_Pin_11;
//		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING; //浮空输入 
//		GPIO_Init(GPIOB, &GPIO_InitStructure);  
//	    GPIO_ResetBits(GPIOE,GPIO_Pin_15);
}


void Uart4Gpio(void)
{
		GPIO_InitTypeDef GPIO_InitStructure; 	

		GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12;          //PC 端口配置  控制接收模式 
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;        //推挽输出 
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; 
		GPIO_Init(GPIOC, &GPIO_InitStructure); 

		GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;  
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;  //复用推挽 
		GPIO_Init(GPIOC, &GPIO_InitStructure); 

		GPIO_InitStructure.GPIO_Pin = GPIO_Pin_11;
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING; //浮空输入 
		GPIO_Init(GPIOC, &GPIO_InitStructure);  
	  GPIO_ResetBits(GPIOC,GPIO_Pin_12);

	
}


void Usart2Gpio(void)
{
		GPIO_InitTypeDef GPIO_InitStructure; 	

	  GPIO_PinRemapConfig(GPIO_Remap_USART2 , ENABLE);
	
		GPIO_InitStructure.GPIO_Pin = GPIO_Pin_7;          //PD 端口配置  控制接收模式 
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;        //推挽输出 
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; 
		GPIO_Init(GPIOD, &GPIO_InitStructure); 

		GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5;  
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;  //复用推挽 
		GPIO_Init(GPIOD, &GPIO_InitStructure); 

		GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6;
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING; //浮空输入 
		GPIO_Init(GPIOD, &GPIO_InitStructure);  
	
}


void Spi1Gpio(void)
{
		GPIO_InitTypeDef GPIO_InitStructure; 	
	/***************OLED接口引脚定义******************
		RES	  29  (PA4)	   GPIO
		SCLK	30  (PA5)	 SPI1_SCK
		D/C	  31  (PA6)	   GPIO
		SDIN	32  (PA7)	 SPI1_M0SI

		*************************************************/
//IO引脚配置	
	
		GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5| GPIO_Pin_7;
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;	
		GPIO_Init(GPIOA, &GPIO_InitStructure);  
		
		GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4| GPIO_Pin_6;
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_10MHz;
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;	
		GPIO_Init(GPIOA, &GPIO_InitStructure);
}


void Spi3Gpio(void)
{
		GPIO_InitTypeDef GPIO_InitStructure; 	
	/***************OLED接口引脚定义******************
		SPI3_CK	 89(PB3)
		SPI3_MI	 90(PB4)
		SPI3_MO	 91(PB5)
		
	  W5500_SCSN   64(PC7)
	  W5500_INT    65(PC8)
	  W5500_RST    66(PC9)

		*************************************************/
//IO引脚配置	
	/*
	GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable, ENABLE);
		GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3| GPIO_Pin_4| GPIO_Pin_5;
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;	
		GPIO_Init(GPIOB, &GPIO_InitStructure);  
		
	
	
		GPIO_InitStructure.GPIO_Pin = GPIO_Pin_7| GPIO_Pin_9;
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;	
		GPIO_Init(GPIOC, &GPIO_InitStructure);
		
			GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8;
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_10MHz;
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;	
		GPIO_Init(GPIOC, &GPIO_InitStructure);
*/		
		
		

/***************OLED接口引脚定义******************
		RES	    (PD2)	   GPIO
		SCLK	  (PB3)	 SPI1_SCK
		D/C	    (PB4)	   GPIO
		SDIN	  (PB5)	 SPI1_M0SI

*************************************************/

	  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3| GPIO_Pin_5;
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;	
		GPIO_Init(GPIOB, &GPIO_InitStructure);  


    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4;
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_10MHz;
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;	
		GPIO_Init(GPIOB, &GPIO_InitStructure);

    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2;
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_10MHz;
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;	
		GPIO_Init(GPIOD, &GPIO_InitStructure);


}


void Can1Gpio(void)
{
	GPIO_InitTypeDef GPIO_InitStructure; 
		 //---------------------CAN IO配置－－－－－－－－－－－－－－
     // PA11      CAN总线 RX
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_11;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
  GPIO_Init(GPIOA, &GPIO_InitStructure);

      // PA12      CAN总线 TX
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
}

void Can2Gpio(void)
{
	GPIO_InitTypeDef GPIO_InitStructure; 
		 //---------------------CAN IO配置－－－－－－－－－－－－－－
     // PA11      CAN总线 RX
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
  GPIO_Init(GPIOB, &GPIO_InitStructure);

      // PA12      CAN总线 TX
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
}

void ADCGpio(void)
{
	 GPIO_InitTypeDef GPIO_InitStructure;  //定义结构体
  

  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0;  //ADC输入管脚PC 012345
  GPIO_InitStructure.GPIO_Mode =GPIO_Mode_AIN;//模拟输出
  GPIO_InitStructure.GPIO_Speed =GPIO_Speed_50MHz;
  GPIO_Init(GPIOA, &GPIO_InitStructure);

  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0|GPIO_Pin_1|GPIO_Pin_2|GPIO_Pin_3|GPIO_Pin_4|GPIO_Pin_5;  //PA0
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;
	GPIO_InitStructure.GPIO_Speed =GPIO_Speed_50MHz;
	GPIO_Init(GPIOC, &GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Pin =GPIO_Pin_1;  //温
	GPIO_InitStructure.GPIO_Mode =GPIO_Mode_AIN;//
	GPIO_InitStructure.GPIO_Speed =GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
	
	
	
}


void I2CGpio(void)
{
	

  GPIO_InitTypeDef  GPIO_InitStructure; 
  // Configure I2C1 pins: SCL and SDA 
  GPIO_InitStructure.GPIO_Pin =  GPIO_Pin_6;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_OD;  
  GPIO_Init(GPIOB, &GPIO_InitStructure);
  GPIO_InitStructure.GPIO_Pin =  GPIO_Pin_7;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_OD;
  GPIO_Init(GPIOB, &GPIO_InitStructure);
  
  
}





void DiDoKeyBeeLedInint(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;  //定义结构体
	////////////////DI///////////////////////////////////////////////

	 GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0;
   GPIO_InitStructure.GPIO_Mode =GPIO_Mode_IPU;//
   GPIO_InitStructure.GPIO_Speed =GPIO_Speed_50MHz;
   GPIO_Init(GPIOB, &GPIO_InitStructure);
	
	 GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6|GPIO_Pin_7;  //
   GPIO_InitStructure.GPIO_Mode =GPIO_Mode_IPU;//
   GPIO_InitStructure.GPIO_Speed =GPIO_Speed_50MHz;
   GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	////////////////D0///////////////////////////////////////////////
	 GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10|GPIO_Pin_11|GPIO_Pin_12|GPIO_Pin_13|GPIO_Pin_14|GPIO_Pin_15;  //
   GPIO_InitStructure.GPIO_Mode =GPIO_Mode_Out_PP;//
   GPIO_InitStructure.GPIO_Speed =GPIO_Speed_50MHz;
   GPIO_Init(GPIOB, &GPIO_InitStructure);
	
	  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6;  //
    GPIO_InitStructure.GPIO_Mode =GPIO_Mode_Out_PP;//
    GPIO_InitStructure.GPIO_Speed =GPIO_Speed_50MHz;
    GPIO_Init(GPIOC, &GPIO_InitStructure);

   ////////////////Bee///////////////////////////////////////////////  
		 GPIO_SetBits(GPIOA, GPIO_Pin_4);
		GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4;  //
    GPIO_InitStructure.GPIO_Mode =GPIO_Mode_Out_OD;//
    GPIO_InitStructure.GPIO_Speed =GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
	 
	 ////////////////LED///////////////////////////////////////////////  
	
	   	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;  //
      GPIO_InitStructure.GPIO_Mode =GPIO_Mode_Out_OD;//
      GPIO_InitStructure.GPIO_Speed =GPIO_Speed_50MHz;
      GPIO_Init(GPIOB, &GPIO_InitStructure);
			
				GPIO_InitStructure.GPIO_Pin = GPIO_Pin_15;  //
      GPIO_InitStructure.GPIO_Mode =GPIO_Mode_Out_OD;//
      GPIO_InitStructure.GPIO_Speed =GPIO_Speed_50MHz;
      GPIO_Init(GPIOA, &GPIO_InitStructure);
		 ////////////////KEY///////////////////////////////////////////////  
	
	   	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8;  //
      GPIO_InitStructure.GPIO_Mode =GPIO_Mode_IPU;//
      GPIO_InitStructure.GPIO_Speed =GPIO_Speed_50MHz;
      GPIO_Init(GPIOB, &GPIO_InitStructure);
			
			GPIO_InitStructure.GPIO_Pin = GPIO_Pin_7|GPIO_Pin_8|GPIO_Pin_9;  //
      GPIO_InitStructure.GPIO_Mode =GPIO_Mode_IPU;//
      GPIO_InitStructure.GPIO_Speed =GPIO_Speed_50MHz;
      GPIO_Init(GPIOC, &GPIO_InitStructure);	
			/////////////////tmp///////////////////////////////////////////////////

			//SetDQ();
	
	
}



void PeriphGpioConfig(void)
{
//	LED1_OFF
//	LED2_OFF
//	BEE_OFF

	
	
#ifdef USE_USART1
    Usart1Gpio();
#endif	

#ifdef USE_USART2
    Usart2Gpio();
#endif		
	
#ifdef USE_USART3
    Usart3Gpio();
#endif		
	
#ifdef USE_UART4
    Uart4Gpio();
#endif	
	
//#ifdef USE_SPI1	
//		Spi1Gpio();		
//#endif	
	
#ifdef USE_SPI3	
		Spi3Gpio();		
#endif		
	
#ifdef USE_CAN1	
		Can1Gpio();		
#endif		

#ifdef USE_CAN2	
		Can2Gpio();   		
#endif	


#ifdef USE_I2C
		I2CGpio(); 
#endif	

#ifdef USE_ADC1	
ADCGpio();
#endif	

 DiDoKeyBeeLedInint();
	
	
}
	



