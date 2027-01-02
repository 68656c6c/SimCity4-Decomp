#include "cISC4PowerSimulator.h"
#include "cSC4PollutionSimulator.h"

extern cISC4PowerSimulator *gPowerSimulator_00B43DA0;
extern SC4Percentage gNoPercentage_00B49BC4;   // 0%, kSC4PercentageZero in the Mac build

#pragma code_seg(".text$006E3770")
// The efficiency of all occupants times the condition of this one; 0 and false without power.
bool cSC4PollutionSimulator::GetCurrentOccupantEfficiency(cISC4Occupant *occupant, SC4Percentage &share)
{
	if (gPowerSimulator_00B43DA0->IsOccupantPowered(occupant))
	{
		share = efficiency;
		SC4Percentage condition;
		if (GetCurrentOccupantCondition(occupant, condition))
		{
			share = condition * share;
			return true;
		}
	}
	share = gNoPercentage_00B49BC4;
	return false;
}
#pragma code_seg()
