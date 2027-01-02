#include "cSC4PollutionSimulator.h"

#pragma code_seg(".text$006E3250")
// Keeps the sum from 0 to the largest int64_t.
void cSC4PollutionSimulator::GarbagePutInLandfill(int32_t garbage)
{
	if (garbage > 0)
	{
		if (garbageLandfilled + garbage < garbageLandfilled)
			garbage = (int32_t)(0x7fffffffffffffffLL - garbageLandfilled);
	}
	else if (garbage < 0)
	{
		if (garbageLandfilled + garbage > garbageLandfilled)
			garbage = (int32_t)-garbageLandfilled;
	}
	garbageLandfilled += garbage;
}
#pragma code_seg()
