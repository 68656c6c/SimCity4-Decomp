#include "cISC4Occupant.h"
#include "cSC4PollutionSimulator.h"
#include "cSCPropertyHelp.h"

#pragma code_seg(".text$006E2E70")
bool cSC4PollutionSimulator::GetIncineratorUsedCapacity(cISC4Occupant *occupant, uint32_t &capacity)
{
	capacity = 0;
	return cSCPropertyHelp::GetPropertyValue(occupant->AsPropertyHolder(), 0xe8ecf641, capacity);
}
#pragma code_seg()

#pragma code_seg(".text$006E2EA0")
bool cSC4PollutionSimulator::GetWasteToEnergyUsedCapacity(cISC4Occupant *occupant, uint32_t &capacity)
{
	capacity = 0;
	return cSCPropertyHelp::GetPropertyValue(occupant->AsPropertyHolder(), 0x88ecf76c, capacity);
}
#pragma code_seg()
