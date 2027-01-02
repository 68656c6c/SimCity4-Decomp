#include "cSC4PoliceSimulator.h"

#pragma code_seg(".text$006E14B0")
uint32_t cSC4PoliceSimulator::GetJailCount()
{
	return jails.size();
}
#pragma code_seg()
