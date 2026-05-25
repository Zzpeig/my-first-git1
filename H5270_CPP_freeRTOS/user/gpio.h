#ifndef  _GPIO_H_
#define  _GPIO_H_

#include "myqueue.h"


//-------------IO pin name ------------------//
//output

#define Relayer1 0
#define Relayer2 1
#define Relayer3 2
#define Relayer4 3
#define Relayer5 4
#define Relayer6 5
#define Relayer7 6
#define RUN_LED  7
#define WARN_LED 8
#define BEE      9

//input

#define READ_DI1  0  //电池
#define READ_DI2  1  //负载
#define READ_DI3  2  //门上禁



#define KEY_OK   3
#define KEY_DOWN 4
#define KEY_UP   5
#define KEY_ESC  6



//-------------IO pin status------------//
#define ON        1
#define OFF       0

#define LED_ON    0
#define LED_OFF   1

#define BEE_ON    0
#define BEE_OFF   1

#define DOWN 0
#define UP   1

#define Bit_SET 1
#define Bit_CLR 0

//----------------------Key status--------//

typedef enum {
  KEYNONE =0,
  KEYUP ,
	KEYDOWN,
	KEYENTER,
	KEYESC
} KeyStats;

typedef struct
{
	u8 presskey:4;
	u8 keyConut:4;
}KeyCtrl;



class gpio{
	

private:	
	KeyCtrl keyCtrl[4];	
public:	

KeyStats m_vkey;
u16 m_delay;
	
gpio();
void set(u8 pin,u8 _status);
FlagStatus get(u8 pin);	
void setOnOff(u8 pin);
void scankey(u16 _delay);	
	
};


#endif
