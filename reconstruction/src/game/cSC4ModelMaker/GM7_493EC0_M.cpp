#include "cSC4ModelMaker.h"

#pragma code_seg(".text$00493EC0")
uint32_t cSC4ModelMaker::Release()
{
	if (refCount > 1)
		return --refCount;
	Shutdown();
	delete this;
	return 0;
}
#pragma code_seg()
