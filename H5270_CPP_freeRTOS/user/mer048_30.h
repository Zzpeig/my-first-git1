#ifndef  __MER048_30_H
#define  __MER048_30_H

#include "commondata.h"


class mer048_30
{
	public:
 mer048_30(){};
~mer048_30(){};

	ModuleManage * m_pgmodulemange;

	void Init(ModuleManage & rmodulemange);
	
	ModuleData * m_pmoduledata ;
	u8 *m_pDelayCount;
	u8 OnTickCmd(u8 *buf);
	void DealWithData(u8 *buf);
	void DetectModuleOnline(u8 n);
	u8 senddata(u8 add,u8 cmd,u8 *pdat,u8 *buf);
	//void ClrCommFault(u8 n);
	 
};




#endif












