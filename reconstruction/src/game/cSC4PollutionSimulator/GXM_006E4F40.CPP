#include "cSC4PollutionSimulator.h"

#pragma code_seg(".text$006E4F40")
int64_t cSC4PollutionSimulator::GetGarbageImportedPrevMonth()
{
	return lastGarbageImported;
}
#pragma code_seg()
