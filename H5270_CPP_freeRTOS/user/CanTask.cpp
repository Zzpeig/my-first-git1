#include "GolabelPara.h"


void CAN_Task(void * pvParameters)
{
   CanBuf rbuf ;
	
	 u8 canRutern=0;
	
	
	while(1)
	{   /*-----------------------雷能协义------------------------------*/
	     while(pgcan->onRecvFrame(0,&rbuf)==true)//历遍所有缓冲数据帧 
		   {                                       //并将模块数据传到pModuledata中
          
			       canRutern=pcanruleln->DuleWithData(&rbuf);
			       if(canRutern==SET_ADDR)
							    break;
								
				     
				}		 
							if(canRutern==SET_ADDR)//地址分配设置
						 {
							 pgcan->SendData(&rbuf);
						 }
        						 
						 else if(pcanruleln->SendCmd(&rbuf)==true)//突发命令
						 {  
							pgcan->SendData(&rbuf);
							
						 }
						 else if(pcanruleln->PollingModuleCmd(&rbuf)==true)//周期轮询协议中的命令
						 { 
									pgcan->SendData(&rbuf); 
							   
						 }
					 
					
					 
						 
						 
						 pcanruleln->ModuleOnLineDetect();
						 
						 
						 
				     vTaskDelay(40 / portTICK_RATE_MS);		 
		 }		
}
