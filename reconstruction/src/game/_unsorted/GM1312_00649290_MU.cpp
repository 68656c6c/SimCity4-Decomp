#include "cSC4PowerPoleOccupant.h"

#pragma code_seg(".text$00649290")
void cSC4PowerLineOccupant::GetConnectedPoles(cISC4PowerPoleOccupant *&first, cISC4PowerPoleOccupant *&second, bool &primary)
{
	if (poles[0])
		poles[0]->AddRef();
	first = poles[0];
	if (poles[1])
		poles[1]->AddRef();
	second = poles[1];
	primary = isPrimary;
}
