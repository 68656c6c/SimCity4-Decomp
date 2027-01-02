#include "cSC4BuildingDevelopmentSimulator.h"

#pragma code_seg(".text$006959B0")
uint32_t cSC4BuildingDevelopmentSimulator::Release()
{
	if (refCount > 1) return --refCount;
	Shutdown();
	delete this;
	return 0;
}
#pragma code_seg()
