#include "cSC4PollutionSimulator.h"

#pragma code_seg(".text$006E4F30")
int64_t cSC4PollutionSimulator::GetGarbageProducedPrevMonth()
{
	return lastGarbageProduced;
}
#pragma code_seg()
