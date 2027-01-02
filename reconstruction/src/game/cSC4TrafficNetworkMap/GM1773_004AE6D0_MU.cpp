#include "cISC4AutomataManager.h"
#include "cISC4City.h"
#include "cISC4NetworkOccupant.h"
#include "cRZTimer.h"
#include "cSC4TrafficNetworkMap.h"

extern cISC4City *DAT_00b43cec_004AE6D0;

#pragma code_seg(".text$004AE6D0")
void cSC4TrafficNetworkMap::GarbageCollectPathInfo()
{
	if (collectionCellX < 0 || collectionCellX >= cellCountX)
		collectionCellX = 0;
	if (collectionCellZ < 0 || collectionCellZ >= cellCountZ)
		collectionCellZ = 0;
	bool hasAutomata = DAT_00b43cec_004AE6D0->GetVehicleManager()->IsActive() || DAT_00b43cec_004AE6D0->GetPedestrianManager()->IsActive();
	float milliseconds;
	cRZTimer timer(4);
	timer.Start();
	while (collectionCellX < cellCountX && collectionCellZ < cellCountZ)
	{
		if (!hasAutomata || !visibleCells.Contains(collectionCellX, collectionCellZ))
		{
			for (TileInfo *tile = GetTileInfoAtCell(collectionCellX, collectionCellZ); tile; tile = tile->next)
			{
				if (tile->occupant && !tile->occupant->HasNetworkFlag(0x80000))
					tile->occupant->ReleasePathInfo();
			}
		}
		collectionCellX = collectionCellX + 1;
		if (collectionCellX >= cellCountX)
		{
			collectionCellX = 0;
			collectionCellZ = collectionCellZ + 1;
		}
		timer.GetElapsedTime(&milliseconds);
		if (milliseconds >= 5.0f)
			break;
	}
	timer.Stop();
}
#pragma code_seg()
