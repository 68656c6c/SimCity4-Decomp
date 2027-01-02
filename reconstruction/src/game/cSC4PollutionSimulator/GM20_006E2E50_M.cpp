#include "cSC4PollutionSimulator.h"

#pragma code_seg(".text$006E2E50")
bool cSC4PollutionSimulator::GetWaterTreatmentUsedCapacity(cISC4Occupant *occupant, uint32_t &capacity)
{
	capacity = 0;
	return GetMaxCapacity(0x28ecf510, occupant, capacity);
}
#pragma code_seg()
