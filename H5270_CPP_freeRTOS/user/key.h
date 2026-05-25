#ifndef  __KEY_H
#define  __KEY_H

#include "stm32f10x.h"


typedef enum {
	KEY_NONE   = 0,
	KEY_UP ,
	KEY_DOWN,
	KEY_ENTER,
	KEY_ESC,
	
}KeyStats;


typedef struct
{
	u8 presskey:4;
	u8 keyConut:4;
}KeyCtrl;

#endif

