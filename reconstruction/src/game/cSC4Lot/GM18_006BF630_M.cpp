#include "cSC4Lot.h"
#include "cIGZDate.h"
#include "cISC4Simulator.h"

extern cISC4Simulator *DAT_00b43d5c;

#pragma code_seg(".text$006BF630")
uint32_t cSC4Lot::GetDaysSinceLastStateChange() const
{
	if (mStateChangeDay != 0)
		return DAT_00b43d5c->GetSimDate()->DayNumber() - mStateChangeDay;
	return 0;
}
#pragma code_seg()
