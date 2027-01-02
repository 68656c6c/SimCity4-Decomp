#include "cSC4TrafficNetworkMap.h"

#pragma code_seg(".text$004AE160")
cISC4NetworkOccupant *cSC4TrafficNetworkMap::FindNetworkOccupant(int32_t x, int32_t z, float lowest, float highest) const
{
	TileInfo *tile = FindNetworkTile(x, z, lowest, highest);
	if (tile)
		return tile->occupant;
	return 0;
}
#pragma code_seg()
