#include "cISC4Occupant.h"
#include "cISCPropertyHolder.h"
#include "cSC4FireProtectionSimulator.h"

#pragma code_seg(".text$006ACF80")
bool cSC4FireProtectionSimulator::IsFireStation(cISC4Occupant *pStation) const
{
	return pStation->AsPropertyHolder()->HasProperty(0x08f55dc2);
}
#pragma code_seg()
