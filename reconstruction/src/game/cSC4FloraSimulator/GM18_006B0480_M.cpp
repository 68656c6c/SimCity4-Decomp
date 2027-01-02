#include "cSC4FloraSimulator.h"

#pragma code_seg(".text$006B0480")
uint32_t cSC4FloraSimulator::Release()
{
	if (refCount > 1)
		return --refCount;
	Shutdown();
	delete this;
	return 0;
}
#pragma code_seg()
