#include "cSC4TrafficNetworkMap.h"

#pragma code_seg(".text$004AE1D0")
uint16_t *cSC4TrafficNetworkMap::GetAutomataCount(cISC4NetworkOccupant *occupant, int32_t populateLayer, int32_t pathType, uint8_t entryEdge, uint8_t exitEdge)
{
	return GetAutomataCount(occupant, populateLayer, (((static_cast<uint32_t>(pathType) << 16) | entryEdge) << 8) | exitEdge);
}
#pragma code_seg()
