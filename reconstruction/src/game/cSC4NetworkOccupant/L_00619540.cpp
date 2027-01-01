#include "cSC4NetworkOccupant.h"

#pragma code_seg(".text$00619540")
void cSC4NetworkOccupant::MarkLightingUpdateNeeded()
{
	ClearNetworkFlag(kLightingValid);
}
#pragma code_seg()
