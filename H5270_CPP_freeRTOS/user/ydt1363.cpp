#include "GolabelPara.h"
//将小端模式数据转为大端模式数据
u16 LittleToBig(u16 val)
{
	u8 *pval=(u8 *)&val;
	  return (u16)((pval[0]<<8)+pval[1]);
}

u8 AsciitoHex(u8 *op,u8* pdat)
{ u8 i=2,tmp;
	  if(*pdat<0x30||*pdat>0x46) return 0;
	    if(*(pdat+1)<0x30||*(pdat+1)>0x46) return 0;
	   *op=0;
	while(i--)
	{
	    if( *pdat<0x40)
			{
				  tmp=*pdat-0x30;
				
			}
			if(*pdat>0x40)
			{
				tmp=*pdat-0x37;
			}
			   pdat++;
			
			  *op=*op|(tmp<<(i*4));
		}
	  return 1;
}
//将4个ACSII合成为一个16位数 数据为0~9 A~F
u16 AsciitoHex16(u8* pdat)//16位ASCii码转为16进制码
{ u8 i=4,tmp;
	  if(*pdat<0x30||*pdat>0x46) return 0;
	    if(*(pdat+1)<0x30||*(pdat+1)>0x46) return 0;
	      if(*(pdat+2)<0x30||*(pdat+2)>0x46) return 0;
	         if(*(pdat+3)<0x30||*(pdat+3)>0x46) return 0;
	   u16 result=0;
	while(i--)
	{
	    if( *pdat<0x40)
			{
				  tmp=*pdat-0x30;
				
			}
			if(*pdat>0x40)
			{
				tmp=*pdat-0x37;
			}
			   pdat++;
			
			  result=result|(tmp<<(i*4));
		}
	  return result;
}

u32 AsciitoHex32(u8* pdat)//32位ASCii码转为16进制码
{ u8 i=8,tmp;
	  if(*pdat<0x30||*pdat>0x46) return 0;
	    if(*(pdat+1)<0x30||*(pdat+1)>0x46) return 0;
	      if(*(pdat+2)<0x30||*(pdat+2)>0x46) return 0;
	         if(*(pdat+3)<0x30||*(pdat+3)>0x46) return 0;
	if(*(pdat+4)<0x30||*(pdat+4)>0x46) return 0;
	    if(*(pdat+5)<0x30||*(pdat+5)>0x46) return 0;
	      if(*(pdat+6)<0x30||*(pdat+6)>0x46) return 0;
	         if(*(pdat+7)<0x30||*(pdat+7)>0x46) return 0;
	   u32 result=0;
	while(i--)
	{
	    if( *pdat<0x40)
			{
				  tmp=*pdat-0x30;
				
			}
			if(*pdat>0x40)
			{
				tmp=*pdat-0x37;
			}
			   pdat++;
			
			  result=result|(tmp<<(i*4));
		}
	  return result;
}





u8 HextoAscii(u8 *op,u8* pdat)//16进制码A转为ASCii码
{ u8 i=2,tmp;
	
	 while(i--)
	{
	   tmp=(*pdat>>(4*i))&0x0f;
			if(tmp<10)
			{
				*op=tmp+0x30;
			}
			else
	    {
				*op=tmp+0x37;
			}
			  op++;
	    
	}
	    return 0;
}

u16 GetPackLen(ytd1363data *pytd,u16 length,u16 *plen)//取得数据包长度
{
	  u8 len=0,typelen=1;
    u16 datalen=length ;
	
//	testpytd=pytd;
//	testlen=0;
	
	    while(pytd[len].st_type!=0)
			{
				u8 looptimes=pytd[len].len&0x3f;
				u8 type=pytd[len].st_type&0x07;
				       if((type==TYPE_FOURBYTE)||(type==TYPE_FOURBYTE_L))
							 {
								  typelen=4;
							 }
							 else if(type==TYPE_TWOBYTE)
							 {
								  typelen=2;
							 }
							 else
				       {
								  typelen=1;
							 }
				
				
				
				if((pytd[len].st_type&TYPE_EXTERN)==TYPE_EXTERN)
				{
				     ytd1363data *pytd2= (ytd1363data *)pytd[len].pdata;
					       if(pytd2==NULL) 
									 return 0;
						   for(u8 i=0;i<looptimes;i++)
						  {
						    datalen=GetPackLen(pytd2,datalen,NULL);
						  }
						    datalen+=2;
							
				}
				else if((looptimes>1)&&(pytd[len].pdata!=NULL))
				{ 
					
				
						     datalen+=typelen*2*looptimes+2;//计算扩展长度，加2为标记扩展数位置的长度
					
				}
				else
				{
				      	datalen+=typelen*2;//计算一般数据长度
					
				}
				  len++;
//				testlen=len;
			}
	
	      if(plen!=NULL)
					*plen=len;
					
	return datalen;

}

u8 * Getdata(ytd1363data *pytd ,u8 kp,u8  *pdatbase,u16 *plen2)//将1363数据包转换为待发送数据
{
	u8 *pdat=pdatbase ;
  u16 datalen=0, datalen2=0,len=0,base=0;


    if(pytd==NULL) return NULL;
		datalen=GetPackLen(pytd,0,&len);
		
		if(plen2!=NULL)
    *plen2=datalen;
	
			
			//缓存区空间计算
	if(pdatbase==NULL){		
	      pdat=(u8 *)pvPortMalloc(datalen+1);//
		  // pgtestbuff=pdat;
       if(pdat==NULL) return NULL;
	      memset(pdat,0x00,datalen+1);
	   }
			for(u16 i=0;i<len;i++)
			{
				
				u8 looptimes=pytd[i].len&0x3f;
				if(pytd[i].pdata==NULL)
							{//填入自定义数 P
							   if((pytd[i].len&0x80)==0)
								 {
											HextoAscii(&pdat[base],&looptimes);
											base+=2;
								 }
								 else  // 无有效内容，填充空格（0x20）  pytd[i].len=(1xxx xxxx)二进制数
								 {    
									     u8 type=pytd[i].st_type&0x07;
									      if(type==TYPE_ONEBYTE)
												{
													 pdat[base]=0x20;
													 pdat[base+1]=0x20;
													 base+=2;
												}
									      if(type==TYPE_TWOBYTE)
												{
													  for(u8 j=0;j<2; j++) 
													  { pdat[base]=0x20;
															pdat[base+1]=0x20;
													    base+=2;
														}
													  
												}
												if((type==TYPE_FOURBYTE)||(type==TYPE_FOURBYTE_L))
												{
													    for(u8 j=0;j<4; j++) 
													  { pdat[base]=0x20;
															pdat[base+1]=0x20;
													    base+=2;
														}
												}
									 
									 
								 }
								continue;
							}  
					
			  if((looptimes>1)||(looptimes==0)||((pytd[i].st_type&TYPE_EXTERN)==TYPE_EXTERN))
							{//填入扩展数
								HextoAscii(&pdat[base],&looptimes);
								base+=2;
							}
				
				
				
				    if((pytd[i].st_type&TYPE_EXTERN)==0)//扩展循环
				    {
							
							
							
							
							for(u8 k=0;k<looptimes;k++)
							{
								u32 tmpu32;
								  u8 typelen;
								  u8 type=pytd[i].st_type&0x07;
								      if((type==TYPE_FOURBYTE)||(type==TYPE_FOURBYTE_L))typelen=4;
								 else  if(type==TYPE_TWOBYTE)typelen=2;
								 else  typelen=1;
								
									
							   if(typelen==1) 
							  {  
										
										  u8 bittype=pytd[i].st_type&0x07;
										  
										  u32 mask=0;
								   u8 bitlen=pytd[i].len&0xC0;
								
								    
								if(((pytd[i].st_type&TYPE_CIRCLE_ONEBETY)==TYPE_CIRCLE_ONEBETY)&&looptimes>1)
								{     
												
									     		if(bitlen==LEN_FOURBYTE)//选择合适的输入数据字节数//11XX
										{
											     u32  * pu32=(u32 *)pytd[i].pdata; //4字节数据
											     tmpu32=pu32[kp*looptimes];
											
										}
										else if(bitlen==LEN_TWOBYTE)//10XX
										{
											     u16  * pu16=(u16 *)pytd[i].pdata; //双字节数据
											     tmpu32=pu16[kp*looptimes];
										}
										else if(bitlen==LEN_CIRCLE_ONEBETY)//01XX
										{
											     u8  * pu8=(u8 *)pytd[i].pdata; //单字节数据
											    tmpu32=pu8[kp*looptimes+k/8];
										}
										else
										{
											     u8  * pu8=(u8 *)pytd[i].pdata; //单字节数据
											    tmpu32=pu8[kp*looptimes];
										}
									
									
									
									    if(bittype==TYPE_ONEBIT)
												{
														 mask=1;
														mask=mask<<(1*k);
													 tmpu32=mask&tmpu32;
													tmpu32=tmpu32>>(1*k);
													
												}
												else if(bittype==TYPE_TWOBIT)
												{
														mask=3;
														mask=mask<<(2*k);
													 tmpu32=mask&tmpu32;
													tmpu32=tmpu32>>(2*k);
												}
												else if(bittype==TYPE_THREEBIT)
												{
													if(bitlen==LEN_CIRCLE_ONEBETY)//逻辑参数，0时输出为000，1时输出为(pytd[i].st_type&0x70)>>4
													{
														 mask=1;
														mask=mask<<(k%8);
														 tmpu32=mask&tmpu32;
														if(tmpu32!=0)
														{
															 tmpu32=(pytd[i].st_type&0x70)>>4; 
														}
														
													}
													else
													{
															 mask=7;
														mask=mask<<(3*k);
													 tmpu32=mask&tmpu32;
													tmpu32=tmpu32>>(3*k);
													}
												}
									
									
									}
								else
								{   u8 startbit=(pytd[i].st_type&0xF0)>>4;
									   		if(bitlen==LEN_FOURBYTE)//选择合适的输入数据字节数
										{
											     u32  * pu32=(u32 *)pytd[i].pdata; //4字节数据
											     tmpu32=pu32[k+kp*looptimes];
											
										}else if(bitlen==LEN_TWOBYTE)
										{
											     u16  * pu16=(u16 *)pytd[i].pdata; //双字节数据
											     tmpu32=pu16[k+kp*looptimes];
										}
										else
										{
											     u8  * pu8=(u8 *)pytd[i].pdata; //单字节数据
											    tmpu32=pu8[k+kp*looptimes];
										}
									   
									  if(bittype==TYPE_ONEBIT)
												{
														 mask=1;
														mask=mask<<startbit;
													 tmpu32=mask&tmpu32;
													tmpu32=tmpu32>>startbit;
													
												}
												else if(bittype==TYPE_TWOBIT)
												{

														mask=3;
														mask=mask<<startbit;
													 tmpu32=mask&tmpu32;
													tmpu32=tmpu32>>startbit;
												}
												else if(bittype==TYPE_THREEBIT)
												{											
															 mask=7;
														mask=mask<<startbit;
													 tmpu32=mask&tmpu32;
													tmpu32=tmpu32>>startbit;
												}										  
								}
										
										
								
										
										
										
									}
								 else if(typelen==2)
							 	 {
										if((pytd[i].st_type&TYPE_FLOAT)==0)
										{
										 u16  * pu16=(u16 *)pytd[i].pdata;//双字节数据
										 tmpu32=pu16[k+kp*looptimes];
										}
										else
										{
											 float  * pu16=(float *)pytd[i].pdata;//数据为浮点数扩大100倍
											tmpu32=pu16[k+kp*looptimes]*100;
										}
									}
								 else if(typelen==4) //((pytd[i].st_type&0x07)==4)
								 {
										if((pytd[i].st_type&TYPE_FLOAT)==0)
										{
											u32  * pu32=(u32 *)pytd[i].pdata;//四字节数据
											tmpu32=pu32[k+kp*looptimes];
										}
										else
										{
												float  * pu16=(float *)pytd[i].pdata;//数据为浮点数扩大100倍
												tmpu32=pu16[k+kp*looptimes]*100;
										}
									}
								
									
									
								
								if(type!=TYPE_FOURBYTE_L)//其它情况按大端模式传输
								 {
										for(u8 j=0;j<typelen;j++)	
										{
											HextoAscii(&pdat[base],((u8 *)&tmpu32+(typelen-1)-j));
											base+=2;
										}
								 }
								else//4节浮点数按小端模式传输
								 {
										for(u8 j=0;j<typelen;j++)	
											{
												HextoAscii(&pdat[base],((u8 *)&tmpu32+j));
												base+=2;
											}
								 }
								
								
								
								
								
							}
							
				}
				else{//多字节扩展（不确定字节扩展）
					       u16 base2=base;
					      for(u8 k=0;k<looptimes;k++)
								{   
									ytd1363data *pytd2= (ytd1363data *)pytd[i].pdata;
									 Getdata(pytd2,k,&pdat[base2],&datalen2);//递归调用
									  base2+=datalen2;
								}
					     base=base2;
				}
		}
			pdat[base]='\0';
			
			return pdat;

}

u16 Check_Sum(u8* dat,u16 length)//校验和计算
{
   
	u16 i;
	u16 CheckSum=0;

	

	for(i=0;i<length;i++ )
	{
	    CheckSum+=dat[i+1];//跳过SOI
	}


    CheckSum = ~(CheckSum%65536)+1;

	return CheckSum;
}


void  SetYDT1363(ytd1363data *pcid,u8 type,void*pdata,u8 len)//1363数据包设置
{
	static ytd1363data *p=NULL;
	   if(pcid!=NULL)
		 {
			  p=pcid;
		 }

		 if(p!=NULL)
		 {
			 p->st_type=type;
			 p->pdata=pdata;
			 p->len=len;
		 }
	
		 p++;
}


u8 * protocol_TieTa_1363(u8 Ver, u8 COMMAND_GROUP, u8 ADDR_Temp,u8 CID1_Temp,u8 CID2_Temp,u8 * Info_Data )//生成1363协议包头
{
	
   u8 * Point;
	u16 Info_Data_Length;  //Info长度
	u16 Data_Length_TOT;

	u16 Info_Data_Length_S;  //转换后

 
	u16 CheckSum;
	
  u8 LCHKSUM;
  u8 temp;
	
	u8 L1=0;
	u8 L2=0;
	u8 L3=0;
	//u8 myaddr=monitor_addr;
 

 if((CID2_Temp==0x4F)||(CID2_Temp==0x50))//请求版本号，或地址，或用无效地址请求
  {
	   Info_Data_Length=0;
		 CID2_Temp=0;
		 ADDR_Temp=pgSysPara->gmonitorAddr;
	}
 else
 {
	 if(Info_Data!=NULL)
	  {
	   Info_Data_Length = strlen((const char *)Info_Data);//获取字据段长度
	    if( Info_Data_Length <=0  )
			 return 0;
			CID2_Temp=0;
		}
		else
		{
			Info_Data_Length=0;
		 


			
		}
		
		 if(ADDR_Temp!=pgSysPara->gmonitorAddr)	//地址不是本机，且不是查询地址指令不返回任何东西
		 return 0;		
		
 }
			
			 
			
	
	Data_Length_TOT=Info_Data_Length+18;//计算总帧长
  
//   if(COMMAND_GROUP==0xFF)
//	 Data_Length_TOT=Data_Length_TOT+2;//若COMMAND_GROUP为0xFF，再插入2个字节长度	 
			
   Point = (u8*)pvPortMalloc(Data_Length_TOT+1);//获取空间，预留一个空字节
	  if( Point == NULL )
		return 0;		
			

    Point[0] = SOI ; //帧头  
    HextoAscii(&Point[1],&Ver);//版本号
    HextoAscii(&Point[3],&ADDR_Temp);//地址
    HextoAscii(&Point[5],&CID1_Temp);//CID1
    HextoAscii(&Point[7],&CID2_Temp);//CID2



	/******************** Length = LENID + LCHKSUM *******************/
	 L1 =    (u8)(Info_Data_Length>>8)&0x0F;    
	 L2 =  (((u8)Info_Data_Length) &0xF0)>>4;
   L3 =    (u8)Info_Data_Length &0x0F;
	 LCHKSUM =  ~((L1 + L2 + L3)%16) +1  ;
	 LCHKSUM<<=4;
   Info_Data_Length_S = (LCHKSUM<<8)| Info_Data_Length;

     temp=(Info_Data_Length_S&0xff00)>>8;
	   HextoAscii(&Point[9],&temp);//Len1
		 temp=(u8)Info_Data_Length_S;
	   HextoAscii(&Point[11],&temp);//Len2
	
	
	
	 u16 base=13;//数据段开始
	
    //Info 数据
	 if(Info_Data!=NULL)//数据指针不为空
	 {
	   memcpy( (char*)&Point[base],(const char *)Info_Data,Info_Data_Length );
     vPortFree(Info_Data);//释放 Info_Data 所占用的内存
	 }
	 CheckSum = Check_Sum(Point,Data_Length_TOT-6);//扣除SOI 校验和 EOI所占的长度
   base=Data_Length_TOT-5;//第一个校验字节的位置
    
	 temp=(CheckSum&0xff00)>>8;
	 HextoAscii(&Point[base],&temp);//校验字节1
	 base+=2;
	 temp=(u8)CheckSum;
	 HextoAscii(&Point[base],&temp);//校验字节2
	 base+=2;
   Point[base]=EOI;
	 Point[base+1]='\0';
	 return Point;
}






u8 dataflag=0x10;

u8 *set4041(void *p){ 
	u8   * pdat=NULL;
	   ytd1363data *cid4041=(ytd1363data *)pvPortMalloc(sizeof(ytd1363data)*16);
				   ytd1363data *ytdtmp=&cid4041[6];
			
					
	          	u16 *ptemp=(u16 *)pgACmointor;
			  float fdat[11];	
					 fdat[0]=((float)ptemp[0])/100;//VA
					 fdat[1]=((float)ptemp[1])/100;//VB
				   fdat[2]=((float)ptemp[2])/100;//VC
				   fdat[3]=((float)ptemp[3])/10;//f
					 fdat[4]=((float)(*((u32 *)(&ptemp[16]))))/100;//市电电能
					 fdat[5]=((float)ptemp[10])/100;//
				   fdat[6]=((float)ptemp[11])/100;
				   fdat[7]=((float)ptemp[12])/100;
			     fdat[8]=((float)ptemp[13])/100;
			     fdat[9]=0;
			     fdat[10]=0;
	
	
						if(cid4041!=NULL)
						{
							
											SetYDT1363(cid4041,TYPE_ONEBYTE,&dataflag ,1);
											SetYDT1363(NULL,TYPE_EXTERN|TYPE_ONEBYTE,ytdtmp ,1);//交流瓶数据扩展
											SetYDT1363(NULL,TYPE_FOURBYTE_L,&fdat[5],1);//A相电流
							if(pgSysPara->gSinglePhase==0)
							{								
											SetYDT1363(NULL,TYPE_FOURBYTE_L,&fdat[6],1);//B相电流
											SetYDT1363(NULL,TYPE_FOURBYTE_L,&fdat[7],1);//C相电流
							}
							else
							{
							        SetYDT1363(NULL,TYPE_FOURBYTE_L,NULL,0x81);//B相电流
											SetYDT1363(NULL,TYPE_FOURBYTE_L,NULL,0x81);//C相电流 
							}
											
											END_SET_YDT1363
							   
							
							 /////////////交流瓶数据扩展项/////////////
											SetYDT1363(NULL,TYPE_FOURBYTE_L,&fdat[0],1);//A相电压	
                   if(pgSysPara->gSinglePhase==0)	
									 {										 
											SetYDT1363(NULL,TYPE_FOURBYTE_L,&fdat[1],1);//B相电压
											SetYDT1363(NULL,TYPE_FOURBYTE_L,&fdat[2],1);//C相电压 
									 }
									 else
									 {
							
							        SetYDT1363(NULL,TYPE_FOURBYTE_L,NULL,0x81);//B相电压
											SetYDT1363(NULL,TYPE_FOURBYTE_L,NULL,0x81);//C相电压 
									 }
													
											SetYDT1363(NULL,TYPE_FOURBYTE_L,&fdat[3],1);//频率
											SetYDT1363(NULL,TYPE_ONEBYTE,NULL ,5);//自定义数
										  SetYDT1363(NULL,TYPE_FOURBYTE_L,&fdat[4] ,1);//交流总电能
										  SetYDT1363(NULL,TYPE_FOURBYTE_L,NULL ,0x81);//油机电能
											SetYDT1363(NULL,TYPE_FOURBYTE_L,NULL ,0x81);//功率
											SetYDT1363(NULL,TYPE_FOURBYTE_L,NULL ,0x81);//燃料余量
											END_SET_YDT1363//结束标志，用以计算长度
							
							
						}
				
						
						
				   pdat=Getdata(cid4041,0,NULL,NULL);
			      vPortFree(cid4041);	
			     cid4041=NULL;	
				
						return pdat ;
}
u8 *set4043(void *p){
	 
	  u8 *predat=(u8 *)p;
	  u8 * pdat=NULL;
	  u8 len=7;
	  u8 command_groud=0;
    u8 onoffstatus = 0;//交流输出 未定义
	
	
			   AsciitoHex(&command_groud,&predat[0]);
			
			     if(command_groud==0xff)
			       len=len+1;
			
				// dataflag=getDataFlag(cmd[0],cmd[1],port);	 
				ytd1363data * cid4043=(ytd1363data *)pvPortMalloc(sizeof(ytd1363data)*len);	
				if(cid4043!=NULL)
				{
					
						SetYDT1363(cid4043,TYPE_ONEBYTE,&dataflag ,1);
				     if(command_groud==0xff)
					  SetYDT1363(NULL,TYPE_ONEBYTE,NULL ,1);//交流瓶数
					  SetYDT1363(NULL,TYPE_ONEBYTE,NULL ,1);//交流开关数量
					  SetYDT1363(NULL,TYPE_ONEBYTE,&onoffstatus ,1);//开关状态
						SetYDT1363(NULL,TYPE_ONEBYTE,NULL ,1);//自定a
						SetYDT1363(NULL,TYPE_ONEBYTE,&gpSysData->gSupplyMod ,1);
					  SetYDT1363(NULL,TYPE_ONEBYTE,NULL ,0);//设置A协议厂家自定数据B
						END_SET_YDT1363//结束标志，用以计算长度
					
				}
			
			pdat=Getdata(cid4043,0,NULL,NULL);
			 vPortFree(cid4043);
       cid4043=NULL;	
      return pdat ;				
}
u8 *set4044(void *p){
	
	 u8 *predat=(u8 *)p;
	 u8 * pdat=NULL;
	 u8 command_groud=0;
	 u8 acAlarmV[8]={0,0,0,0,0,0,0,0};
	 
			AsciitoHex(&command_groud,&predat[0]);
			

			//交流过压
				if(getAlarmHappen(0)) acAlarmV[0]=2;
	      if(getAlarmHappen(1)) acAlarmV[1]=2;
	      if(getAlarmHappen(2)) acAlarmV[2]=2;
					
	   //交流欠压
	      if(getAlarmHappen(3)) acAlarmV[0]=1;
	      if(getAlarmHappen(4)) acAlarmV[1]=1;
	      if(getAlarmHappen(5)) acAlarmV[2]=1;
	 
	   //频率过高
	      if(getAlarmHappen(9)) acAlarmV[3]=2;
	   //频率过低
			  if(getAlarmHappen(10)) acAlarmV[3]=1;
			
			
				ytd1363data * cid4044=(ytd1363data *)pvPortMalloc(sizeof(ytd1363data)*20);
        					 
				if(cid4044!=NULL)
				{
					SetYDT1363(cid4044,1,&dataflag ,1);
					
					if(command_groud==0xff)
					  SetYDT1363(NULL,TYPE_ONEBYTE,NULL ,1);
					SetYDT1363(NULL,TYPE_ONEBYTE,NULL ,1);
					SetYDT1363(NULL,TYPE_ONEBYTE,&acAlarmV[0] ,1);//a
					if(pgSysPara->gSinglePhase==0)
					{
						SetYDT1363(NULL,TYPE_ONEBYTE,&acAlarmV[1] ,1);//b
						SetYDT1363(NULL,TYPE_ONEBYTE,&acAlarmV[2] ,1);//c
					}
					else
					{
						SetYDT1363(NULL,TYPE_ONEBYTE,NULL ,0x81);//b
						SetYDT1363(NULL,TYPE_ONEBYTE,NULL ,0x81);//c
					}
					SetYDT1363(NULL,TYPE_ONEBYTE,&acAlarmV[3] ,1);//f
					SetYDT1363(NULL,TYPE_ONEBYTE,NULL ,1);//交流熔丝数
					SetYDT1363(NULL,TYPE_ONEBYTE,&acAlarmV[4] ,1);//交流熔丝
					SetYDT1363(NULL,TYPE_ONEBYTE,&acAlarmV[5] ,1);//spd
					
					SetYDT1363(NULL,1,NULL ,3);//p
				  SetYDT1363(NULL,TYPE_ONEBYTE,&acAlarmV[6] ,1);//交流主开关
					SetYDT1363(NULL,TYPE_ONEBYTE,&acAlarmV[7] ,1);//交流停电
					SetYDT1363(NULL,1,NULL ,0);//
					SetYDT1363(NULL,1,NULL ,0);//
					SetYDT1363(NULL,1,NULL ,0);//
					SetYDT1363(NULL,1,NULL ,0);//
					
	
					
					
					
					
					 END_SET_YDT1363//结束标志，用以计算长度
				}
			
		     pdat=Getdata(cid4044,0,NULL,NULL);
				 vPortFree(cid4044);
         cid4044=NULL;	

         return pdat ;					
	
}
u8 *set4141(void *p){
	
	
			  float *pfdat= (float *)pvPortMalloc(sizeof(u32)*ModuleOnlineMessage[2]*3);  
				  
			
				  
			  float fdat;
			     	fdat=((float)(*((s16 *)&gpSysData->dcvotage)))/100;
					
                 for(u8 i=0;i<ModuleOnlineMessage[2];i++)
									{
										if(GETDATA(MODULETYPE,i)==ACDC)
										{
										  pfdat[i]=((float)GETDATA(CURRENT,i))/100;
										  pfdat[ModuleOnlineMessage[2]+i]=((float)GETDATA(TEMP,i))/100;
											pfdat[2*ModuleOnlineMessage[2]+i]=((float)GETDATA(VOLTAGE_AC,i))/100;
										}
										else
										{
											pfdat[i]=0;
										  pfdat[ModuleOnlineMessage[2]+i]=0;
											pfdat[2*ModuleOnlineMessage[2]+i]=0;
										}
									}
	
	  u8 * pdat=NULL;
	ytd1363data *cid4141=(ytd1363data *)pvPortMalloc(sizeof(ytd1363data)*9);
		
				if(cid4141!=NULL)
				{  
                 

	 
									SetYDT1363(cid4141,TYPE_ONEBYTE,&dataflag ,1);//dataflag
								  SetYDT1363(NULL,TYPE_FOURBYTE_L,&fdat ,1);//模块电压
								  SetYDT1363(NULL,TYPE_EXTERN|TYPE_ONEBYTE,&cid4141[4] ,(u8)ModuleOnlineMessage[2]);//模块数据扩展
								 END_SET_YDT1363
								 /////////////模块数据扩展项/////////////
									SetYDT1363(NULL,TYPE_FOURBYTE_L,pfdat ,1);//模块电流
									SetYDT1363(NULL,TYPE_ONEBYTE,NULL ,2);//自定数
									SetYDT1363(NULL,TYPE_FOURBYTE_L,&pfdat[ModuleOnlineMessage[2]] ,1);//模块温度
					        SetYDT1363(NULL,TYPE_FOURBYTE_L,&pfdat[2*ModuleOnlineMessage[2]] ,1);//输入电压
									END_SET_YDT1363//结束标志，用以计算长度
											

					
				 
				}
			 pdat=Getdata(cid4141,0,NULL,NULL);
				
			 vPortFree(cid4141);	
			 vPortFree(pfdat);
			cid4141=NULL;	
			 return pdat ;			
	
}
u8 *set4143(void *p){
	
	u8 *ptmp8=(u8 *)pvPortMalloc(ModuleOnlineMessage[2]*5); 
	            memset(ptmp8,0,ModuleOnlineMessage[2]*5);
	
	              for(u8 i=0;i<ModuleOnlineMessage[2];i++)
									{
										if(GETDATA(MODULETYPE,i)==ACDC)
										{
										  ptmp8[i]=GETDATA(ONOFF,i);
										  ptmp8[ModuleOnlineMessage[2]+i]=GETDATA(LIMIT_CURR_STATUS,i);
											ptmp8[2*ModuleOnlineMessage[2]+i]=gpSysData->gcourrentWorkStatus;
											ptmp8[3*ModuleOnlineMessage[2]+i]=1;
											
											
										if(pgSysPara->gSinglePhase==0)	
										{
											u8 tmp=GETDATA(PHASEPOSITION,i)%3;
											  if( tmp==0)
													tmp=3;
											ptmp8[4*ModuleOnlineMessage[2]+i]=tmp;
										}
										else
											ptmp8[4*ModuleOnlineMessage[2]+i]=1;
										}
										else
										{
											ptmp8[i]=1;
										  ptmp8[ModuleOnlineMessage[2]+i]=1;
											ptmp8[2*ModuleOnlineMessage[2]+i]=0;
											ptmp8[3*ModuleOnlineMessage[2]+i]=1;
											ptmp8[4*ModuleOnlineMessage[2]+i]=5;
										}
									}
	
	
	 u8 * pdat=NULL;
	ytd1363data * cid4143=(ytd1363data *)pvPortMalloc(sizeof(ytd1363data)*10);
	if(cid4143!=NULL)
				{
					     					
					
								SetYDT1363(cid4143,TYPE_ONEBYTE,&dataflag ,1);//dataflag
								SetYDT1363(NULL,TYPE_EXTERN|TYPE_ONEBYTE,&cid4143[3],ModuleOnlineMessage[2]);//模块状态扩展
								END_SET_YDT1363
								////////状态扩展项///////
								SetYDT1363(NULL,TYPE_ONEBYTE,ptmp8 ,1);//开机
								SetYDT1363(NULL,TYPE_ONEBYTE,&ptmp8[ModuleOnlineMessage[2]] ,1);//限流
								SetYDT1363(NULL,TYPE_ONEBYTE,&ptmp8[2*ModuleOnlineMessage[2]] ,1);//充电
					
								
					     
					
								  SetYDT1363(NULL,TYPE_ONEBYTE,NULL ,2);//自定数
								  SetYDT1363(NULL,TYPE_ONEBYTE,&ptmp8[3*ModuleOnlineMessage[2]] ,1);//铁塔协议为模块防盗
					        SetYDT1363(NULL,TYPE_ONEBYTE,&ptmp8[4*ModuleOnlineMessage[2]] ,1);//相位
							 
					
								END_SET_YDT1363//结束标志，用以计算长度
					
				}
			 pdat=Getdata(cid4143,0,NULL,NULL);
				
			vPortFree(cid4143);
			vPortFree(ptmp8);	
      cid4143=NULL;		
			return pdat ;
				
}
u8 *set4144(void *p){
	  
	u8 * pdat=NULL;
	  	
	    	u8 *ptmp8=(u8 *)pvPortMalloc(ModuleOnlineMessage[2]*3); 
	
	         for(u8 i=0;i<ModuleOnlineMessage[2];i++)
									{
										if(GETDATA(MODULETYPE,i)==ACDC)
										{
											   ptmp8[i]=getModuleFault(i);
										}
										else
										{
											 ptmp8[i]=0;
										}
										
										
									  ptmp8[ModuleOnlineMessage[2]+i]=getModuleCommFault(i);
										ptmp8[2*ModuleOnlineMessage[2]+i]=0;
									}
	
	       ytd1363data *  cid4144=(ytd1363data *)pvPortMalloc(sizeof(ytd1363data)*8);
				if(cid4144!=NULL)
				{
					SetYDT1363(cid4144,TYPE_ONEBYTE,&dataflag ,1);//dataflag
					SetYDT1363(NULL,TYPE_EXTERN|TYPE_ONEBYTE,&cid4144[3],(u8)ModuleOnlineMessage[2]);//扩展模块告警
					END_SET_YDT1363
					/////////////模块告警扩展项//////////////
					SetYDT1363(NULL,TYPE_ONEBYTE,ptmp8 ,1);//模块告警
					SetYDT1363(NULL,TYPE_ONEBYTE,NULL,2);//自定p=0
					SetYDT1363(NULL,TYPE_ONEBYTE,&ptmp8[ModuleOnlineMessage[2]] ,1);//模块通信故障
					SetYDT1363(NULL,TYPE_ONEBYTE,&ptmp8[2*ModuleOnlineMessage[2]] ,1);//模块通信故障
					
					//SetYDT1363(NULL,TYPE_ONEBYTE,NULL,0);
					END_SET_YDT1363//结束标志，用以计算长度
					
				}
			 pdat=Getdata(cid4144,0,NULL,NULL);
			 vPortFree(cid4144);
			vPortFree(ptmp8);	
		  cid4144=NULL;
		
	     return pdat ;		
}
u8 *set4241(void *p){
	
	 float fdat[12];
	 u8 *predat=(u8 *)p;
	 u8 * pdat=NULL;
	
			   u8 command_groud=0;
			   AsciitoHex(&command_groud,&predat[0]);
			
			

			   ytd1363data * cid4241=(ytd1363data *)pvPortMalloc(sizeof(ytd1363data)*22);	
				 if(cid4241!=NULL)
				 {
					     fdat[0]=((float)(*((s16 *)&gpSysData->dcvotage)))/100;
					     fdat[1]=((float)(*((s16 *)&gpSysData->loadI)))/10; 
					     fdat[2]=((float)(*((s16 *)&gpSysData->battTtotalI)))/10;
					     fdat[3]=((float)(*((s16 *)&gpSysData->dcvotage)))/100;
					     fdat[4]=60*(float)(*(u16*)&gpSysData->battSoc)/10000*pgSysPara->gSetBattC/fdat[1];
					 if(fdat[4]>1440)fdat[4]=1440;
					     fdat[5]=((float)(*(u16*)&gpSysData->battSoc))/100;//((float)(*(u16*)&gpSysData->battSoc))/10000*pgSysPara->gSetBattC;
					     fdat[6]=((float)*((s16 *)(&gpSysData->temp)))/100;
					     fdat[8]=0;//gpEnergy_100Wh[0]/10;//用户1电能
					     fdat[7]=(float)1;
					     fdat[9]=(float)2;
					     fdat[10]=((float)(*((s16 *)&gpSysData->moduI)))/10;//模块总电流
					     fdat[11]=0;//gpEnergy_100Wh[1]/10;//用户1电能
					  		
		     
		 

								

					 
					 
					 SetYDT1363(cid4241,TYPE_ONEBYTE,&dataflag ,1);//dataflag
					  if(command_groud==0xff)
					 SetYDT1363(NULL,TYPE_ONEBYTE,NULL ,1);//直流瓶数
					 
					 SetYDT1363(NULL,TYPE_FOURBYTE_L,&fdat[0] ,1);//电压
					 SetYDT1363(NULL,TYPE_FOURBYTE_L,&fdat[1],1);//输出电流
					 SetYDT1363(NULL,TYPE_ONEBYTE,NULL ,1);//电池电流数
					 SetYDT1363(NULL,TYPE_FOURBYTE_L,&fdat[2] ,1);//电池电流
					 SetYDT1363(NULL,TYPE_ONEBYTE,NULL ,0);//负载电流数

						
					 SetYDT1363(NULL,TYPE_ONEBYTE,NULL ,12);//铁塔定定 5
					 SetYDT1363(NULL,TYPE_FOURBYTE_L,&fdat[3] ,1);//电池电压
					 SetYDT1363(NULL,TYPE_FOURBYTE_L,&fdat[4] ,1);//后备时间 分钟
					 SetYDT1363(NULL,TYPE_FOURBYTE_L,&fdat[5] ,1);//电池余量 
					 SetYDT1363(NULL,TYPE_FOURBYTE_L,&fdat[7] ,1);//电池温度数				 
					 SetYDT1363(NULL,TYPE_FOURBYTE_L,& fdat[6],1);//电池温度
					 SetYDT1363(NULL,TYPE_FOURBYTE_L, &fdat[10],1);//模块总电流
					 SetYDT1363(NULL,TYPE_FOURBYTE_L, NULL,0x81);//光伏总电流
					 SetYDT1363(NULL,TYPE_FOURBYTE_L, NULL,0x81);//风机总电流
					 SetYDT1363(NULL,TYPE_FOURBYTE_L, NULL,0x81);//燃料电池电流
					 SetYDT1363(NULL,TYPE_FOURBYTE_L, NULL,0x81);//光伏电能
					 SetYDT1363(NULL,TYPE_FOURBYTE_L, NULL,0x81);//风机发电量
					 SetYDT1363(NULL,TYPE_FOURBYTE_L, NULL,0x81);//燃料电池发电量
		      	END_SET_YDT1363//结束标志，用以计算长度 

					
				 }
         pdat=Getdata(cid4241,0,NULL,NULL);	
         vPortFree(cid4241);			
				 cid4241=NULL;
				 
				  return pdat ;	
}

u8 *set4243(void *p){
	
	 	ytd1363data * cid4243	=(ytd1363data *)pvPortMalloc(sizeof(ytd1363data)*6);	
	  u8 * pdat=NULL;
	
	     if(cid4243!=NULL)
			 {			 
						SetYDT1363(cid4243,TYPE_ONEBYTE,&dataflag ,1);//dataflag
						SetYDT1363(NULL,TYPE_ONEBYTE,&gpSysData->gcourrentWorkStatus ,1);//充电状态
						SetYDT1363(NULL,TYPE_ONEBYTE,&pgSysPara->gSleepOnoff ,1);//节能状态
						SetYDT1363(NULL,TYPE_ONEBYTE,&pgSysPara->gPeakShaveOnoff ,1);//削峰状态
				    SetYDT1363(NULL,TYPE_ONEBYTE,&pgSysPara->gWorkShiftMode ,1);//削峰状态
						END_SET_YDT1363//结束标志，用以计算长度
			 }
			 
		   pdat=Getdata(cid4243,0,NULL,NULL);
			 vPortFree(cid4243);	
			 cid4243=NULL;			 
      return pdat ;		
	
}
u8 *set4244(void *p){
	
	      u8 * pdat=NULL;
	      u8 *ptmp8=(u8 *)pvPortMalloc(ModuleOnlineMessage[2]*6); 
	          memset(ptmp8,0,ModuleOnlineMessage[2]*6);
	
	     if(getAlarmHappen(11)) ptmp8[0]=2;
	     if(getAlarmHappen(12)) ptmp8[0]=1;//电压
	
	
	
	     
	     if(getAlarmHappen(13)) ptmp8[5]=2;
	     if(getAlarmHappen(14)) ptmp8[5]=1;//电池温度
	     
	
	     if(getInputAlarm(0,0)) ptmp8[1]=3;//电池熔丝
	     if(getInputAlarm(1,0)) ptmp8[2]=3;//负载熔丝
	
	
	     if(getOutputCtrl(0))  ptmp8[4]=1;//电池下电
	    
	
	    ytd1363data * cid4244	=(ytd1363data *)pvPortMalloc(sizeof(ytd1363data)*20);	
				 if(cid4244!=NULL)
				 {
					 
						SetYDT1363(cid4244,TYPE_ONEBYTE,&dataflag ,1);//dataflag
						SetYDT1363(NULL,TYPE_ONEBYTE,&ptmp8[0] ,1);//电压告警
					  SetYDT1363(NULL,TYPE_ONEBYTE,NULL ,1);//电池熔丝数
						SetYDT1363(NULL,TYPE_ONEBYTE,&ptmp8[1] ,1);//电池熔丝警
					  SetYDT1363(NULL,TYPE_ONEBYTE,NULL ,1);//负载熔丝数
						SetYDT1363(NULL,TYPE_ONEBYTE,&ptmp8[2] ,1);//回路开关（配电熔丝）
						SetYDT1363(NULL,TYPE_ONEBYTE,&ptmp8[3] ,1);//dataflag;//绝缘告警
						SetYDT1363(NULL,TYPE_ONEBYTE,NULL ,3);//自定义数
						SetYDT1363(NULL,TYPE_ONEBYTE,&ptmp8[4] ,1);//电池下电告警
					  SetYDT1363(NULL,TYPE_ONEBYTE,NULL ,1);//电池温度数
					  SetYDT1363(NULL,TYPE_ONEBYTE,&ptmp8[5] ,1);//电池温度告警
				
						 END_SET_YDT1363//结束标志，用以计算长度
					 
					 	 pdat=Getdata(cid4244,0,NULL,NULL); 
             vPortFree(cid4244);				 
             cid4244=NULL;	
				 }
					 
					   return pdat ;	
	
}




u8 *set4145(void *p){
	
	 u8 *predat=(u8 *)p;
	 u8 cmd_type,cmd_id;
	AsciitoHex(&cmd_type,&predat[0]);
	AsciitoHex(&cmd_id,&predat[2]);
	
	if(cmd_type==0x10)//转均充
				 {
					 pMonitor->m_workMode=EQUAL_MOD;	
				 // gworkStatus=EQUAL_MOD;
				 }
				 else if(cmd_type==0x1F)//转浮充
				 {
					 pMonitor->m_workMode=FLOAT_MOD;	
				  //gworkStatus=FLOAT_MOD;
				 }
				  else if(cmd_type==0x11)//转测试
        {
				 pMonitor->m_workMode=TEST_MOD;	
				// gworkStatus=TEST_MOD;
				 
			  }
					else if(cmd_type==0x20)//开机
				{
					  pModule->SetModuleData(cmd_id,SET_ONOFF,0);
				}
				else if(cmd_type==0x2F)//关机
				{
					 pModule->SetModuleData(cmd_id,SET_ONOFF,1);
				}
	
	return 0;
	
	
}

u8 *set4046(void *p){
	  u8 * pdat=NULL;
	
		ytd1363data * cid4046=(ytd1363data *)pvPortMalloc(sizeof(ytd1363data)*12);
	  float fdat[6];
	           fdat[0]=((float)pgSysPara->gInOverVLimit)/100;
			       fdat[1]=((float)pgSysPara->gInOwrVLimit)/100;
			       fdat[2]=((float)pgSysPara->gInOverILimit)/100;
			       fdat[3]=((float)pgSysPara->gOverFLimit)/100;
			       fdat[4]=((float)pgSysPara->gOwrFLimit)/100;
			       fdat[5]=0;
	
	   if(cid4046!=NULL)	
								{
									  
									   SetYDT1363(cid4046,TYPE_FOURBYTE_L,&fdat[0],1);//交流电压上限
									   SetYDT1363(NULL   ,TYPE_FOURBYTE_L,&fdat[1],1);//交流电压下限
									   SetYDT1363(NULL   ,TYPE_FOURBYTE_L,&fdat[2],1);//交流电流上限
									   SetYDT1363(NULL   ,TYPE_FOURBYTE_L,&fdat[3],1);//频率上限
									   SetYDT1363(NULL   ,TYPE_FOURBYTE_L,&fdat[4],1);//频率下限
																			 
									   SetYDT1363(NULL   ,TYPE_ONEBYTE,NULL ,5);//自定义数
									   SetYDT1363(NULL   ,TYPE_FOURBYTE_L,NULL,0x81);//油机功率
									   SetYDT1363(NULL   ,TYPE_FOURBYTE_L,NULL,0x81);//燃料余量下限
									   SetYDT1363(NULL   ,TYPE_FOURBYTE_L,NULL,0x81);//燃料箱额定容量
									   SetYDT1363(NULL   ,TYPE_FOURBYTE_L,NULL,0x81);//发电机启动时间
									   SetYDT1363(NULL   ,TYPE_FOURBYTE_L,NULL,0x81);//发电机关闭时间
									 
									   END_SET_YDT1363//结束标志，用以计算长度
									
								}
								 pdat=Getdata(cid4046,0,NULL,NULL);
			           vPortFree(cid4046);
			           cid4046=NULL;
								return pdat ;
}
u8 *set4146(void *p){
	       u8 * pdat=NULL;
	
	       float fdat[6];
	       		fdat[0]=(float)gpSysData->gMaxModuleCurr/10;
						fdat[1]=pgSysPara->gsleepLoadRate;
						fdat[2]=pgSysPara->gsleepWakeupLoadRate;
						fdat[3]=47;
						fdat[4]=0;
	       
	          ytd1363data * cid4146=(ytd1363data *)pvPortMalloc(sizeof(ytd1363data)*6); 
          if(cid4146!=NULL)
					{   
				
						
						SetYDT1363(cid4146,TYPE_FOURBYTE_L,&fdat[0],1);//模块限流值
						SetYDT1363(NULL,TYPE_FOURBYTE_L,&fdat[1],1);//进入休眠负载率
						SetYDT1363(NULL,TYPE_FOURBYTE_L,&fdat[2],1);//退出休眠负载率
						SetYDT1363(NULL,TYPE_FOURBYTE_L,&fdat[3],1);//退出休眠电压
						SetYDT1363(NULL,TYPE_FOURBYTE_L,&fdat[4],1);//休眠启动延迟
						 END_SET_YDT1363//结束标志，用以计算长度
						
					}	
          pdat=Getdata(cid4146,0,NULL,NULL);
			           vPortFree(cid4146);
			           cid4146=NULL;					
	
	
	        return pdat ;
	
	
	
}	
u8 *set4246(void *p){
	  u8 * pdat=NULL;
	   
	 float fdat[25];
			    fdat[0]=((float)pgSysPara->gOutOverVLimit)/100;
			    fdat[1]=((float)pgSysPara->gOutOwrVLimit)/100;
			    fdat[2]=(float)1;//电池组数
			    fdat[3]=(float)pgSysPara->gSetBattC;//电池容量
			    fdat[4]=((float)pgSysPara->gSetfloatV)/100;//浮充电压
			    fdat[5]=((float)pgSysPara->gSetBattLimitPerC)/100;///电池充电限流系数
    	    fdat[6]=((float)pgSysPara->ghtemp)/100;//电池高温阈值
			    fdat[7]=((float)(*(s16 *)(&pgSysPara->gltemp)))/100;//电池低温阈值
			    fdat[8]=(float)pgSysPara->gSleepOnoff;//节能
			    fdat[9]=(float)pgSysPara->gsleepMinCount;//开机数目
			    fdat[10]=(float)pgSysPara->gsleepTurnPeriod;//轮转周期 网页中以天以单位，所以除以1440
			    fdat[11]=(float)pgSysPara->gsleepBattTestPeriod;//电池测试时间 
			    fdat[12]=(float)pgSysPara->gdownmodle0;//下电模式
	
	       if(pgSysPara->gdownmodle0==0)
				 {
					 fdat[13]=(float)0;//下电使能
				 }
				 else
				 {
					  fdat[13]=(float)1;//下电使能
				 }
			    fdat[14]=(float)pgSysPara->gdownV0/100;//下电电压
			    fdat[15]=(float)pgSysPara->gdownT0;//下电时间（分钟）
			    fdat[16]=(float)pgSysPara->gAutoBootEnable;//周期均充使能
			    fdat[17]=(float)pgSysPara->gSetequalV/100;//均充值
			    fdat[18]=((float)pgSysPara->gAutoPeriod);//均充周期
			    fdat[19]=(float)pgSysPara->gtestPeriodEnable;//周期测试使能
			    fdat[20]=(float)pgSysPara->gtestV/100;//测试终止电压
				  fdat[21]=(float)pgSysPara->gtestPeriod;//电池测试周期，单位为天
				  fdat[22]=(float)pgSysPara->gtestTimeout;//测试终止时间页面以小时表示
			    fdat[23]=(float)0;
				  fdat[24]=(float)0;

	        ytd1363data * cid4246=(ytd1363data *)pvPortMalloc(sizeof(ytd1363data)*27);	
				 
				 if(cid4246!=NULL)	
				{					
			    SetYDT1363(cid4246,TYPE_FOURBYTE_L,&fdat[0],1);//电压上限
			    SetYDT1363(NULL   ,TYPE_FOURBYTE_L,&fdat[1],1);//电压下限
			    SetYDT1363(NULL   ,TYPE_ONEBYTE,NULL ,22);//自定义数
			    SetYDT1363(NULL   ,TYPE_FOURBYTE_L,&fdat[2],1);//电池组数
			    SetYDT1363(NULL   ,TYPE_FOURBYTE_L,&fdat[3],1);//电池容量1
			    SetYDT1363(NULL   ,TYPE_FOURBYTE_L,&fdat[4],1);//浮充电压
			    SetYDT1363(NULL   ,TYPE_FOURBYTE_L,&fdat[5],1);///电池充电限流系数
			    SetYDT1363(NULL   ,TYPE_FOURBYTE_L,&fdat[6],1);//电池高温阈值
			    SetYDT1363(NULL   ,TYPE_FOURBYTE_L,&fdat[7],1);//电池低温阈值
			    SetYDT1363(NULL   ,TYPE_FOURBYTE_L,&fdat[8],1);//节能
			    SetYDT1363(NULL   ,TYPE_FOURBYTE_L,&fdat[9],1);//开机最小数目
			    SetYDT1363(NULL   ,TYPE_FOURBYTE_L,&fdat[10],1);//轮转周期
			    SetYDT1363(NULL   ,TYPE_FOURBYTE_L,&fdat[11],1);//电池测试时间
			    SetYDT1363(NULL   ,TYPE_FOURBYTE_L,&fdat[12],1);//下电模式
			    SetYDT1363(NULL   ,TYPE_FOURBYTE_L,&fdat[13],1);//下电使能
					SetYDT1363(NULL   ,TYPE_FOURBYTE_L,&fdat[14],1);//下电电压
					SetYDT1363(NULL   ,TYPE_FOURBYTE_L,&fdat[15],1);//下电时间（分钟）
					SetYDT1363(NULL   ,TYPE_FOURBYTE_L,&fdat[16],1);//周期均充使能
					SetYDT1363(NULL   ,TYPE_FOURBYTE_L,&fdat[17],1);//均充值电压
					SetYDT1363(NULL   ,TYPE_FOURBYTE_L,&fdat[18],1);//均充周期
					SetYDT1363(NULL   ,TYPE_FOURBYTE_L,&fdat[19],1);//周期测试使能
					SetYDT1363(NULL   ,TYPE_FOURBYTE_L,&fdat[20],1);//测试终止电压
					SetYDT1363(NULL   ,TYPE_FOURBYTE_L,&fdat[21],1);//电池测试周期
					SetYDT1363(NULL   ,TYPE_FOURBYTE_L,&fdat[22],1);//测试终止时间
					SetYDT1363(NULL   ,TYPE_FOURBYTE_L,&fdat[24],1);//电池备电
					SetYDT1363(NULL   ,TYPE_ONEBYTE,NULL ,0);//自定义数
			    END_SET_YDT1363//结束标志，用以计算长度
				}
				 pdat=Getdata(cid4246,0,NULL,NULL);
			   vPortFree(cid4246);
			   cid4246=NULL;
	
	    return pdat ;
}
u8 *setE144(void *p){
	 u8 * pdat=NULL;
	 ytd1363data * cidE144=(ytd1363data *)pvPortMalloc(sizeof(ytd1363data)*7);	
	 u8 dat[8]={0,0,0,0,0,0,0,0};
	 
	  if(getInputAlarm(2,0)) dat[2]=1;//负载熔丝
	
	 if(cidE144!=NULL)
				{
					SetYDT1363(cidE144,TYPE_ONEBYTE,&dataflag ,1);//dataflag
					SetYDT1363(NULL,TYPE_ONEBYTE,&dat[0] ,1);//环境温度告警
					SetYDT1363(NULL,TYPE_ONEBYTE,&dat[1] ,1);//相对湿度告警
					SetYDT1363(NULL,TYPE_ONEBYTE,&dat[2] ,1);//门禁告警
					SetYDT1363(NULL,TYPE_ONEBYTE,&dat[3] ,1);//烟雾告警
					SetYDT1363(NULL,TYPE_ONEBYTE,&dat[4] ,1);//水浸告警
					END_SET_YDT1363;
				}
			
				
				pdat=Getdata(cidE144,0,NULL,NULL);
				 vPortFree(cidE144);	
				 cidE144=NULL;
	
	return pdat ;
}
u8 *setE146(void *p){
	 u8 * pdat=NULL;
	 u8 gIP[4]={192,168,1,1};
	   float fdat[11];
			ytd1363data * cidE146=(ytd1363data *)pvPortMalloc(sizeof(ytd1363data)*78);
			
			       fdat[0]=(float)70;//环境温度上限
			       fdat[1]=(float)10;//环境温度下限
			       fdat[2]=(float)98;//相对湿度上限
			       fdat[3]=(float)50;//相对湿度下限
			       fdat[4]=(float)9600;//波特率
			       fdat[5]=(float)1;//设备地址
			       fdat[6]=(float)1;//1363透传端口
			       fdat[7]=(float)2;//Modbus端口
			        if(pgSysPara->gbeeEnable==1)
			           fdat[8]=(float)0;//告警声禁止
							else
								 fdat[8]=(float)1;//告警声禁止
			       fdat[9]=(float)pgSysPara->gGetEnergyDay;//自动抄表日
			       fdat[10]=(float)0;//自动抄表时间
			
			
			 
            		if(cidE146!=NULL)	
								{
			              SetYDT1363(cidE146,TYPE_FOURBYTE_L,&fdat[0],1);//环境温度上限
									   SetYDT1363(NULL   ,TYPE_FOURBYTE_L,&fdat[1],1);//环境温度下限
									   SetYDT1363(NULL   ,TYPE_FOURBYTE_L,&fdat[2],1);//相对湿度上限
									   SetYDT1363(NULL   ,TYPE_FOURBYTE_L,&fdat[3],1);//相对湿度下限
									   SetYDT1363(NULL   ,TYPE_FOURBYTE_L,&fdat[4],1);//波特率
									   SetYDT1363(NULL   ,TYPE_FOURBYTE_L,&fdat[5],1);//设备地址
									   SetYDT1363(NULL   ,TYPE_FOURBYTE_L,&fdat[6],1);//1363透传端口
									   SetYDT1363(NULL   ,TYPE_FOURBYTE_L,&fdat[7],1);//Modbus端口
									   SetYDT1363(NULL   ,TYPE_FOURBYTE_L,&fdat[8],1);//告警声禁止
									   SetYDT1363(NULL   ,TYPE_FOURBYTE_L,&fdat[9],1);//自动抄表日
									   SetYDT1363(NULL   ,TYPE_FOURBYTE_L,&fdat[10],1);//自动抄表时间
									   SetYDT1363(NULL   ,TYPE_FOURBYTE_L,&fdat[10],1);//手动控制维持时间
									   SetYDT1363(NULL   ,TYPE_FOURBYTE_L  ,gIP,1);//IP
									   SetYDT1363(NULL   ,TYPE_FOURBYTE_L  ,gIP,1);//子网掩码
									   SetYDT1363(NULL   ,TYPE_FOURBYTE_L  ,gIP,1);//默认网关
									   SetYDT1363(NULL   ,TYPE_FOURBYTE_L  ,gIP,1);//主DNS
									   SetYDT1363(NULL   ,TYPE_FOURBYTE_L  ,gIP,1);//备DNS
									
									
									    for(u8 i=0;i<20;i++)
									{
										   SetYDT1363(NULL,TYPE_ONEBYTE, NULL,0x81);//业主名称
									}
									
									
									    for(u8 i=0;i<20;i++)
									{
										   SetYDT1363(NULL,TYPE_ONEBYTE, NULL,0x81);//资产编号
									}
									
									 for(u8 i=0;i<20;i++)
									{
										   SetYDT1363(NULL,TYPE_ONEBYTE, NULL,0x81);//站点名称
									}
									
									
									   END_SET_YDT1363//结束标志，用以计算长度
									
									
									
								}
								
								pdat=Getdata(cidE146,0,NULL,NULL);
			           vPortFree(cidE146);
			           cidE146=NULL;
	
	               return pdat ;
}


u8 *set4048(void *p){
	   u8 *predat=(u8 *)p;
	   u8 * pdat=NULL;
	   u32 cmd_dat;
		 u8 cmd_type;
	  
	    AsciitoHex(&cmd_type,&predat[0]);
		  cmd_dat=bswap_32(AsciitoHex32(&predat[2]));
	
	    	if(cmd_type==0x80)//交流电压高阀值
			{
				  pgSysPara->gInOverVLimit=*((float*)&cmd_dat)*100;
				  pgh5270->savePara(&pgSysPara->gInOverVLimit);
				
			}
			else if(cmd_type==0x81)//交流电压低阀值
			{
				  pgSysPara->gInOwrVLimit=*((float*)&cmd_dat)*100;
				  pgh5270->savePara(&pgSysPara->gInOwrVLimit);
			}
			else if(cmd_type==0x82)//交流电流高阀值
			{
				   pgSysPara->gInOverILimit=*((float*)&cmd_dat)*100;
				   pgh5270->savePara(&pgSysPara->gInOverILimit);
			}
			else if(cmd_type==0x83)//交流频率高阀值
			{
				  pgSysPara->gOverFLimit=*((float*)&cmd_dat)*100;
				  pgh5270->savePara(&pgSysPara->gOverFLimit);
			}
			else if(cmd_type==0x84)//交流频率低阀值
			{
				  pgSysPara->gOwrFLimit=*((float*)&cmd_dat)*100;
				  pgh5270->savePara(&pgSysPara->gOwrFLimit);
			}
	
	
	
	    return pdat ;
	
}
u8 *set4148(void *p){
	   u8 *predat=(u8 *)p;
	   u8 * pdat=NULL;
	   u32 cmd_dat;
		 u8 cmd_type;
	
	    AsciitoHex(&cmd_type,&predat[0]);
		  cmd_dat=bswap_32(AsciitoHex32(&predat[2]));
	
	    	if(cmd_type==0x80)//模块限流值
					{
//									gMaxModuleCurr=*((float*)&cmd_dat)*10;
//						       pgh52c0->savePara(&gMaxModuleCurr);
								   
					}
			   else if(cmd_type==0x81)//进入休眠负载率
					{
									pgSysPara->gsleepLoadRate=*((float*)&cmd_dat);
								   pgh5270->savePara(&pgSysPara->gsleepLoadRate);
					}
			   else if(cmd_type==0x82)//退出休眠负载率
					{
									pgSysPara->gsleepWakeupLoadRate=*((float*)&cmd_dat);
								  pgh5270->savePara(&pgSysPara->gsleepLoadRate);
					}
			   else if(cmd_type==0x83)//退出休眠电压
				 {
									
				 }
			   else if(cmd_type==0x84)//启动休眠延迟
				 {
									//gsleepStartDelay=*((float*)&cmd_dat);
							
				 }
	
	
	
	    return pdat ;
}
u8 *set4248(void *p){
	   u8 *predat=(u8 *)p;
	   u8 * pdat=NULL;
	   u32 cmd_dat;
		 u8 cmd_type;
	
	    AsciitoHex(&cmd_type,&predat[0]);
			cmd_dat=bswap_32(AsciitoHex32(&predat[2]));
	
	     	if(cmd_type==0x80)//直流电压高阀值
							{
									pgSysPara->gOutOverVLimit=*((float*)&cmd_dat)*100;
								   pgh5270->savePara(&pgSysPara->gOutOverVLimit);
							}
							
							else if(cmd_type==0xA0)//电池组1容量
							{
									pgSysPara->gSetBattC=*((float*)&cmd_dat);
								  pgh5270->savePara(&pgSysPara->gSetBattC);
								  // pbattCap->reSetCap=1;
							}
							
							
							
							else if(cmd_type==0x81)//直流电压低阀值
							{
									pgSysPara->gOutOwrVLimit=*((float*)&cmd_dat)*100;
								   pgh5270->savePara(&pgSysPara->gOutOwrVLimit);
							}
							else if(cmd_type==0xA8)//浮充电压
							{
									pgSysPara->gSetfloatV=*((float*)&cmd_dat)*100;
								  pgh5270->savePara(&pgSysPara->gSetfloatV);
							}
							else if(cmd_type==0xA9)//电池充电系数
							{
									pgSysPara->gSetBattLimitPerC=*((float*)&cmd_dat)*100;
								  pgh5270->savePara(&pgSysPara->gSetBattLimitPerC);
								
							}
							else if(cmd_type==0xAA)//电流温度高
							{
									pgSysPara->ghtemp=*((float*)&cmd_dat)*100;
								  pgh5270->savePara(&pgSysPara->ghtemp);
							}
							else if(cmd_type==0xAB)//电流温度低
							{
								  *((s16 *)&pgSysPara->gltemp)=*((float*)&cmd_dat)*100;
								   pgh5270->savePara(&pgSysPara->gltemp);
							}
							else if(cmd_type==0xAE)//节能
							{
								  pgSysPara->gSleepOnoff=(u8)(*((float*)&cmd_dat));
								 pgh5270->savePara(&pgSysPara->gSleepOnoff);
							}
							else if(cmd_type==0xAF)//最小开机数
							{
								  pgSysPara->gsleepMinCount=(u8)(*((float*)&cmd_dat));
								  pgh5270->savePara(&pgSysPara->gsleepMinCount);
							}
							else if(cmd_type==0xB0)//轮换周期
							{
								
								 pgSysPara->gsleepTurnPeriod=(*((float*)&cmd_dat));						
								 pMonitor->m_sleepTurnPeriodCount=pgSysPara->gsleepTurnPeriod*3600;
								 pgh5270->savePara(&pgSysPara->gsleepTurnPeriod);
							}
			        else if(cmd_type==0xB1)//电池测试时长
							{
//								 pgSysPara->gsleepBattTestTime=(u16)(*((float*)&cmd_dat));
//								  pgh5270->savePara(&pgSysPara->gsleepBattTestTime);
							}
							 else if(cmd_type==0xB2)//下电模式
							{
								pgSysPara->gdownmodle0=(u8)(*((float*)&cmd_dat));
								 pgh5270->savePara(&pgSysPara->gdownmodle0);
							}
							else if(cmd_type==0xB3)//下电使能
							{

							}
							else if(cmd_type==0xB4)//下电电压
							{
								pgSysPara->gdownV0=*((float*)&cmd_dat)*100;
								 pgh5270->savePara(&pgSysPara->gdownV0);
							}
							else if(cmd_type==0xB5)//下电时间
							{
								 pgSysPara->gdownT0=(u16)(*((float*)&cmd_dat));
								 pgh5270->savePara(&pgSysPara->gdownT0);
							}
							else if(cmd_type==0xB6)//周期均充使能
							{
								 pgSysPara->gAutoBootEnable=(u8)(*((float*)&cmd_dat));
								  pgh5270->savePara(& pgSysPara->gAutoBootEnable);
							}
							else if(cmd_type==0xB7)//均充电压
							{
								   pgSysPara->gSetequalV=*((float*)&cmd_dat)*100;
								  pgh5270->savePara(&pgSysPara->gSetequalV);
							}
							else if(cmd_type==0xB8)//均充周期
							{
								 pgSysPara->gAutoPeriod=*((float*)&cmd_dat);
								 pMonitor->m_Autobootcount=86400*pgSysPara->gAutoPeriod;
								  pgh5270->savePara(&pgSysPara->gAutoPeriod);
								
							}
								else if(cmd_type==0xB9)//电池周期测试使能
							{
								  pgSysPara->gtestPeriodEnable=(u8)(*((float*)&cmd_dat));
								   pgh5270->savePara(&pgSysPara->gtestPeriodEnable);
							}
								else if(cmd_type==0xBA)//测试终止电压
							{
								   pgSysPara->gtestV=*((float*)&cmd_dat)*100;
								   pgh5270->savePara(&pgSysPara->gtestV);
							}
							
							else if(cmd_type==0xBB)//测试周期
							{    
								   pgSysPara->gtestPeriod=(*((float*)&cmd_dat));
								   pgh5270->savePara(&pgSysPara->gtestPeriod);

							}
			        else if(cmd_type==0xBC)//电池测试时长
							{
								   pgSysPara->gtestTimeout=*((float*)&cmd_dat); //页面以小时表示
									 pgh5270->savePara(&pgSysPara->gtestTimeout);
							}
	
	
	
	
	
	
	
	    return pdat ;
}
u8 *setE148(void *p){
	   u8 *predat=(u8 *)p;
	   u8 * pdat=NULL;
	   u32 cmd_dat;
		 u8 cmd_type;
	
	    AsciitoHex(&cmd_type,&predat[0]);
			cmd_dat=bswap_32(AsciitoHex32(&predat[2]));
	
	    if(cmd_type==0xA4)
					{
              u8 tmp=(u8)(*((float*)&cmd_dat));
                    if(tmp==0) 
                 pgSysPara->gbeeEnable=1;
									 else
									pgSysPara->gbeeEnable=0;
								 pgh5270->savePara(&pgSysPara->gbeeEnable);//告警蜂鸣器
					}
				else if(cmd_type==0xA5)
					{
						  pgSysPara->gGetEnergyDay=(u8)(*((float*)&cmd_dat));
								 pgh5270->savePara(&pgSysPara->gGetEnergyDay);//自动抄表日
					}
	
	
	
	
	    return pdat ;
}

ytd1363ctrl ytd1363Set[]={
	
											0x4041,set4041,
	                    0x4141,set4141,
	                    0x4241,set4241,
											0x4043,set4043,
	                    0x4143,set4143,
	                    0x4243,set4243,
											0x4044,set4044,					
											0x4144,set4144,
											0x4244,set4244,
	                    0xE144,setE144,  
	                    0x4145,set4145,
	                    0x4046,set4046,
	                    0x4146,set4146,
	                    0x4246,set4246,
	                    0xE146,setE146,
	                    0x4048,set4048,
	                    0x4148,set4148,
	                    0x4248,set4248,
	                    0xE148,setE148,
	                    
											0,NULL
	
	
};


u8 * get1363data(u8 *cmd,u8 *predat)//打包1363数据包
{
	 ytd1363ctrl *pydtSet=ytd1363Set;
	  u16 tmp16=(cmd[0]<<8)|cmd[1];
	  
	   while(pydtSet->cmd!=0)
		 {
			  if(pydtSet->cmd==tmp16)
				{
					return pydtSet->psetydt1363fun(predat);
				}
				pydtSet++;
		 }
		 
		 return NULL;
	
	
}

u8 ActiitoHexOneByte(u8 *op,u8* pdat)
{
	   if(*pdat<0x30||*pdat>0x46) return 0;
	      if( *pdat<0x40)
			{
				  *op=*pdat-0x30;
				
			}
			if(*pdat>0x40)
			{
				*op=*pdat-0x37;
			}
			return 1;
}

u8 getdatalen(u16 *op,u8 *pdat)
{
	
	u8 lensum[4];
	   //lensum=pdat[9];
	   ActiitoHexOneByte(&lensum[0],&pdat[9]);
	   ActiitoHexOneByte(&lensum[1],&pdat[10]);
     ActiitoHexOneByte(&lensum[2],&pdat[11]);
	   ActiitoHexOneByte(&lensum[3],&pdat[12]);
	
	   if(((lensum[0]+lensum[1]+lensum[2]+lensum[3])&0x0F)!=0) return 0;
	   
    *op=( AsciitoHex16(&pdat[9])&0x0FFF);	
		 
	     return 1;
}

u8 UpdateFlag=0;
void * DuleWithData(u8 *pdat,u16 *plen)
{

	u8 *psend;
	
	 if((pdat[1]==0x32)&&(pdat[2]==0x32))//版本为22的协议//内部1363协议
	{
		 //isTieta=2;//标记为自身协议
		 u8 tmp[4]={0,0,0,0},addr_tmp;
		    AsciitoHex(&addr_tmp,&pdat[3]);
		 
		   u8 * tpdat=NULL;    

		  if(addr_tmp==pgSysPara->gmonitorAddr)// return NULL;//地址正确
		  {
		    AsciitoHex(&tmp[0],&pdat[5]);//CID1
		    AsciitoHex(&tmp[1],&pdat[7]);//CID2
				AsciitoHex(&tmp[2],&pdat[13]);//第一个数据
		    AsciitoHex(&tmp[3],&pdat[1]);//版本号
				
			
				u16 tmp_len;
				if(getdatalen(&tmp_len,pdat)==1)
				{
					 u16 tmp_sum=0;

					tmp_sum= AsciitoHex16(&pdat[tmp_len+12+1]);
					for(u16 i=0;i<tmp_len+12;i++)
					{
						 tmp_sum+=pdat[i+1];
					}
					
					 if(tmp_sum==0)
					 {
						 
						  tpdat=get1363data(tmp,&pdat[13]);
						 if(tpdat==NULL)
             {
									if((tmp[1]==0x48)||(tmp[1]==0x45)||(tmp[1]==0x4E)||(tmp[1]==0xA6)||(tmp[1]==0x50)||(tmp[1]==0xD3)||(tmp[1]==0xD8)||(tmp[1]==0xDD))//数据指针为空时的特列(是参数设置，所以指针返回空),设置返回正常
									{	
										 tmp[1]=0;//参数设置返回
									}
									else if((tmp[1]==0xD0)||(tmp[1]==0xD4))
									{
										 tmp[1]=0x07;//最后一条
									}
									else if(tmp[1]==0xD2)
									{
										 if(tmp[2]==0x06)
										 {
											 tmp[1]=0x06;//无效
										 }
										 else if(tmp[2]==0xFF)
										 {
											 return NULL;
										 }
										
									}
									else
									tmp[1]=0x04;//无效CID2
									//return NULL;
						 }
						 else
						 tmp[1]=0x00;//正常
						
					 }
					 else
					 {
						 //校验和错误
					    tmp[1]=0x02;
						 //return NULL;
					 }
				}
				else
				{
					//长度错误
					tmp[1]=0x03;
					//return NULL;
				}
				
	
			}
		   psend=  protocol_TieTa_1363(0x22,tmp[3],addr_tmp,tmp[0],tmp[1],tpdat);
		
       return psend;
	}

	return 0;
}



