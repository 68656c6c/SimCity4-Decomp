#include "cISC4Occupant.h"
#include "cSC4TrafficNetworkMap.h"

#pragma code_seg(".text$004ADF00")
bool cStoplightPropFilter::IsOccupantIncluded(cISC4Occupant *occupant)
{
	bool isIncluded = false;
	if (occupant->GetType() == 0xa823821e && (occupant->IsOccupantGroup(0x5002) || occupant->IsOccupantGroup(0x5003)))
		isIncluded = true;
	return isIncluded;
}
#pragma code_seg()
