#include "cSC4Lot.h"

#pragma code_seg(".text$006BF200")
void cSC4Lot::PostCityInit()
{
	// SetFlags() acts only on a bit that changes
	int8_t flags = mFlags;
	mFlags = 0;
	SetFlags(flags);
}
#pragma code_seg()
