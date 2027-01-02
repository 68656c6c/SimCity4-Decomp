#include "cSC4Lot.h"

#pragma code_seg(".text$006BF460")
uint32_t cSC4Lot::Release()
{
	if (refCount > 1)
		return --refCount;
	Shutdown();
	delete this;
	return 0;
}
#pragma code_seg()
