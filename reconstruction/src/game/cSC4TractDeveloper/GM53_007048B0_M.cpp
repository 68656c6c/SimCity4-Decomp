#include "cSC4TractDeveloper.h"

#pragma code_seg(".text$007048B0")
uint32_t cSC4TractDeveloper::Release()
{
	if (mRefCount > 1)
		return --mRefCount;
	Shutdown();
	delete this;
	return 0;
}
#pragma code_seg()
