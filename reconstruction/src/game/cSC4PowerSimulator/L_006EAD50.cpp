#include "cSC4PowerSimulator.h"

#pragma code_seg(".text$006EAD50")
bool cSC4PowerSimulator::GetSupplyValue(int32_t x, int32_t z)
{
	return IsPowered(x, z);
}
#pragma code_seg()
