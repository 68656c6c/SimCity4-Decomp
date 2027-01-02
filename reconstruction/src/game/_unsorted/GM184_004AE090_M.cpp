#include "cISC4NetworkOccupant.h"
#include "cSC4TrafficNetworkMap.h"

#pragma code_seg(".text$004AE090")
bool cSC4TrafficNetworkMap::ConnectionExists(cISC4NetworkOccupant *occupant, uint8_t entryEdge, uint8_t exitEdge, int32_t pathType) const
{
	bool exists = false;
	if (occupant)
		exists = occupant->PathConnectionExists(pathType, entryEdge, exitEdge) != 0;   // the program tests the result here
	return exists;
}
#pragma code_seg()
