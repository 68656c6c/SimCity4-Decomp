#include "SC4Point.h"
#include "cISC4NetworkOccupant.h"
#include "cISC4Occupant.h"
#include "cISC4PathInfo.h"
#include "cSC4TrafficNetworkMap.h"

extern const SC4Point<int16_t> DAT_00a8fdc4_004B4300[4];   // kEdgeDeltas in the Mac build, the cell offsets of the four neighbors

#pragma code_seg(".text$004B4300")
// adds an intersection and sets up the signals of its neighbors again
void cSC4TrafficNetworkMap::AddIntersection(cISC4NetworkOccupant *occupant)
{
	if (occupant)
	{
		cISC4PathInfo *pathInfo = occupant->GetPathInfo();
		if (pathInfo && (pathInfo->IsIntersection(1) || pathInfo->IsIntersection(3)))
		{
			std::pair<IntersectionMap::iterator, bool> result = intersections.insert(IntersectionMap::value_type(occupant, IntersectionArray()));
			if (result.second)
			{
				occupant->AddRef();
				InitializeIntersection(occupant, result.first);
			}
		}

		SC4Rect<int32_t> cells;
		occupant->AsOccupant()->GetBoundingCityCells(cells);
		const SC4Point<int16_t> *offset = DAT_00a8fdc4_004B4300;
		for (int side = 0; side < 4; ++side, ++offset)
		{
			for (TileInfo *tile = SafeGetTileInfoAtCell(cells.left + offset->x, cells.top + offset->y); tile; tile = tile->next)
			{
				cISC4NetworkOccupant *neighbor = tile->occupant;
				IntersectionMap::iterator it = intersections.find(neighbor);
				if (it != intersections.end())
					InitializeIntersection(neighbor, it);
			}
		}
	}
}
#pragma code_seg()
