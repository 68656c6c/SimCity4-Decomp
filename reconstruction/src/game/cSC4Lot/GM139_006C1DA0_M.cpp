#include "cSC4Lot.h"

#pragma code_seg(".text$006C1DA0")
void cSC4Lot::UpdateRoadAccess()
{
	CalculateRoadAccess();
	for (std::map<int32_t, bool>::iterator it = mRoadAccess.begin(); it != mRoadAccess.end(); ++it)
	{
		if (it->first)
			CalculateOrganicRoadAccess(it->first);
	}
}
#pragma code_seg()
