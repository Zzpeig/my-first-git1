#ifndef  __LCD_DATA_H
#define  __LCD_DATA_H
#include "Screen.h"


//////////显示样式定义/////////////////////////////
u8 tmp[]={"11年22月33日"};
u8 tmp2[]={"11时22分33秒"};
u8 tmp3[]={"123456789"};


///////////可选参数列表///////////////////////////
ParaList _paraList={(u8*)"是否",2};




///////////光标样式定义///////////////////////////
u8 mask[]={1,1,0,0,1,1,0,0,1,1,0,0};//光标样式



///////////屏幕数据定义////////////////////////
Item myItem2[]={{0,0,0,6,tmp,mask,NULL},
               {0,0,0,6,tmp2,mask,NULL},
               {0,0,0,6,(u8 *)"abcdef",NULL,NULL},
               {0,0,0,6,tmp3,mask,NULL},
               {0,0,0,6,tmp,mask,NULL},
               {0,0,0,6,tmp2,mask,NULL},
							 {0,0,0,6,(u8 *)"1b21ef",NULL,NULL},
               {0,0,0,6,(u8 *)"45678",NULL,NULL},};


Item myItem[]={{0,0,0,6,tmp,mask,NULL},
               {0,0,0,6,tmp2,mask,NULL},
               {0,0,0,6,(u8 *)"abcdef",mask,&_paraList},
               {0,0,0,6,tmp3,mask,NULL},
               {0,0,0,6,tmp,mask,NULL},
               {0,0,0,6,tmp2,mask,NULL},
							 {0,0,0,6,(u8 *)"1b21ef",NULL,NULL},
               {0,sizeof(myItem2)/sizeof(Item),0,6,(u8 *)"b23c537",NULL,(Item *)myItem2},

};






#endif

