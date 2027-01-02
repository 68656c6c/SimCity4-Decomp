#include "cSC4PowerPoleOccupant.h"

#pragma code_seg(".text$00649270")
bool cSC4PowerLineOccupant::Shutdown()
{
	SetConnectedPoles(0, 0, false);
	return cSC4Occupant::Shutdown();
}
#pragma code_seg()
