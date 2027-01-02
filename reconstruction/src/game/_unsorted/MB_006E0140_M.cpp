#include "cIGZDate.h"
#include "cISC4City.h"
#include "cISC4Simulator.h"
#include "cSC4FireProtectionSimulator.h"

#pragma code_seg(".text$006E0140")
uint32_t cSC4FireProtectionSimulator::GetStrikeLength()
{
	if (strikeStartDate != 0)
		return city->GetSimulator()->GetSimDate()->DayNumber() - strikeStartDate;
	return (uint32_t)-1;
}
#pragma code_seg()
