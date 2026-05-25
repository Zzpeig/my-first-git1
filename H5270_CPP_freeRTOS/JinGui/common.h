#ifndef __COMMON_H__
#define __COMMON_H__
#include "JinGui.h"

extern u8 historyArrayIndex;
extern u8 historyIndexMapping[HIS_RECORD_NUM];
extern u8 historyValidDataNum; // 历史记录数量
extern void updateHistoryIndexMapping(SystemHistory* systemHistoryArray);
extern void HistoryRecord(void);

#endif
