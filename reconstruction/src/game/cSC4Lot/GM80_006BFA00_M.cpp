#include "cSC4Lot.h"

#pragma code_seg(".text$006BFA00")
uint32_t cSC4Lot::GetBuildingType(bool bForceCalculation) const
{
	if (bForceCalculation && mBuildingType == 0 && mConfiguration && mState != 6)
		return mConfiguration->GetID();
	return mBuildingType;
}
#pragma code_seg()
