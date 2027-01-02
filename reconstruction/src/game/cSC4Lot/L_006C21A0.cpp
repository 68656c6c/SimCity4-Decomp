#include "cSC4Lot.h"

#pragma code_seg(".text$006C21A0")
bool cSC4Lot::GetNeedsPower() const
{
	return (mFlags & kFlagNeedsPower) ? true : false;
}
#pragma code_seg()
