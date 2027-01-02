#include "cSC4PollutionSimulator.h"

#pragma code_seg(".text$006E2F90")
bool cSC4PollutionSimulator::IsWaterPolluted(uint32_t cellX, uint32_t cellZ)
{
	GetWaterValue(cellX, cellZ, reinterpret_cast<int32_t &>(cellZ));   // the parameter takes the value
	return cellZ >= kWaterPollutedThreshold ? true : false;
}
#pragma code_seg()
