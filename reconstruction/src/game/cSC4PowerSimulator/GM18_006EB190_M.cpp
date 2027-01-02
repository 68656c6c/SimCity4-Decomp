#include "cSC4PowerSimulator.h"

#pragma code_seg(".text$006EB190")
uint32_t cSC4PowerSimulator::Release()
{
	if (refCount > 1)
		return --refCount;
	Shutdown();
	delete this;
	return 0;
}
#pragma code_seg()
