#include "ADC.h"
#include "DiDo.h"
#include <math.h>


volatile u16 uADCvalue[NUMOFADCBUF*NUMOFADCCHN] = {0};

u32 AD_channel[NUMOFADCCHN];

void AdcInit(void)
{
   ADC_InitTypeDef ADC_InitStructure;
	 DMA_InitTypeDef DMA_InitStructure;

 
	RCC_ADCCLKConfig(RCC_PCLK2_Div6);
	
  ADC_DeInit(ADC1);
  ADC_InitStructure.ADC_Mode =ADC_Mode_Independent;//工作在独立模式 
  ADC_InitStructure.ADC_ScanConvMode =ENABLE;//多通道扫描//DISABLE;//工作在单通道模式
  ADC_InitStructure.ADC_ContinuousConvMode =DISABLE;//单次模式
  ADC_InitStructure.ADC_ExternalTrigConv =ADC_ExternalTrigConv_None;//转换由软件而不是外部触发启动 
  ADC_InitStructure.ADC_DataAlign =ADC_DataAlign_Right;//数据右对齐
  ADC_InitStructure.ADC_NbrOfChannel =NUMOFADCCHN;//9通道;//通道数目
  ADC_Init(ADC1,&ADC_InitStructure);


	  
	   ADC_RegularChannelConfig(ADC1, ADC_Channel_10, 1,ADC_SampleTime_13Cycles5);//负载分路1电流测量
     ADC_RegularChannelConfig(ADC1, ADC_Channel_11, 2,ADC_SampleTime_13Cycles5);//负载分路2电流测量
     ADC_RegularChannelConfig(ADC1, ADC_Channel_12, 3,ADC_SampleTime_13Cycles5);//负载分路3电流测量
		 ADC_RegularChannelConfig(ADC1, ADC_Channel_13, 4,ADC_SampleTime_13Cycles5);//市电传感器输入电压测量
     ADC_RegularChannelConfig(ADC1, ADC_Channel_14, 5,ADC_SampleTime_13Cycles5);//市电输入状态检测
	   ADC_RegularChannelConfig(ADC1, ADC_Channel_15, 6,ADC_SampleTime_13Cycles5);//油机1传感器输入检测
		 ADC_RegularChannelConfig(ADC1, ADC_Channel_0,  7,ADC_SampleTime_13Cycles5);// 油机2传感器输入检测
		 ADC_RegularChannelConfig(ADC1, ADC_Channel_9, 8,ADC_SampleTime_13Cycles5);//直流输入2电压测量

		 
//	   ADC_RegularChannelConfig(ADC1, ADC_Channel_16, 8, ADC_SampleTime_239Cycles5 );//内部温度会传感器
//	   ADC_RegularChannelConfig(ADC1, ADC_Channel_17, 9,ADC_SampleTime_239Cycles5); 	//校准通道，内部1.2校准输入 
			
	 ADC_TempSensorVrefintCmd(ENABLE);  //开启内部温度传感器及内部校准 
	 

  ADC_Cmd(ADC1,ENABLE);//使能ADC1

   // 开启ADC的DMA支持（要实现DMA功能，还需独立配置DMA通道等参数）
    ADC_DMACmd(ADC1, ENABLE);

  ADC_ResetCalibration(ADC1);//重置校准ADC1寄存器
  while(ADC_GetResetCalibrationStatus(ADC1));//获取ADC重置校准寄存器的状态 
  ADC_StartCalibration(ADC1);//开始ADC1的校准状态 
  while(ADC_GetCalibrationStatus(ADC1)){;}//等待校准完成
 // ADC_SoftwareStartConvCmd(ADC1,ENABLE);//使能ADC1的软件转换启动功能
 
    


//DMA配置

    DMA_DeInit(DMA1_Channel1);
    DMA_InitStructure.DMA_PeripheralBaseAddr = ADC1_DR_Address; 	// 外设地址
    DMA_InitStructure.DMA_MemoryBaseAddr = (u32)&uADCvalue; 			// 内存地址
    DMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralSRC; 				// 外设为数据来源
    DMA_InitStructure.DMA_BufferSize = NUMOFADCBUF*NUMOFADCCHN; 							// 缓冲区大小
    DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable; 		// 外设地址寄存器不变
    DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable; 				// 内存地址递增
    DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_HalfWord; 	// 数据宽度16位
    DMA_InitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_HalfWord; 	// 数据宽度16位

    DMA_InitStructure.DMA_Mode = DMA_Mode_Circular; 				// 缓存循环模式
    DMA_InitStructure.DMA_Priority = DMA_Priority_High; 			// DMA优先级高
    DMA_InitStructure.DMA_M2M = DMA_M2M_Disable; 					// 内存到内存传输关闭
    DMA_Init(DMA1_Channel1, &DMA_InitStructure);
    //配置完成后，启动DMA通道
    DMA_Cmd(DMA1_Channel1, ENABLE);
 
}


void StartAdc(void)
{
  ADC_SoftwareStartConvCmd(ADC1,ENABLE);//启动转换
}

void StopAdc(void)
{
 ADC_SoftwareStartConvCmd(ADC1,DISABLE);//启动转换
}






s16 temperature;
float temp2;
void ReadADCResult(void)
{u8 i,k;
 u32 result=0;	
  
	    StartAdc() ;
	      for(i=0;i<200;i++);
	      for(i=0;i<200;i++);
	
	for(k=0;k<NUMOFADCCHN;k++)
	   {
	     for(i=0;i<NUMOFADCBUF;i++)
	     {
				   //result+=uADCvalue[i*NUMOFADCCHN+k];
//				  if(k<6)
//					result+=uADCvalue[i*NUMOFADCCHN+k]*1000/uADCvalue[i*NUMOFADCCHN+8];
//					else
					result+=uADCvalue[i*NUMOFADCCHN+k];
			 }
			 
			 AD_channel[k]=result;
			    result=0;
			 
			//  if(k==6)
			// 											{
															
			// 												float ftmp,ftmp1;
													
			// 												 ftmp=(float)3.3* AD_channel[k]/4096/48;//u1	(AD_channel[k]为48次采样结果的累加和，因此除以48)
			// 												  /*
            //                                      //ftmp=(float)log(0.47*ftmp/(3.38-ftmp));//0.47  上拉电阻为4.7K,温度传感器基准电阻为10K 4700/10000=0.47
			// 												  */
			// 												   //Rt,R2=30K,R1=10K （三电阻按顺序串联）,电阻串联分压求得Rt=12*R1/u1-(R1+R2)
			// 												                         //温度曲线Rt/Ro=e^B*(1/T1-1/T2),B=3950,Ro=10K,T1=273.15+t ,T2=273.15+25=298.15
			// 												                         //令A=log(Rt/Ro)/B,则 A=1/T1-1/T2
			// 												                         //ftmp=log(Rt/10K)=log((12*10K/u1-40K)/10K)=log(12/u1-4),取C=log(Rt/Ro),则A=C/B
			// 												                         //T1=1/(A+1/T2)=T2/T2*A+1=T2/(T2*(C/B)+1)=t+273.15
			// 												                         //t=T2/(T2*(C/B)+1)-273.15=(T2-273.15*((T2*(C/B)+1)))/(T2*(C/B)+1)
			// 										                         	 	 //t=(T2-273.15-273.15*(T2*(C/B)))/(T2*(C/B)+1)
			// 												                         //t=(25-273.15*(T2*(C/B)))/((T2*(C/B))+1)
															
			// 												  ftmp= log(11.8/ftmp-4);//C 

	        //                       ftmp=(float)298.15*ftmp/3950;//T2*(C/B)
            //                     ftmp=(float)(25-273.15*ftmp)/(ftmp+1);//(25-273.15*(T2*(C/B)))//((T2*(C/B))+1)
															
			// 												        temperature=ftmp*100;
			// 											}	






														
			 
			 
			 
		 }
	
	
	
}





