#include "cSC4PollutionSimulator.h"

extern SC4Percentage gNoPercentage_00B49BC4;   // 0%, kSC4PercentageZero in the Mac build

#pragma code_seg(".text$006E3720")
bool cSC4PollutionSimulator::GetRecyclingCenterCurrentCapacity(cISC4Occupant *occupant, SC4Percentage &share)
{
	uint32_t percent;
	bool isFound = GetCurrentCapacity(0x88ed1059, occupant, percent);
	if (isFound)
		share.SetPercent((float)percent);
	else
		share = gNoPercentage_00B49BC4;
	return isFound;
}
#pragma code_seg()
