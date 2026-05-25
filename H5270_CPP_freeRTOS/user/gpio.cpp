#include "gpio.h"
u8 resetCount=0;//按ESC 5后复位


//--------------------硬件定义相关----------------------------------------------
Ts_gpio  inputIO[7]={  

#ifdef GD32

															 GPIOB, GPIO_PIN_0,//负载分路1熔丝告警
															 GPIOA, GPIO_PIN_7,//负载分路2熔丝告警
															 GPIOA, GPIO_PIN_6,//负载分路2熔丝告警
								////////////////////////////////////key/////////////////////////////////////
									              GPIOC,GPIO_PIN_9,  //KEY_OK
													    	GPIOC,GPIO_PIN_8,  //KEY_DOWN
														    GPIOC,GPIO_PIN_7,  //KEY_UP
														    GPIOB,GPIO_PIN_8   //KEY_ESC
#endif	
	
	
#ifdef STM32

                                GPIOB, GPIO_Pin_0,//负载分路1熔丝告警
                                GPIOA, GPIO_Pin_7,//负载分路2熔丝告警
                                GPIOA, GPIO_Pin_6,//负载分路2熔丝告警
                	////////////////////////////////////key/////////////////////////////////////
									              GPIOC,GPIO_Pin_7 ,  //KEY_OK
													    	GPIOC,GPIO_Pin_8,  //KEY_DOWN
														    GPIOC,GPIO_Pin_9,  //KEY_UP
														    GPIOB,GPIO_Pin_8   //KEY_ESC
									
									
									
									

#endif
	
	
	
	
	
	
	
	
	
													  };

														


Ts_gpio outputIO[10]={     

#ifdef GD32
                           GPIOB, GPIO_PIN_10,//下电1
													 GPIOB, GPIO_PIN_11,//下电2
													 GPIOB, GPIO_PIN_12,//下电3
                           GPIOB, GPIO_PIN_13,//下电4
                           GPIOB, GPIO_PIN_14,//下电5
                           GPIOB, GPIO_PIN_15,//下电6
                           GPIOC, GPIO_PIN_6,//下电7
													 GPIOA, GPIO_PIN_4, //蜂鸣器
                           GPIOA, GPIO_PIN_15, //运行灯
                           GPIOA, GPIO_PIN_9  //告警灯   	
#endif	
	
	
#ifdef STM32	

                           GPIOB, GPIO_Pin_10,//下电1
													 GPIOB, GPIO_Pin_11,//下电2
													 GPIOB, GPIO_Pin_12,//下电3
                           GPIOB, GPIO_Pin_13,//下电4
                           GPIOB, GPIO_Pin_14,//下电5
                           GPIOB, GPIO_Pin_15,//下电6
                           GPIOC, GPIO_Pin_6,//下电7
                           GPIOB, GPIO_Pin_9, //运行灯
                           GPIOA, GPIO_Pin_15,  //告警灯
													 GPIOA, GPIO_Pin_4, //蜂鸣器
#endif
	
	
	
	
	
	
	
	
	
	
	
	
													  };

														


//构造函数 初始化gpio
														
gpio::gpio()
{
	   
	
# ifdef GD32
	    
			 rcu_periph_clock_enable(RCU_GPIOB);
			 rcu_periph_clock_enable(RCU_GPIOC);
			 rcu_periph_clock_enable(RCU_GPIOD);
			 rcu_periph_clock_enable(RCU_GPIOE);
	      // GPIO时钟初使能后，才可设置GPIO相关寄存器
	     set(BEE,BEE_OFF);//IO初始化前将蜂鸣器关掉
	     set(WARN_LED,LED_OFF);   //IO初始化前告警灯灭
	
	
	      for(u8 i=0;i<7;i++)
	      gpio_init(inputIO[i].gpio_periph,GPIO_MODE_IPU,GPIO_OSPEED_50MHZ,inputIO[i].pin);
	
	
	      for(u8 i=0;i<10;i++)
	      gpio_init(outputIO[i].gpio_periph,GPIO_MODE_OUT_PP,GPIO_OSPEED_50MHZ,outputIO[i].pin);
	
	
	     
#endif

# ifdef STM32
       	set(BEE,BEE_OFF);//IO初始化前将蜂鸣器关掉
	      set(WARN_LED,LED_OFF);   //IO初始化前告警灯灭
        set(RUN_LED,LED_ON);   //IO初始化前运行灯亮
#endif


      m_vkey=KEYNONE;
			 
			 for(u8 i=0;i<4;i++)
			 {
			    keyCtrl[i].presskey=0;
				  keyCtrl[i].keyConut=0;
			 }

	
}

//gpio输出
//pin 取值，见头文件 IO pin name output
//_status 取值，见头文件 IO pin status
void gpio::set(u8 pin,u8 _status)
{
#ifdef GD32	
	if(_status==0)
	{ gpio_bit_reset(outputIO[pin].gpio_periph, outputIO[pin].pin);}
	else
	{gpio_bit_set(outputIO[pin].gpio_periph, outputIO[pin].pin);}	
#endif	
	
#ifdef STM32
   if(_status==0)
	{ GPIO_ResetBits(outputIO[pin].gpio_periph, outputIO[pin].pin);}
	else
	{GPIO_SetBits(outputIO[pin].gpio_periph, outputIO[pin].pin);}	

#endif	
	
	
}

//取得IO状态
//pin 取值，见头文件 IO pin name input
//返回 RESET or SET
FlagStatus gpio::get(u8 pin)
{
#ifdef	GD32
	 return  gpio_input_bit_get(inputIO[pin].gpio_periph,inputIO[pin].pin);
#endif
	
#ifdef STM32
	  return  (FlagStatus) GPIO_ReadInputDataBit(inputIO[pin].gpio_periph,inputIO[pin].pin);
#endif
	
}

//gpio输出取反
//pin 取值，见头文件 IO pin name output
//_status 取值，见头文件 IO pin status
void gpio::setOnOff(u8 pin)
{

#ifdef	GD32	
	  gpio_bit_write(outputIO[pin].gpio_periph,
	                  outputIO[pin].pin, 
	( bit_status)(1-gpio_input_bit_get(outputIO[pin].gpio_periph,outputIO[pin].pin)));
#endif
	
#ifdef	STM32	
	    GPIO_WriteBit(outputIO[pin].gpio_periph,
	                  outputIO[pin].pin, 
	( BitAction)(1-GPIO_ReadInputDataBit(outputIO[pin].gpio_periph,outputIO[pin].pin)));
#endif	


}

void gpio::scankey(u16 _delay)
{
	
			
//			if(m_delay<_delay) return;
//			 m_delay=0;
			
			if(keyCtrl[0].presskey<1)	
		{
			//if(GPIO_ReadInputDataBit(GPIOD,GPIO_Pin_11) == 0 )	 //按下OK键
			if(get(KEY_OK)==DOWN)
			 {	
								 keyCtrl[0].presskey++;
						
			 }
			 else
			 {
					keyCtrl[0].presskey=0;
			 }
		 }
		else
		{
			
			//if(GPIO_ReadInputDataBit(GPIOD,GPIO_Pin_11) ==1 )	 //释放OK键触发
			 if(get(KEY_OK)==UP)
			 {	
								 m_vkey=KEYENTER;
									keyCtrl[0].presskey=0;
						
			 }
			 
			
		}

		if(keyCtrl[1].presskey<1)	
		{
			//if(GPIO_ReadInputDataBit(GPIOD,GPIO_Pin_12) == 0 )	 //按下下键
			 if(get(KEY_DOWN)==DOWN)
			 {	
								 keyCtrl[1].presskey++;
						
			 }
			 else
			 {
					keyCtrl[1].presskey=0;
			 }
		 }
		else
		{
			
			//if(GPIO_ReadInputDataBit(GPIOD,GPIO_Pin_12) ==1 )	 //释放下键触发
			 if(get(KEY_DOWN)==UP)
			 {	
								 m_vkey=KEYDOWN;        
								 keyCtrl[1].presskey=0;
				         keyCtrl[1].keyConut=0;
			 }
			 
						 keyCtrl[1].keyConut++;
					 if(keyCtrl[1].keyConut==10)//按下连继按键触发
					 {
						 m_vkey=KEYDOWN;
						 keyCtrl[1].keyConut=0;
					 }

			 
			
		}


		if(keyCtrl[2].presskey<1)	
		{
			//if(GPIO_ReadInputDataBit(GPIOD,GPIO_Pin_13) == 0 )	 //按下上键
			 if(get(KEY_UP)==DOWN)
			 {	
								 keyCtrl[2].presskey++;
						
			 }
			 else
			 {
					keyCtrl[2].presskey=0;
			 }
		 }
		else
		{
			
			//if(GPIO_ReadInputDataBit(GPIOD,GPIO_Pin_13) ==1 )	 //释放上键触发
			if(get(KEY_UP)==UP)
			 {	
								 m_vkey=KEYUP;
								 keyCtrl[2].presskey=0;
				          keyCtrl[2].keyConut=0;
			 }
			 
					 keyCtrl[2].keyConut++;
					 if(keyCtrl[2].keyConut==10)//按下连继按键触发
					 {
						 m_vkey=KEYUP;
						 keyCtrl[2].keyConut=0;
					 }
			 
			
		}


		if(keyCtrl[3].presskey<1)	
		{
			//if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_0) == 0 )	 //按下ESC键
			if(get(KEY_ESC)==DOWN)
			 {	
								keyCtrl[3].presskey++;
						
			 }
			 else
			 {
				 keyCtrl[3].presskey=0;
			 }
		 }
		else
		{
			
			//if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_0) ==1 )	 //释放ESC键触发
			 if(get(KEY_ESC)==UP)
			 {	
								 m_vkey=KEYESC;
								 keyCtrl[3].presskey=0;
				          keyCtrl[3].keyConut=0;
				         resetCount=0;
			 }
			 
			  keyCtrl[3].keyConut++;
					 if(keyCtrl[3].keyConut==10)//按下连继按键触发
					 {
						 //m_vkey=KEYUP;
						 keyCtrl[3].keyConut=0;
						 resetCount++;
					 }
			 
			
		}
}
