#include "cISC4Occupant.h"
#include "cSCPropertyHelp.h"
#include "cSC4PollutionSimulator.h"

extern SC4Percentage gNoPercentage_00B49BC4;   // 0%, kSC4PercentageZero in the Mac build

#pragma code_seg(".text$006E2D70")
bool cSC4PollutionSimulator::GetRecyclingCenterMaxCapacity(cISC4Occupant *occupant, SC4Percentage &share)
{
	share = gNoPercentage_00B49BC4;
	return cSCPropertyHelp::GetPropertyValue(occupant->AsPropertyHolder(), 0x88ed1059, share);
}
#pragma code_seg()
