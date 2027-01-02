#include "cSC4Lot.h"

#pragma code_seg(".text$006C2150")
bool cSC4Lot::IsInLivableState() const
{
	return mState == kStateOccupied;
}
#pragma code_seg()
