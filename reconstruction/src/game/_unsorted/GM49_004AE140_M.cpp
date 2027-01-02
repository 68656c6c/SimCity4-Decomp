#include "cSC4TrafficNetworkMap.h"

#pragma code_seg(".text$004AE140")
cISC4NetworkOccupant *cSC4TrafficNetworkMap::FindNetworkOccupant(int32_t x, int32_t z) const
{
	TileInfo *tile = SafeGetTileInfoAtCell(x, z);
	if (tile)
		return tile->occupant;
	return 0;
}
#pragma code_seg()
