#include "cSC4Lot.h"

#pragma code_seg(".text$006C21B0")
bool cSC4Lot::GetHasPower() const
{
	return (mFlags & kFlagHasPower) ? true : false;
}
#pragma code_seg()
