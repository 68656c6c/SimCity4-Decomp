#include "cSC4PollutionSimulator.h"

#pragma code_seg(".text$006E2FC0")
bool cSC4PollutionSimulator::IsGarbageAccumulated(uint32_t cellX, uint32_t cellZ)
{
	GetGarbageValue(cellX, cellZ, reinterpret_cast<int32_t &>(cellZ));   // the parameter takes the value
	return cellZ >= kGarbagePollutedThreshold ? true : false;
}
#pragma code_seg()
