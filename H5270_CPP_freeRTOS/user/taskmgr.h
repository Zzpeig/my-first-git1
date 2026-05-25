#ifndef __TASK_MGR_H
#define __TASK_MGR_H

#ifdef __cplusplus
 extern "C" {
#endif 

//#include "driver.h"
#include "data_type.h"

#define  KEYSCANTIME		2			// 20ms

union MessageMapFunctions
{
	PFNU8 pfn;

	void (*pfn_vv)(void);
	void (*pfn_vb)(u8);
	void (*pfn_vc)(u8);
	void (*pfn_vw)(u16);
	void (*pfn_vd)(unsigned long);
	void (*pfn_vbb)(BOOLEAN, BOOLEAN);
	BOOLEAN (*pfn_bv)(void);
	BOOLEAN (*pfn_bb)(BOOLEAN);
	BOOLEAN (*pfn_bc)(u8);
};

typedef struct messageEntry
{
	unsigned int _sig;
	unsigned long _wParam;
	PFNU8 _pfn;
} MSGENTRY;

#define MAX_MSGPOOL_SIZE	32

typedef struct MsgPool
{
	u8 _head;
	u8 _tail;
	struct messageEntry _msgEntry[MAX_MSGPOOL_SIZE];
} MSGPOOL;

extern MSGPOOL gIntMsgPool;
//extern MSGPOOL gMsgPool;

enum Sig
{
	Sig_end=0,

	Sig_vv,		// void (void)
	Sig_vb,		// void (bool)
	Sig_vc,		// void (BYTE)
	Sig_vw,		// void (WORD)
	Sig_vd,		// void (DWORD)
	Sig_vbb,	// void (bool, bool)
	Sig_bv,		// bool (void)
	Sig_bb,		// bool (bool)
	Sig_bc		// bool (BYTE)
};



extern  void HW_Timer1_Init(void);
extern MSGENTRY* GetIntMessage(void);
extern BOOLEAN SendIntMessage(u8 sig, u16 wParam, PFNU8 pfn);
extern void DispatchMessages(MSGENTRY* lpEntry);
#ifdef __cplusplus
}
#endif 

#endif
