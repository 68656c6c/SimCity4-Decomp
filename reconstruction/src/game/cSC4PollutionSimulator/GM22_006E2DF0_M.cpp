#include "cSC4PollutionSimulator.h"

#pragma code_seg(".text$006E2DF0")
bool cSC4PollutionSimulator::GetWasteToEnergyCurrentCapacity(cISC4Occupant *occupant, uint32_t &capacity)
{
	capacity = 0;
	return GetCurrentCapacity(0x48ebd0b1, occupant, capacity);
}
#pragma code_seg()
