#include"GolabelPara.h"



	
void SCREEN_Task(void * pvParameters)
{ 
//	u8 gledonoff=1;//占用 ScreenTask任务栈空间
	while(1)
	{
		 
		 
		  RTC_Get();
		
	   
		 pModule->AssignAndGetData();
		 pMonitor->MonitorOnTick();
		 pScreen->HMI();
		   
//		   if(gscreensleep==0)
//				{
//					
//					pScreen->ClearScreen();
//					if(gledonoff==0)
//					{
//						gledonoff=1;
//						
//		        pgIO->setOnOff(RUN_LED);
//					}
//					
//				}
//				else
//				{
//					
//					  pgIO->set(RUN_LED,LED_ON);
//				}
		
		
		
	    pbattCap->Update();
		  pScreen->FreshGram();
		  OnTickSetPara(pScreen);

		 vTaskDelay(300 / portTICK_RATE_MS);	
	}
}
