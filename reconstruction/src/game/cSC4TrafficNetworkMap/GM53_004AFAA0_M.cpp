#include "cSC4TrafficNetworkMap.h"

#pragma code_seg(".text$004AFAA0")
uint32_t cSC4TrafficNetworkMap::Release()
{
	if (refCount > 1)
		return --refCount;
	Shutdown();
	delete this;
	return 0;
}
#pragma code_seg()
