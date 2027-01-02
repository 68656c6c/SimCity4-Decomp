#include "cISC4NetworkOccupant.h"
#include "cSC4TrafficNetworkMap.h"

#pragma code_seg(".text$004AE0F0")
cISC4TrafficNetworkMap::TileInfo *cSC4TrafficNetworkMap::GetTileInfoByNetwork(cISC4NetworkOccupant *occupant) const
{
	uint32_t x, z;
	occupant->GetOccupiedCell(x, z);
	TileInfo *tile = SafeGetTileInfoAtCell(x, z);
	while (tile && tile->occupant != occupant)
		tile = tile->next;
	return tile;
}
#pragma code_seg()
