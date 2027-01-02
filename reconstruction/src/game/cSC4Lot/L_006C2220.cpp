#include "cSC4Lot.h"

#pragma code_seg(".text$006C2220")
bool cSC4Lot::IsHistorical() const
{
	return (mFlags & kFlagHistorical) ? true : false;
}
#pragma code_seg()
