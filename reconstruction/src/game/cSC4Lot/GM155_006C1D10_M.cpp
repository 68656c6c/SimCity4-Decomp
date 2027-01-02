#include "cSC4Lot.h"

#pragma code_seg(".text$006C1D10")
bool cSC4Lot::HasOrganicRoadAccess(int32_t ePurposeType) const
{
	bool hasAccess;
	std::map<int32_t, bool>::const_iterator found = mRoadAccess.find(0);
	if (found != mRoadAccess.end())
		hasAccess = found->second;
	else
		hasAccess = const_cast<cSC4Lot *>(this)->CalculateRoadAccess();
	if (hasAccess)
		return true;
	if (ePurposeType == 0)
		return false;

	found = mRoadAccess.find(ePurposeType);
	if (found != mRoadAccess.end())
		return found->second;
	return const_cast<cSC4Lot *>(this)->CalculateOrganicRoadAccess(ePurposeType);
}
#pragma code_seg()
