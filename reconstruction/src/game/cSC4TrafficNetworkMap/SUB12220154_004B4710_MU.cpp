#include <string.h>
#include "cISC4NetworkOccupant.h"
#include "cISC4Occupant.h"
#include "cSC4TrafficNetworkMap.h"

#pragma code_seg(".text$004B4710")
bool cSC4TrafficNetworkMap::HandleNetworkOccupantUsable(cISC4NetworkOccupant *occupant, bool removeFromUnusable)
{
	if (occupant)
	{
		occupant->AddRef();
		SC4Rect<int32_t> cells;
		occupant->AsOccupant()->GetBoundingCityCells(cells);
		for (int x = cells.left; x <= cells.right; ++x)
		{
			for (int z = cells.top; z <= cells.bottom; ++z)
			{
				TileInfo *tile = new TileInfo;
				tile->occupant = occupant;
				occupant->AddRef();
				tile->next = 0;
				tile->zoneMask = 0;
				tile->wealthMask = 0;
				tile->purposeMask = 0;
				for (int i = 0; i < 4; ++i)
				{
					tile->traffic[i] = 0;
					memset(tile->turns[i], 0, sizeof(tile->turns[i]));
				}
				TileInfo **cell = &tiles[(z << rowShift) + x];
				tile->next = *cell;
				*cell = tile;
			}
		}
		if (removeFromUnusable)
			RemoveUnusableNetworkOccupant(occupant, &cells);
		if (networkFilter->IsOccupantIncluded(occupant->AsOccupant()))
		{
			AddIntersection(occupant);
			AddTrainJunction(occupant);
		}
		occupant->Release();
	}
	return true;
}
#pragma code_seg()
