#include "cSC4Lot.h"

#pragma code_seg(".text$006C2160")
bool cSC4Lot::HasCapacity() const
{
	return mState >= kStateConstruction && mState < kStateAbandoned;
}
#pragma code_seg()
