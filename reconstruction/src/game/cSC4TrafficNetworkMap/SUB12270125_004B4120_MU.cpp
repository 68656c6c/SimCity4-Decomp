#include "cISC4NetworkOccupant.h"
#include "cISC4Occupant.h"
#include "cSC4TrafficNetworkMap.h"

#pragma code_seg(".text$004B4120")
bool cSC4TrafficNetworkMap::HandleRemoveNetworkOccupant(cISC4NetworkOccupant *occupant)
{
	RemoveIntersection(occupant);
	RemoveTrainJunction(occupant);
	SC4Rect<int32_t> cells;
	occupant->AsOccupant()->GetBoundingCityCells(cells);
	for (int x = cells.left; x <= cells.right; x++)
	{
		for (int z = cells.top; z <= cells.bottom; z++)
		{
			TileInfo **link = &tiles[(z << rowShift) + x];
			if (link)
			{
				TileInfo *tile = *link;
				while (tile)
				{
					if (tile->occupant == occupant)
					{
						*link = tile->next;
						ReleaseTileInfo(tile);
						delete tile;
						tile = *link;
					}
					else
					{
						link = &tile->next;
						tile = *link;
					}
				}
			}
		}
	}
	RemoveUnusableNetworkOccupant(occupant, &cells);
	return true;
}
#pragma code_seg()
