#include "cSC4PollutionSimulator.h"

#pragma code_seg(".text$006E5F20")
uint32_t cSC4PollutionSimulator::Release()
{
	if (refCount > 1)
		return --refCount;
	Shutdown();
	delete this;
	return 0;
}
