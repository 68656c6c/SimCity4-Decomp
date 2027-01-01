#include "cSC4PollutionSimulator.h"

#pragma code_seg(".text$006E32E0")
// Keeps the supply from 0 to the largest int32_t.
void cSC4PollutionSimulator::AddToGarbageSupply(int32_t garbage)
{
	if (garbage > 0 && garbageSupply + garbage < garbageSupply) garbage = 0x7fffffff - garbageSupply;
	else if (garbage < 0 && garbageSupply + garbage < 0) garbage = -garbageSupply;
	garbageSupply += garbage;
	if (garbageSupply < 0) garbageSupply = 0;
}
#pragma code_seg()
