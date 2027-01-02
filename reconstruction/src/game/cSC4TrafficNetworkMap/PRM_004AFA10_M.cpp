#include "cISC4NetworkOccupant.h"
#include "cISC4Occupant.h"
#include "cSC4TrafficNetworkMap.h"

extern float g_b217f0;

#pragma code_seg(".text$004AFA10")
// The network on the cell whose height lies between the two values.
cISC4TrafficNetworkMap::TileInfo *cSC4TrafficNetworkMap::FindNetworkTile(int32_t x, int32_t z, float lowest, float highest) const
{
	if (!initialized)
		return 0;
	cS3DVector3 position(g_b217f0, g_b217f0, g_b217f0);
	TileInfo *tile = SafeGetTileInfoAtCell(x, z);
	while (tile)
	{
		tile->occupant->AsOccupant()->GetPosition(&position);
		if (position.y >= lowest)
		{
			if (position.y <= highest)
				break;
		}
		tile = tile->next;
	}
	return tile;
}
#pragma code_seg()
