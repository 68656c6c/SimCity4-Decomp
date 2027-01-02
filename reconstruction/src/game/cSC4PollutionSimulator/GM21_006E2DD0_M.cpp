#include "cSC4PollutionSimulator.h"

#pragma code_seg(".text$006E2DD0")
bool cSC4PollutionSimulator::GetIncineratorCurrentCapacity(cISC4Occupant *occupant, uint32_t &capacity)
{
	capacity = 0;
	return GetCurrentCapacity(0xa8ebcf0c, occupant, capacity);
}
#pragma code_seg()
