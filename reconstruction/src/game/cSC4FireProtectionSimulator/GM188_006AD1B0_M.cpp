#include "cSC4FireProtectionSimulator.h"

#pragma code_seg(".text$006AD1B0")
uint32_t cSC4FireProtectionSimulator::Release()
{
	if (refCount > 1)
		return --refCount;
	Shutdown();
	delete this;
	return 0;
}
#pragma code_seg()
