#ifndef  __DIDO_CTRL_H
#define  __DIDO_CTRL_H
#ifdef __cplusplus
 extern "C" {
#endif

#define Relayer0_ON       {GPIO_SetBits(GPIOB, GPIO_Pin_10);}
#define Relayer0_OFF		 {GPIO_ResetBits(GPIOB, GPIO_Pin_10);}

#define Relayer1_ON       {GPIO_SetBits(GPIOB, GPIO_Pin_11);}
#define Relayer1_OFF		 {GPIO_ResetBits(GPIOB, GPIO_Pin_11);}

#define Relayer2_ON       {GPIO_SetBits(GPIOB, GPIO_Pin_12);}
#define Relayer2_OFF		 {GPIO_ResetBits(GPIOB, GPIO_Pin_12);}

#define Relayer3_ON       {GPIO_SetBits(GPIOB, GPIO_Pin_13);}
#define Relayer3_OFF		 {GPIO_ResetBits(GPIOB, GPIO_Pin_13);}

#define Relayer4_ON       {GPIO_SetBits(GPIOB, GPIO_Pin_14);}
#define Relayer4_OFF		 {GPIO_ResetBits(GPIOB, GPIO_Pin_14);}

#define Relayer5_ON       {GPIO_SetBits(GPIOB, GPIO_Pin_15);}
#define Relayer5_OFF		 {GPIO_ResetBits(GPIOB, GPIO_Pin_15);}

#define Relayer6_ON       {GPIO_SetBits(GPIOC, GPIO_Pin_6);}
#define Relayer6_OFF		 {GPIO_ResetBits(GPIOC, GPIO_Pin_6);}



//#define READ_DI0    GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_0)
//#define READ_DI1    GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_7) 
//#define READ_DI2    GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_6) 


#define LED1_OFF       {GPIO_SetBits(GPIOA, GPIO_Pin_15);}//ÔËÐÐµÆ
#define LED1_ON		 {GPIO_ResetBits(GPIOA, GPIO_Pin_15);}//

#define LED2_OFF       {GPIO_SetBits(GPIOB, GPIO_Pin_9);}//¸æ¾¯µÆ
#define LED2_ON		 {GPIO_ResetBits(GPIOB, GPIO_Pin_9);}

#define BEE_OFF       {GPIO_SetBits(GPIOA, GPIO_Pin_4);}
#define BEE_ON		 {GPIO_ResetBits(GPIOA, GPIO_Pin_4);}


#define LED1_ON_OFF { GPIO_WriteBit(GPIOB, GPIO_Pin_8,(BitAction)((1-GPIO_ReadOutputDataBit(GPIOD, GPIO_Pin_8))));}
#define LED2_ON_OFF { GPIO_WriteBit(GPIOB, GPIO_Pin_9,(BitAction)((1-GPIO_ReadOutputDataBit(GPIOB, GPIO_Pin_9))));}
#define BEE_ON_OFF { GPIO_WriteBit(GPIOA, GPIO_Pin_4,(BitAction)((1-GPIO_ReadOutputDataBit(GPIOB, GPIO_Pin_4))));}


#ifdef __cplusplus
}
#endif
#endif

