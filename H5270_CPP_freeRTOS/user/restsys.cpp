#include "restsys.h"
#include "core_cm3.h"

void SoftReset(void)
{
	
	__set_FAULTMASK(1);
	NVIC_SystemReset();
	
}
