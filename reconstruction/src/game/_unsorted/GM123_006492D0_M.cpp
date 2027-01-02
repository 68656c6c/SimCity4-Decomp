#include "cSC4PowerPoleOccupant.h"

#pragma code_seg(".text$006492D0")
void cSC4PowerLineOccupant::SetConnectedPoles(cISC4PowerPoleOccupant *first, cISC4PowerPoleOccupant *second, bool primary)
{
	if (first)
		first->AddRef();
	if (poles[0])
		poles[0]->Release();
	poles[0] = first;
	if (second)
		second->AddRef();
	if (poles[1])
		poles[1]->Release();
	poles[1] = second;
	isPrimary = primary;
}
#pragma code_seg()
