#include "cISC4Occupant.h"
#include "cSCPropertyHelp.h"
#include "cSC4PollutionSimulator.h"

extern SC4Percentage DAT_00b49bc4;   // the value without the property

#pragma code_seg(".text$006E2D70")
bool cSC4PollutionSimulator::GetRecyclingCenterMaxCapacity(cISC4Occupant *occupant, SC4Percentage &share)
{
	share = DAT_00b49bc4;
	return cSCPropertyHelp::GetPropertyValue(occupant->AsPropertyHolder(), 0x88ed1059, share);
}
#pragma code_seg()
