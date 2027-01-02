#include "cISC4Occupant.h"
#include "cSC4FireProtectionSimulator.h"
#include "cSCPropertyHelp.h"

#pragma code_seg(".text$006F6F30")
bool cSC4FireProtectionSimulator::IsStationOnStrike(cISC4Occupant *pStation)
{
	uint32_t startDate = 0;
	cISCPropertyHolder *properties = pStation->AsPropertyHolder();
	if (cSCPropertyHelp::GetPropertyValue(properties, 0xeaa69f83, startDate))
		return startDate > 0;
	return false;
}
#pragma code_seg()
