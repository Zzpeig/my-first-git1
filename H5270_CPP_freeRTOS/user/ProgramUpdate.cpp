#include "ProgramUpdate.h"

ProgramUpgrade programUpgrade;
ProgramUpgrade::ProgramUpgrade()
{
    upgradeFlag      = 0;
    unLockFlashFlag = 0;
}

ProgramUpgrade::~ProgramUpgrade()
{
}

void ProgramUpgrade::SoftReset(void)
{
	
	__set_FAULTMASK(1);
	NVIC_SystemReset();
	
}

void ProgramUpgrade::offlineCounter()
{
	if(updateTimeOutCount > 0)
		updateTimeOutCount--;
	if(updateTimeOutCount == 0)
		 ExitUpgrade();;//清除标志位，释放分配的内存空间
}

s8 ProgramUpgrade::getInfodata(u8 *str)
{
    u8 *tmphead = NULL;
    tmphead     = (u8 *)strstr((const char *)str, DEVICE_TYPE); // 返回H52C0出现的首地址

    if (tmphead == NULL)
        return -1; // 不是本监控型号

    tmphead = (u8 *)strstr((const char *)str, "Data_Type"); // 返回Data_Type出现的首地址

    strtok((char *)tmphead, ":\"");                  // Data_Type
    recFrame.dataType = (u8 *)strtok(NULL, ":\", "); ////Data_Type内容
    strtok(NULL, ":\", ");                           // Ver
    recFrame.version = (u8 *)strtok(NULL, ":\", ");  // Ver内容
    strtok(NULL, ":\", ");                           // Command
    recFrame.command = (u8 *)strtok(NULL, ":\", ");  // Command内容

    return 0;
}
void ProgramUpgrade::SaveDataToFlash(u16 num,u8 *pdata)
{ 
	   //fmc_unlock();
	if(updateFlashStartaddr >= 0x8080000)//超过512K
	{
	   if((num - 1) % 4 == 0)//每4K擦除一次
	   {
			  FLASH_ErasePage(updateFlashStartaddr + ((num - 1) * 1024));
		 }
	}
	else 
	{
		  if((num - 1) % 2 == 0)//每2K擦除一次
	   {
			  FLASH_ErasePage(updateFlashStartaddr +((num - 1) * 1024));
		 }
	}
		 
		 for( u16 i = 0; i < 256; i++)
		 {
			 FLASH_ProgramWord((updateFlashStartaddr + ((num - 1) * 1024) + i * 4), *((u32 *)pdata+i));
		 }
		 
	
}


/**
 *@brief	计算CRC校验
 *@param
 *@return
*/
s8 ProgramUpgrade::CheckCrc16(u8 *addr,u32 num,u8 *pcrc)
{
	unsigned short CRC_Temp = 0xFFFF; 
    u8 i;
   
    while (num--) 
    {
      CRC_Temp ^= *addr++; 
      for (i = 0; i < 8; i++) 
      { 
          if (CRC_Temp & 1) 
          { 
              CRC_Temp >>= 1; 
              CRC_Temp ^= 0xA001; 
          } 
          else
          { 
              CRC_Temp >>= 1; 
          } 
       } 
     } 
    
		 if(CRC_Temp==*((u16 *)pcrc))
		 {
			   return 0;
			 
		 }
		 else
		 {
			   *((u16 *)pcrc)=CRC_Temp;
			   return -1;
		 }
}

u8 *ProgramUpgrade::ReplyUpData(u8 cmd, u8 *asw, u16 *_plen)
{
    u8 *psend = NULL, tt_size, _lenth, tt_size1 = 0;
    *_plen = 0;
    if (asw == NULL) // 返回0K
    {
        if ((cmd == UPDATE_INIT) || (cmd == UPDATE_DOING)) {
            tt_size = strlen(updataOK);
            _lenth  = 19 + tt_size + 3;
            psend = send1363buf;                   // 数据发送缓冲
            memset(psend, 0, _lenth);              // 清零
            memcpy(psend, updatahead, 6);          // 写入头
            memcpy(&psend[19], updataOK, tt_size); // 回复 "reply":"Ok"
        }

    } else // 返回Error
    {

        tt_size  = strlen(updataErr);
        tt_size1 = strlen((const char *)asw);
        _lenth   = 19 + tt_size + tt_size1 + 3;
        //				   psend=(u8*)pvPortMalloc(_lenth);//获取空间
        //				   if(psend==NULL) return 0;
        psend = send1363buf;                           // 数据发送缓冲
        memset(psend, 0, _lenth);                      // 清零
        memcpy(psend, updatahead, 6);                  // 写入头
        memcpy(&psend[19], updataErr, tt_size);        // 回复 "reply":"ERROR"
        strcat((char *)&psend[19], (const char *)asw); // 写入错误类型
    }

    *((u16 *)&psend[6]) = 1;                                        // 填充版本号
    psend[8]            = cmd;                                      // 命令
    *((u16 *)&psend[9]) = _lenth;                                   // 长度
    CheckCrc16(psend, _lenth - 3, &psend[19 + tt_size + tt_size1]); // 设算校验和，_lenth-3扣除两字节CRC及0D，校验和数据回写到&psend[19+tt_size+tt_size1]
    *((u16 *)&psend[_lenth - 1]) = 0x0D;
    *_plen                       = _lenth; // 数据长度
    return psend;
}

void ProgramUpgrade::ExitUpgrade(void)
{

    if (upgradeFlag > 0) {
        if (unLockFlashFlag == 1) {
            FLASH_Lock();
        }
        upgradeFlag = 0;
    }
}

u8 *ProgramUpgrade::UpdateFlash(u8 *pdat, u16 *_plen, u8 ch)
{
    u8 *psend = NULL;
    UpDateInfo *upInfo;
    upInfo = (UpDateInfo *)&pdat[7]; // 由于字节对齐，要取命令字段的前一个字节

    updateTimeOutCount = UPDATE_TIMEOUT_MAX_COUNT; // 最大升级离线计数

    if (upInfo->upcmd == UPDATE_INIT) // dat的内存空间由外部函数释放
    {
        u8 *pdata = &pdat[19];

        if (getInfodata(pdata) == -1)
            return 0; // 型号不对结束升级

        if (recFrame.dataType == NULL)
            return 0; // 无效类型结束升级

        if (strcmp((const char *)recFrame.dataType, "Code") == 0) {
            updateFlashStartaddr = 0x8020800; // 程序备份空间
        } else if (strcmp((const char *)recFrame.dataType, "HTML") == 0) {
            updateFlashStartaddr = 0x8045000; // 网页空间
        } else if (strcmp((const char *)recFrame.dataType, "Font") == 0) {
            updateFlashStartaddr = 0x8040000; // 字库空间,若20K
        } else {
            return 0; // 无效类型结束升级
        }

        if (recFrame.version == NULL)
            return 0; // 无效版本号结束升级

        // if (strcmp((const char *)recFrame.version, CurrVer) <= 0) return 0; // 若升级版本少于等于当前版本，结束本次升级

        if (recFrame.command == NULL)
            return 0; // 无效命令号结束升级

        if (strcmp((const char *)recFrame.command, "Upgrade") == 0) {
            upgradeFlag = ch; // 1;//将通信设置为升级模式（数字节结束一帧），非升级模式为0D结束一帧

            upgradePackLen = 1046;                                  // 设置接收包长为1046
            psend          = ReplyUpData(UPDATE_INIT, NULL, _plen); // 回复 "reply":"Ok"
            upgradeErrorCount = 0;                                     // 超时清零
            recPackNumber        = 1;                                     // 数据包序号初始化
            FLASH_Unlock();                                           // 解锁flash

        } else {

            psend = ReplyUpData(UPDATE_INIT, (u8 *)updataCmdErr, _plen); // 类型,校验错误 回复 "reply":"ERROR","Command Error"
            // 无效命令号结束升级
        }

    } else if ((upInfo->upcmd == UPDATE_START) && (upgradeFlag > 0)) {
    } else if ((upInfo->upcmd == UPDATE_DOING) && (upgradeFlag > 0)) {

        if (CheckCrc16(&pdat[19], 1024, &pdat[1043]) == 0) // 升级帧每帧长度为1045
        {

            if (recPackNumber == upInfo->cpcount) // 目标包正确
            {

                SaveDataToFlash(recPackNumber, &pdat[19]);
                unLockFlashFlag  = 1;                                      // 已经开始升级，已解锁flash,并擦除改写部分flash
                psend          = ReplyUpData(UPDATE_DOING, NULL, _plen); // 回复 "reply":"Ok"
                upgradeErrorCount = 0;                                      // 超时清零

                if (upInfo->tpcount == recPackNumber) // 若当前包为最后一包，更改接收包长为22
                {
                    upgradePackLen = 22; // 校验包长为22
                }
                recPackNumber++;
            } else // 目标包不正确
            {
                upgradeErrorCount++;
                if (upgradeErrorCount > 10) // 错误数超限
                {
                    ExitUpgrade();
                    psend[0] = '\0';

                } else // 未超限，则正常返回
                {
                    psend = ReplyUpData(UPDATE_DOING, (u8 *)updataPacketErr, _plen); // 类型,校验错误 回复 "reply":"ERROR","Current Packet Error"
                }
            }

        } else // 校验错误
        {
            upgradeErrorCount++;
            if (upgradeErrorCount > 10) // 错误数超限
            {
                ExitUpgrade();
                psend[0] = '\0';

            } else // 未超限，则正常返回
            {
                psend = ReplyUpData(UPDATE_INIT, (u8 *)updataCRCErr, _plen); // 类型,校验错误 回复 "reply":"ERROR","CheckSum Error"
            }
        }

    } else if ((upInfo->upcmd == UPDATE_STOP) && (upgradeFlag > 0)) {
        if ((recPackNumber - 1) == upInfo->tpcount) // 目标总包数正确  (（recPackNumber-1）:因为最后一包recPackNumber多加一）
        {

            if (CheckCrc16((u8 *)updateFlashStartaddr, (recPackNumber - 1) * 1024, &pdat[19]) == 0) // 升级帧每帧长度为1045
            {
                FLASH_Lock();

                upgradeFlag = 0;
                if (updateFlashStartaddr == 0x8020800) // 执行区的升级才重启
                {
                    u16 _flag = 0;
                    BKP_WriteBackupRegister(BKP_DR20, 0x5A5A);          // 在备份寄存，设置标志位
                    BKP_WriteBackupRegister(BKP_DR21, upInfo->tpcount); // 在备份寄存器，保存总包数
                    pgh5270->writeI2C(SYS_PARA_FLAG, (u8 *)&_flag, 2);
                    SoftReset();                         // 重启CPU
                } else if (updateFlashStartaddr == 0x8040000) // 字库
                {
                    // #define FONT_DATA_BASE 0x08040000
                    FONT_LEN = *(u16 *)FONT_DATA_BASE; // 读取汉字长度

                    ASC2_1206 = FONT_DATA_BASE + 8;                              // ASCII字模起始位置 固定为偏地址后8个字节
                    FONT_1206 = FONT_DATA_BASE + 8 + 95 * 9;                     // 汉字模起始位置 //总共95个ascii码，每个占9个字节 再加上8字节信息码
                    FONT_TXT  = FONT_DATA_BASE + (*((u16 *)FONT_DATA_BASE + 3)); // 起始位置第4个字节，指定了汉字内码的偏移地址
                }
            }
        }

    } else if (upInfo->upcmd == UPDATE_ERR) {

        upgradeErrorCount++;
        if (upgradeErrorCount > 10) // 错误数超限
        {
            ExitUpgrade();
            psend[0] = '\0';

        } // 未超时，则正常返回错误
        else {
            psend = ReplyUpData(UPDATE_INIT, (u8 *)updataLen, _plen); // 类型,长度错误   回复 "reply":"ERROR","Length Error"
        }
    }

    return psend;
}



