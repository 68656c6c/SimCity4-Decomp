#include "cSC4TrafficNetworkMap.h"

extern float DAT_00b21c7c_004B2F70;   // time between two changes of the lights of roads
extern float DAT_00b21c80_004B2F70;   // the same for avenues

#pragma code_seg(".text$004B2F70")
void cSC4TrafficNetworkMap::TickIntersections(float elapsed)
{
	elapsed *= 0.001f;
	if ((roadTimer += elapsed) >= DAT_00b21c7c_004B2F70)
	{
		roadTimer = 0;
		roadPhase = !roadPhase;
	}
	if ((avenueTimer += elapsed) >= DAT_00b21c80_004B2F70)
	{
		avenueTimer = 0;
		avenuePhase = !avenuePhase;
	}
	if (intersectionsChanged)
	{
		UpdateIntersectionMap();
		intersectionsChanged = false;
	}
	for (int z = visibleCells.top; z <= visibleCells.bottom; z++)
	{
		for (int x = visibleCells.left; x <= visibleCells.right; x++)
		{
			for (TileInfo *tile = GetTileInfoAtCell(x, z); tile; tile = tile->next)
			{
				cISC4NetworkOccupant *occupant = tile->occupant;
				if (occupant)
				{
					IntersectionMap::iterator it = intersections.find(occupant);
					if (it != intersections.end())
						TickSingleIntersection(occupant, (*it).second, elapsed);
				}
			}
		}
	}
	int i = 0;
	int updated = 0;
	for (; i < 0x40; i++)
	{
		if (updated >= 4)
			break;
		if (++timingCellX >= cellCountX)
		{
			timingCellX = 0;
			if (++timingCellZ >= cellCountZ)
				timingCellZ = 0;
		}
		TileInfo *tile = GetTileInfoAtCell(timingCellX, timingCellZ);
		if (tile)
		{
			for (; tile; tile = tile->next)
			{
				cISC4NetworkOccupant *occupant = tile->occupant;
				if (occupant)
				{
					IntersectionMap::iterator it = intersections.find(occupant);
					if (it != intersections.end())
						UpdateIntersectionTiming(occupant, (*it).second);
				}
			}
			updated++;
		}
	}
}
#pragma code_seg()
