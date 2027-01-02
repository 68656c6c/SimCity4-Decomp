#include "cSC4PollutionSimulator.h"

#pragma code_seg(".text$006E4F60")
int64_t cSC4PollutionSimulator::GetGarbageRecycledPrevMonth()
{
	return (int64_t)lastGarbageRecycled;
}
#pragma code_seg()
