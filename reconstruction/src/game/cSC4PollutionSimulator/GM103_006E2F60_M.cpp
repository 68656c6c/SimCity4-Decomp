#include "cSC4PollutionSimulator.h"

#pragma code_seg(".text$006E2F60")
bool cSC4PollutionSimulator::IsAirPolluted(uint32_t cellX, uint32_t cellZ)
{
	GetAirValue(cellX, cellZ, reinterpret_cast<int32_t &>(cellZ));   // the parameter takes the value
	return cellZ >= kAirPollutedThreshold ? true : false;
}
#pragma code_seg()
