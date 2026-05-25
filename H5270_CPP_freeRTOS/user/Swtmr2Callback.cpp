#include"GolabelPara.h"

void Swtmr2_Callback(void *parameter)
{
	  pgh5270->GetAdc(gmodulemange);
   	pModule->Reflesh();
}
