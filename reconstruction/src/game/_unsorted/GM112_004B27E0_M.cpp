#include "cSC4TrafficNetworkMap.h"

#pragma code_seg(".text$004B27E0")
void cSC4TrafficNetworkMap::UpdateIntersection(cISC4NetworkOccupant *occupant)
{
	IntersectionMap::iterator it = intersections.find(occupant);
	if (it != intersections.end())
		InitIntersectionProps(occupant, (*it).second);
}
#pragma code_seg()
