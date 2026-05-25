#include "GolabelPara.h"
#include "JinGui.h"
#include "usart.h"
#include "cydt1363.h"

QueueHandle_t xQueue;

#define QUEUE_TIMEOUT pdMS_TO_TICKS(100)  // 队列等待超时时间
#define OFFLINE_TIMEOUT pdMS_TO_TICKS(10000)  // 离线超时时间
#define POLL_INTERVAL pdMS_TO_TICKS(100)  // 轮询间隔
#define MAX_RETRY_COUNT 3  // 最大重试次数

u8 send1363buf[UPLIN_RECEIVE_DATA_MAX_LENGTH];
void Uart_Task(void *pvParameters)
{
    xQueue = xQueueCreate(QUEUE_LEN, sizeof(QueueData));
    if(xQueue == NULL) {
        // 添加错误处理逻辑
        xQueue = xQueueCreate(QUEUE_LEN, sizeof(QueueData));
        if(xQueue == NULL) {
            return;
        }
    }
		
	com1363.Init(send1363buf);
    u8 cmdChageFlag = 0; // 测试模式开关，0为批量读取，1为单个参数读取
    while (1) {		
        //上行协议部分
        if(uart1RecvFlag == 1)
        {
            com1363.DuleWithData(uart1RecvData,&uart1RecvLen);
            //DuleWithData(uart1RecvData,&uart1RecvLen);
            uart1RecvFlag = 0;
					if(programUpgrade.upgradeFlag == 1)
						pgRS485_1->uartxDmaClearForUpgrade();
          else
						pgRS485_1->uartxDmaClear();
        }
			
        // 处理响应数据
        if(uart4RecvFlag == 1)
        {
            DealWithJinGuiData(uart4RecvData ,uart4RecvLen);
            uart4RecvFlag = 0;
            pgRS485_2->uartxDmaClear();
        }

        // 优先处理设置命令
        QueueData cmd;
        if(xQueueReceive(xQueue, &cmd, 0) == pdTRUE) {
            if(cmd.addr < 1 || cmd.addr > MAX_MODULES) {
                // LOG_ERROR("Invalid addr:%d", cmd.addr);
                continue;
            }
            SendParamSet(cmd.addr, &cmd);
        }
        else
        {
            // 轮询读取数据
            static uint8_t current_addr = 1;
            if(cmdChageFlag == 0) {
                // 发送批量读取命令
                SendBatchRead(current_addr);
                cmdChageFlag = 1; // 切换到单个参数读取模式
            } else {
                // 发送单个参数读取命令
                SendParamGet(current_addr++, SWITCH_CONTROL_REGISTER);
                cmdChageFlag = 0; // 切换到批量读取模式
            }
            
            if(current_addr > MAX_SLOT_NUM) current_addr = 1;
        }

        // 检查模块在线状态
        TickType_t currentTick = xTaskGetTickCount();
        bool needRefresh = false;
        
        for(int i = 0; i < MAX_SLOT_NUM; i++) {
            if(switchModule.moduleStates[i].onlineStatus && 
                (currentTick - switchModule.moduleStates[i].lastUpdateTick) > OFFLINE_TIMEOUT) 
            {
                u8 slotAddress = ModuleIndexToSlot(i);
                // ModuleState tmpModuleState = {0};
                // memcpy(&switchModule.moduleStates[i], &tmpModuleState, sizeof(ModuleState));
                switchModule.moduleStates[i].onlineStatus = OFFLINE; // 标记离线
                switchModule.moduleStates[i].isCommunicationFailed = true; // 标记通信失败
                needRefresh = true;
            }
        }
        
        if(needRefresh) {
            RefreshOnlineMap(); // 更新在线列表
        }

        vTaskDelay(POLL_INTERVAL);
    }
}
