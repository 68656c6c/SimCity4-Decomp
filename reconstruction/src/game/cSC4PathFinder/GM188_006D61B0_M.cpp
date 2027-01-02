#include "cSC4PathFinder.h"

#pragma code_seg(".text$006D61B0")
uint32_t cSC4PathFinder::Release()
{
	if (refCount > 1)
		return --refCount;
	if (isInitialized)
		Shutdown();
	delete this;
	return 0;
}
#pragma code_seg()
