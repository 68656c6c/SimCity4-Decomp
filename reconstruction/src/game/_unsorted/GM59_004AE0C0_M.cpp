#include "cSC4TrafficNetworkMap.h"

#pragma code_seg(".text$004AE0C0")
cISC4TrafficNetworkMap::TileInfo *cSC4TrafficNetworkMap::SafeGetTileInfoAtCell(int32_t x, int32_t z) const
{
	TileInfo *tile = 0;
	if (x >= 0 && x < cellCountX && z >= 0 && z < cellCountZ)
		tile = GetTileInfoAtCell(x, z);
	return tile;
}
#pragma code_seg()
