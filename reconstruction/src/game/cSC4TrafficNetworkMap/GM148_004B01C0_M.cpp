#include "cISC4AutomataManager.h"
#include "cISC4City.h"
#include "cSC4TrafficNetworkMap.h"

extern cISC4City *DAT_00b43cec;

#pragma code_seg(".text$004B01C0")
void cSC4TrafficNetworkMap::DoAnimationTick(uint32_t time, float elapsed)
{
	if (DAT_00b43cec->GetVehicleManager()->IsActive() || DAT_00b43cec->GetPedestrianManager()->IsActive())
		TickIntersections(elapsed);
	if (occupancyChanged)
	{
		occupancyChanged = false;
		for (int x = visibleCells.left; x <= visibleCells.right; x++)
		{
			for (int z = visibleCells.top; z <= visibleCells.bottom; z++)
			{
				for (TileInfo *tile = GetTileInfoAtCell(x, z); tile; tile = tile->next)
				{
					if (tile->occupant)
					{
						UpdateRoadNeighborInfo(tile->occupant, *tile);
						UpdateNetworkOccupancyInfo(tile->occupant, *tile);
					}
				}
			}
		}
	}
	collectionTimer = elapsed + collectionTimer;
	if (collectionTimer >= 1000.0f)
	{
		collectionTimer = 0;
		GarbageCollectPathInfo();
	}
}
#pragma code_seg()
