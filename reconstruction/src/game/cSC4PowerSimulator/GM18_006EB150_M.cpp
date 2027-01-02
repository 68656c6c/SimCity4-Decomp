#include "cISC4City.h"
#include "cISC4Simulator.h"
#include "cSC4PowerSimulator.h"

#pragma code_seg(".text$006EB150")
int32_t cSC4PowerSimulator::GetStrikeLength()
{
	if (strikeStartDate != 0)
		return city->GetSimulator()->GetSimTime() - strikeStartDate;
	return -1;
}
#pragma code_seg()
