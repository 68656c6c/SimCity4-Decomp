#include "cSC4PollutionSimulator.h"

#pragma code_seg(".text$006E4F70")
int64_t cSC4PollutionSimulator::GetGarbageIncineratedPrevMonth()
{
	return lastGarbageIncinerated;
}
#pragma code_seg()
