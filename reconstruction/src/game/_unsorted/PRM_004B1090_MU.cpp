#include "cSC4TrafficNetworkMap.h"

#pragma code_seg(".text$004B1090")
bool cSC4TrafficNetworkMap::HandleTuningParametersChanged()
{
	IntersectionMap::iterator it;
	for (it = intersections.begin(); it != intersections.end(); ++it)
	{
		cISC4NetworkOccupant *occupant = (*it).first;
		InitializeIntersection(occupant, it);
	}
	return true;
}
#pragma code_seg()
