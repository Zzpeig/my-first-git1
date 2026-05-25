#include "GolabelPara.h"

#ifdef __cplusplus
extern "C" {
#endif

void HardFault_Handler(void)
{
}

#ifdef __cplusplus
}
#endif

CanBuf sbuf;

u32 t1, t2;

void Port_Task(void *pvParameters)
{

    while (1) {

        pgh5270->portOntick();
        vTaskDelay(40 / portTICK_RATE_MS);
    }
}

void Warn_Task(void *pvParameters)
{
    while (1) {
        pgAlarmAndRecord->OnTick();
        vTaskDelay(1000 / portTICK_RATE_MS);
    }
}

void JinGui_Task(void *pvParameters)
{
    while (1) {

        vTaskDelay(1000 / portTICK_RATE_MS);
    }
}
/*ÄÚ´æ¼à²â
void track_os(void * pvParameters)
{
    u8 *pbuf,a;

      while(1)
     {
           pbuf=(u8 *)pvPortMalloc (sizeof(u8)*512);
           memset(pbuf, 0, 512);
         sprintf((char *)pbuf,"--------------------------Last Memory:%d---------------------------\r\n",xPortGetMinimumEverFreeHeapSize());
         strcat((char *)pbuf+strlen((const char *)pbuf),"Name          \tRun\tPrio\tLastStack\tNo.\r\n");
          vTaskList((char *)pbuf+strlen((const char *)pbuf));

#ifdef USE_RUN_TIME_STATS
         strcat((char *)pbuf+strlen((const char *)pbuf),"Name          \tRunCount      \tUseRate\r\n");
          vTaskGetRunTimeStats((char *)(pbuf + strlen((const char *)pbuf)));
#endif
          strcat((char *)pbuf,"------------------------------------------------------------------------\r\n");
          pgRS485_1->SendData(pbuf,strlen((const char *)pbuf));


         vPortFree(pbuf);

         vTaskDelay(3000 / portTICK_RATE_MS);


     }
}
*/

static TimerHandle_t Swtmr1_Handle = NULL;

static TimerHandle_t Swtmr2_Handle = NULL;
#define USE_RUN_TIME_STATS
// u8 test1=53;
int main(void)
{
    DeviceInit();
#ifdef USE_RUN_TIME_STATS
    TIM2_Init();
#endif
    Swtmr1_Handle = xTimerCreate((const char *)"Timer1",
                                 (TickType_t)1000,
                                 (UBaseType_t)pdTRUE,
                                 (void *)2,
                                 (TimerCallbackFunction_t)Swtmr1_Callback);

    if (Swtmr1_Handle != NULL) {
        xTimerStart(Swtmr1_Handle, 0);
    }

    Swtmr2_Handle = xTimerCreate((const char *)"Timer2",
                                 (TickType_t)100,
                                 (UBaseType_t)pdTRUE,
                                 (void *)3,
                                 (TimerCallbackFunction_t)Swtmr2_Callback);
    if (Swtmr2_Handle != NULL) {
        xTimerStart(Swtmr2_Handle, 0);
    }


    xTaskCreate(Port_Task, (const char *)"PORT", configMINIMAL_STACK_SIZE, NULL, tskIDLE_PRIORITY + 2, NULL);
    xTaskCreate(Warn_Task, (const char *)"WARN", configMINIMAL_STACK_SIZE, NULL, tskIDLE_PRIORITY + 2, NULL);
    //    xTaskCreate(CAN_Task, (const char *)"CANtask", configMINIMAL_STACK_SIZE, NULL, tskIDLE_PRIORITY + 4, NULL);
    xTaskCreate(Uart_Task, (const char *)"Uarttask", configMINIMAL_STACK_SIZE, NULL, tskIDLE_PRIORITY + 4, NULL);
    xTaskCreate(SCREEN_Task, (const char *)"SCREENtask", 256, NULL, tskIDLE_PRIORITY + 3, NULL);
    // xTaskCreate(track_os, (const char *)"trackOS", configMINIMAL_STACK_SIZE, NULL, tskIDLE_PRIORITY + 1, NULL);
	xTaskCreate(DownCtrl_Task, (const char *)"DownCtrltask", 128, NULL, tskIDLE_PRIORITY + 1, NULL);
    vTaskStartScheduler();

    while (1);
}
