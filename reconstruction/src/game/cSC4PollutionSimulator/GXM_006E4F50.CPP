#include "cSC4PollutionSimulator.h"

#pragma code_seg(".text$006E4F50")
int64_t cSC4PollutionSimulator::GetGarbageExportedPrevMonth()
{
	return lastGarbageExported;
}
#pragma code_seg()
