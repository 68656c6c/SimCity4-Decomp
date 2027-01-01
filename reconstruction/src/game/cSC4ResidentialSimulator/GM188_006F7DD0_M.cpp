#include "cSC4ResidentialSimulator.h"

#pragma code_seg(".text$006F7DD0")
uint32_t cSC4ResidentialSimulator::Release()
{
	if (refCount > 1)
		return --refCount;
	Shutdown();
	delete this;
	return 0;
}
#pragma code_seg()
