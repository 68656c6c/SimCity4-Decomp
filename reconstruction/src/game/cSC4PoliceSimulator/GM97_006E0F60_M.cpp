#include "cSC4FireProtectionSimulator.h"

#pragma code_seg(".text$006E0F60")
float cSC4FireProtectionSimulator::GetStationDispatchRadius(cISC4Occupant *pStation)
{
	ProtectionEffect effect;
	if (ProtectionGetDispatchEffect(pStation, &effect))
		return effect.radius;
	return 0.0f;
}
#pragma code_seg()
