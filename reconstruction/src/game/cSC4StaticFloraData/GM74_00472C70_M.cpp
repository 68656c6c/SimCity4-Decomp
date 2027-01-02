#include "cSC4StaticFloraData.h"

#pragma code_seg(".text$00472C70")
uint32_t cSC4StaticFloraData::Release()
{
	if (refCount > 1)
		return --refCount;
	exemplar = 0;
	delete this;
	return 0;
}
#pragma code_seg()
