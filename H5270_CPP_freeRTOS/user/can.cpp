#include "can.h"
#include "stm32f10x.h"

#define SEND_BUF1 2
#define SEND_BUF2 8
#define RECV_BUF1 20
#define RECV_BUF2 14
#define RECV_BUF3 18
CanPort *gCanIRQport[2]={NULL};



#ifdef __cplusplus
 extern "C" {
#endif
	 
void USB_LP_CAN1_RX0_IRQHandler(void)
{
	  gCanIRQport[0]->rIRQpfn();
}	 

void USB_HP_CAN1_TX_IRQHandler(void)
{
	 gCanIRQport[0]->sIRQpfn();
}
	 

/*
void CAN1_RX0_IRQHandler(void)
{
	  gCanIRQport[0]->rIRQpfn();
}

void CAN1_TX_IRQHandler(void)
{
	 gCanIRQport[0]->sIRQpfn();
}
void CAN2_RX0_IRQHandler(void)
{
	  gCanIRQport[1]->rIRQpfn();
}
void CAN2_TX_IRQHandler(void)
{
	 gCanIRQport[1]->sIRQpfn();
}

void CAN2_RX1_IRQHandler(void)
{
	  	CanRxMsg RxMessage;
  
    RxMessage.StdId=0x00;       // 标准帧ID
    RxMessage.ExtId=0x00;       // 扩展帧ID
    RxMessage.IDE=0;            // 帧类型 CAN_ID_STD为标准帧，CAN_ID_EXT为扩展帧
    RxMessage.DLC=0;            // 数据长度
    RxMessage.FMI=0;            // 过滤器
    RxMessage.Data[0]=0x00;     // 数据内容
    RxMessage.Data[1]=0x00;




			
			  CAN_Receive(CAN2,CAN_FIFO1,&RxMessage);
					
	      gCanIRQport[1]->WriteToRecvBuf(gCanIRQport[1]->precvdat1,&RxMessage);
}
*/

#ifdef __cplusplus
}
#endif	
CanPort::CanPort()
{
}
CanPort::~CanPort()
{
	vPortFree(psenddat);
	vPortFree(precvdat0);
	if(precvdat1!=NULL)
	 vPortFree(precvdat1);
	
	psenddat=NULL;
	precvdat0=NULL;
	precvdat1=NULL;
}
u32  MenSize1;
void CanPort::Init(CAN_TypeDef * CANx,u32 bouad)
{
	   CAN_InitTypeDef        CAN_InitStructure;
     CAN_FilterInitTypeDef  CAN_FilterInitStructure;
    u8 tmp;

     _CANx=CANx;
	   _bouad=bouad;
    // _bouad = 250000/_bouad;
	
     // tmp = 9*(u8)_bouad;
	     tmp=2000000/bouad;
      _rendflag=0;
	
	 if(_CANx==CAN1){ gCanIRQport[0]=this;
	   vNew(psenddat,Queue<CanBuf>,SEND_BUF1);
		  vNew(precvdat0,Queue<CanBuf>,RECV_BUF1);
		   precvdat1=NULL;
		 
	 }
	else if(CANx==CAN2){ gCanIRQport[1]=this;
	   vNew(psenddat,Queue<CanBuf>,SEND_BUF2);
		 vNew(precvdat0,Queue<CanBuf>,RECV_BUF2);
		 vNew(precvdat1,Queue<CanBuf>,RECV_BUF3);
	 }
	
	 
//   psenddat=(Queue<CanBuf> *)pvPortMalloc (sizeof(Queue<CanBuf>));
//	 psenddat->Init(SEND_BUF);
//	

//	 precvdat=(Queue<CanBuf> *)pvPortMalloc (sizeof(Queue<CanBuf>));
//	 precvdat->Init(RECV_BUF); 
	
	
  
	  
	
    CAN_DeInit(_CANx);
    CAN_StructInit(&CAN_InitStructure);

    // 配置初始化数据及CAN工作模式
    // 时间触发模式选择
    CAN_InitStructure.CAN_TTCM = DISABLE;
    // 自动离线管理
    CAN_InitStructure.CAN_ABOM = ENABLE;
    // 自动唤醒模式
    CAN_InitStructure.CAN_AWUM = DISABLE;
    // 自动重传输模式
    CAN_InitStructure.CAN_NART = DISABLE;
    // 锁定接受FIFO
    CAN_InitStructure.CAN_RFLM = DISABLE;
    // 发送FIFO优先级
    CAN_InitStructure.CAN_TXFP = DISABLE;
    // CAN工作模式
    CAN_InitStructure.CAN_Mode = CAN_Mode_Normal;

    // 波特率设定相关   eg.36000000/(1+8+7)/9 = 250000bps
//    CAN_InitStructure.CAN_SJW = CAN_SJW_1tq;
//    CAN_InitStructure.CAN_BS1 = CAN_BS1_8tq;
//    CAN_InitStructure.CAN_BS2 = CAN_BS2_7tq;
//    CAN_InitStructure.CAN_Prescaler = tmp;

    // 波特率设定相关   eg.36000000/(1+9+8)/4 = 500000bps
    CAN_InitStructure.CAN_SJW = CAN_SJW_1tq;
    CAN_InitStructure.CAN_BS1 = CAN_BS1_9tq;
    CAN_InitStructure.CAN_BS2 = CAN_BS2_8tq;
    CAN_InitStructure.CAN_Prescaler = tmp;

    CAN_Init(_CANx,&CAN_InitStructure);

    // 配置接受滤波器
	if(_CANx==CAN1)
		{
				// 滤波器序号
				CAN_FilterInitStructure.CAN_FilterNumber = 0;
//			if(_CANx==CAN2)
//      CAN_FilterInitStructure.CAN_FilterNumber = 14;
				// 设置滤波器模式
				CAN_FilterInitStructure.CAN_FilterMode = CAN_FilterMode_IdMask;     // 标识符屏蔽位模式
				// 设置滤波器位宽
				CAN_FilterInitStructure.CAN_FilterScale = CAN_FilterScale_32bit;    // 32位位宽
				// 详细过滤规则设定相关
				CAN_FilterInitStructure.CAN_FilterIdHigh = 0x0000;
				CAN_FilterInitStructure.CAN_FilterIdLow = 0x0000;
				CAN_FilterInitStructure.CAN_FilterMaskIdHigh = 0x0000;
				CAN_FilterInitStructure.CAN_FilterMaskIdLow = 0x0000;
				// 设定指向滤波器的接受FIFO序号
				CAN_FilterInitStructure.CAN_FilterFIFOAssignment = 0;
				// 启动滤波器
			 CAN_FilterInitStructure.CAN_FilterActivation = ENABLE;     // 不使用接受滤波
			 CAN_FilterInit(&CAN_FilterInitStructure);
		}
		if(_CANx==CAN2)
		{
			 u32 FilterID=0;
			         ((PCid*)(&FilterID))->st_CID1=DEVICE_PARA; //设备参数 
			             FilterID=FilterID<<3;//左对齐
			              FilterID= FilterID+4;//扩展帧，数据帧
			  u32 FilterMasK=0;          
			         ((PCid*)(&FilterMasK))->st_CID1=CID1_MASK; //CID1为5位，b(11111)=31 关注CID1所有位
		                     FilterMasK=FilterMasK<<3;//左对齐
			                   FilterMasK= FilterMasK+6;//将扩展帧，数据帧过滤出来，不过滤远程帧
			
			    // 滤波器序号
				CAN_FilterInitStructure.CAN_FilterNumber = 14;//CAN2第一个过滤组
    // 设置滤波器模式
					CAN_FilterInitStructure.CAN_FilterMode = CAN_FilterMode_IdMask;     // 标识符屏蔽位模式
					// 设置滤波器位宽
					CAN_FilterInitStructure.CAN_FilterScale = CAN_FilterScale_32bit;    // 32位位宽
					// 详细过滤规则设定相关
					CAN_FilterInitStructure.CAN_FilterIdHigh = FilterID>>16;
					CAN_FilterInitStructure.CAN_FilterIdLow = (u16)FilterID;
					CAN_FilterInitStructure.CAN_FilterMaskIdHigh = FilterMasK>>16;
					CAN_FilterInitStructure.CAN_FilterMaskIdLow = (u16)FilterMasK;
					// 设定指向滤波器的接受FIFO序号
					CAN_FilterInitStructure.CAN_FilterFIFOAssignment = 0;//由于默认优先使用FIFO0，所以在FIFO0设置过滤器
					// 启动滤波器
				 CAN_FilterInitStructure.CAN_FilterActivation = ENABLE;     // 使用接受滤波
				 CAN_FilterInit(&CAN_FilterInitStructure);
				 

         FilterID=0;
			         ((PCid*)(&FilterID))->st_CID1=REMOTE_CONTROL; //设备参数 
							 ((PCid*)(&FilterID))->st_CID2=0x080;//抓取时间同步帧
			             FilterID=FilterID<<3;//左对齐
			              FilterID= FilterID+4;//扩展帧，数据帧
			  FilterMasK=0;          
			         ((PCid*)(&FilterMasK))->st_CID1=CID1_MASK; //CID1为5位，b(11111)=31 关注CID1所有位
							 ((PCid*)(&FilterMasK))->st_CID2=CID2_MASK;//关注CID2所有位
		                     FilterMasK=FilterMasK<<3;//左对齐
			                   FilterMasK= FilterMasK+4;//将扩展帧，数据帧过滤出来，不过滤远程帧


           
         			 // 滤波器序号
				CAN_FilterInitStructure.CAN_FilterNumber = 15;//CAN2第二个过滤组
    // 设置滤波器模式
					CAN_FilterInitStructure.CAN_FilterMode = CAN_FilterMode_IdMask;     // 标识符屏蔽位模式
					// 设置滤波器位宽
					CAN_FilterInitStructure.CAN_FilterScale = CAN_FilterScale_32bit;    // 32位位宽
					// 详细过滤规则设定相关
					CAN_FilterInitStructure.CAN_FilterIdHigh =  FilterID>>16;
					CAN_FilterInitStructure.CAN_FilterIdLow = (u16)FilterID;
					CAN_FilterInitStructure.CAN_FilterMaskIdHigh =FilterMasK>>16;
					CAN_FilterInitStructure.CAN_FilterMaskIdLow = (u16)FilterMasK;
					// 设定指向滤波器的接受FIFO序号
					CAN_FilterInitStructure.CAN_FilterFIFOAssignment = 0;//由于默认优先使用FIFO0，所以在FIFO0设置过滤器
					// 启动滤波器
				 CAN_FilterInitStructure.CAN_FilterActivation = ENABLE;     // 使用接受滤波
				 CAN_FilterInit(&CAN_FilterInitStructure);
				 
				 	CAN_ITConfig(_CANx,CAN_IT_FMP1, ENABLE);  // 初始化中断为: 接受FIFO0挂号中断允许
					
					
				 FilterID=0;
			         ((PCid*)(&FilterID))->st_CID1=TOTAL; //统计帧
			             FilterID=FilterID<<3;//左对齐
			              FilterID= FilterID+4;//扩展帧，数据帧
			  FilterMasK=0;          
			         ((PCid*)(&FilterMasK))->st_CID1=CID1_MASK; //CID1为5位，b(11111)=31 关注CID1所有位
		                     FilterMasK=FilterMasK<<3;//左对齐
			                   FilterMasK= FilterMasK+6;//将扩展帧，数据帧过滤出来，不过滤远程帧


           
         			 // 滤波器序号
				CAN_FilterInitStructure.CAN_FilterNumber = 16;//CAN2第二个过滤组
    // 设置滤波器模式
					CAN_FilterInitStructure.CAN_FilterMode = CAN_FilterMode_IdMask;     // 标识符屏蔽位模式
					// 设置滤波器位宽
					CAN_FilterInitStructure.CAN_FilterScale = CAN_FilterScale_32bit;    // 32位位宽
					// 详细过滤规则设定相关
					CAN_FilterInitStructure.CAN_FilterIdHigh =  FilterID>>16;
					CAN_FilterInitStructure.CAN_FilterIdLow = (u16)FilterID;
					CAN_FilterInitStructure.CAN_FilterMaskIdHigh =FilterMasK>>16;
					CAN_FilterInitStructure.CAN_FilterMaskIdLow = (u16)FilterMasK;
					// 设定指向滤波器的接受FIFO序号
					CAN_FilterInitStructure.CAN_FilterFIFOAssignment = 0;//由于默认优先使用FIFO0，所以在FIFO0设置过滤器
					// 启动滤波器
				 CAN_FilterInitStructure.CAN_FilterActivation = ENABLE;     // 使用接受滤波
				 CAN_FilterInit(&CAN_FilterInitStructure);
				 
				 	CAN_ITConfig(_CANx,CAN_IT_FMP1, ENABLE);  // 初始化中断为: 接受FIFO0挂号中断允许	
					
					
					
					


			 // 滤波器序号
				CAN_FilterInitStructure.CAN_FilterNumber = 17;//CAN2第三个过滤组
    // 设置滤波器模式
					CAN_FilterInitStructure.CAN_FilterMode = CAN_FilterMode_IdMask;     // 标识符屏蔽位模式
					// 设置滤波器位宽
					CAN_FilterInitStructure.CAN_FilterScale = CAN_FilterScale_32bit;    // 32位位宽
					// 详细过滤规则设定相关
					CAN_FilterInitStructure.CAN_FilterIdHigh = 0x0000;
					CAN_FilterInitStructure.CAN_FilterIdLow = 0x0000;
					CAN_FilterInitStructure.CAN_FilterMaskIdHigh = 0x0000;
					CAN_FilterInitStructure.CAN_FilterMaskIdLow = 0x0000;
					// 设定指向滤波器的接受FIFO序号
					CAN_FilterInitStructure.CAN_FilterFIFOAssignment = 1;//将不过滤的数据分去FIFO1
					// 启动滤波器
				 CAN_FilterInitStructure.CAN_FilterActivation = ENABLE;     // 使用接受滤波
				 CAN_FilterInit(&CAN_FilterInitStructure);
				 
				 	CAN_ITConfig(_CANx,CAN_IT_FMP1, ENABLE);  // 初始化中断为: 接受FIFO1挂号中断允许
					
					
					
					
					
					
					
					
					
					
					
					
					
					
					
		}
		
		
		
		
		
		
		

    // 初始化中断为: 接受FIFO0挂号中断允许
  CAN_ITConfig(_CANx,CAN_IT_FMP0, ENABLE);
		

	CAN_ITConfig(_CANx,CAN_IT_TME, ENABLE);
}

u8 CanPort::SendCanMessage(PCanBuf data)
{
	CanTxMsg TxMessage;
    u8 TransmitMailbox = 0;
	u32 i;
	if(data->ide == 1)    // 扩展帧
    {
        TxMessage.IDE = CAN_ID_EXT;
        TxMessage.ExtId = data->id;
    }
    else                                    // 标准帧
    {
        TxMessage.IDE = CAN_ID_STD;
        TxMessage.StdId = data->id;
    }
	if(data->rtr == 1)   // 远程帧
    {
        TxMessage.RTR = CAN_RTR_REMOTE;
    }
    else
    {
       TxMessage.RTR = CAN_RTR_DATA;       // 数据帧
       TxMessage.DLC = data->dlc;   //数据长度
		for(i=0;i<8;i++)
			TxMessage.Data[i] =data->data[i];
   }
	// 发送数据，返回此次发送所使用的邮箱号码，如果没有空邮箱，则返回CAN_NO_MB
        TransmitMailbox = CAN_Transmit(_CANx,&TxMessage);
		if(CAN_NO_MB==TransmitMailbox)
			return FALSE;
 	return TRUE;
}

u8 CanPort:: SendData(PCanBuf pdat)
{
	  if(psenddat==NULL) return 0;//发送队列为空时，返回0
	   if(psenddat->IsEmpty())
		 { 
			 CAN_ITConfig(_CANx,CAN_IT_TME, ENABLE);
			  if(SendCanMessage(pdat)==TRUE)
			 { 
				 return 2;//成功发送返回2
				} 
			 else
			 {
				  if(psenddat->push(* pdat))
			       return 1;//成功写入发送队列返回1
			    else
				     return 0;//写入发送队列失败返回0
			 }
				 
		 }
		 else{
			 if(psenddat->push(* pdat))
			       return 1;//成功写入发送队列返回1
			 else
				     return 0;//写入发送队列失败返回0
		 }
			 
}

void CanPort:: sIRQpfn(void)
{
	       if(psenddat->IsEmpty())
				 {
					
					 CAN_ITConfig(_CANx,CAN_IT_TME, DISABLE);//发送队列空，关中断
				 }
				 else{
					
	        //SendCanMessage( &psenddat->top());//不为空，发送队列中的，数据
					 if(SendCanMessage(&psenddat->top())==TRUE)
					   {
						      psenddat->pop();//弹出已发送数据
						 }
					   else
						 {
							 //发送失败，不弹出数据
						 }
				 }
}


void CanPort::WriteToRecvBuf(Queue<CanBuf> *_precvdat,CanRxMsg* RxMessage)
{
	CanBuf rbuf;
	u32 i;

	  if( _precvdat==NULL)return ;
	  if( _precvdat->IsFull())return ;
		
	 	if(RxMessage->IDE == CAN_ID_STD)
	 	{
	 		rbuf.ide=0;
			rbuf.id=RxMessage->StdId;
	 	}
		else
		{
			rbuf.ide=1;
			rbuf.id=RxMessage->ExtId;
		}
		if( CAN_RTR_REMOTE==RxMessage->RTR)
			{
				rbuf.rtr=1;
			}
		else
			{
				rbuf.rtr=0;
				rbuf.dlc=RxMessage->DLC;
				for(i=0;i<8;i++)
					rbuf.data[i]=RxMessage->Data[i];
			}
		
        _precvdat->push(rbuf);
}





void CanPort::rIRQpfn(void)
{
	CanRxMsg RxMessage;
  
    RxMessage.StdId=0x00;       // 标准帧ID
    RxMessage.ExtId=0x00;       // 扩展帧ID
    RxMessage.IDE=0;            // 帧类型 CAN_ID_STD为标准帧，CAN_ID_EXT为扩展帧
    RxMessage.DLC=0;            // 数据长度
    RxMessage.FMI=0;            // 过滤器
    RxMessage.Data[0]=0x00;     // 数据内容
    RxMessage.Data[1]=0x00;




			
			  CAN_Receive(_CANx,CAN_FIFO0,&RxMessage);
					_rendflag=1;
	      WriteToRecvBuf(precvdat0,&RxMessage);
	    

}






bool CanPort::onRecvFrame(u8 _fifo,CanBuf *prbuf)
{ 

	  Queue<CanBuf> *_precvdat;
	  if(_fifo==0)
		{
			 _precvdat=precvdat0;
		}
		else
		{
			_precvdat=precvdat1;
		}
		
	  if( _precvdat==NULL) return false ;
	  if( _precvdat->IsEmpty())return false;
	  if(prbuf==NULL)return false;
	   *prbuf=_precvdat->top();
	   _precvdat->pop();
	       return true;

	
}




