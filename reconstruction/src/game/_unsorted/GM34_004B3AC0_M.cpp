#include "cSC4TrafficNetworkMap.h"

#pragma code_seg(".text$004B3AC0")
cISC4TrafficNetworkMap::TileInfo *cSC4TrafficNetworkMap::GetTileInfoAtCell(int32_t x, int32_t z) const
{
	return tiles[(z << rowShift) + x];
}
#pragma code_seg()
