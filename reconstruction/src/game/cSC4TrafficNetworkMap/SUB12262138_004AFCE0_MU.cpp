#include "cISC4City.h"
#include "cISC4NetworkOccupant.h"
#include "cISC4Occupant.h"
#include "cSC4TrafficNetworkMap.h"

extern cISC4City *DAT_00b43cec_004AFCE0;   // 0xB43CEC

#pragma code_seg(".text$004AFCE0")
void cSC4TrafficNetworkMap::UpdateRoadNeighborInfo(cISC4NetworkOccupant *occupant, TileInfo &tile)
{
	tile.zoneMask = 0;
	tile.wealthMask = 0;
	tile.purposeMask = 0;
	for (int side = 0; side < 4; ++side)
		tile.traffic[side] = 0;

	SC4Rect<int32_t> cells;
	occupant->AsOccupant()->GetBoundingCityCells(cells);
	if (DAT_00b43cec_004AFCE0->GetLotManager())
	{
		bool found;
		int x, z;

		// up to three cells away on each side
		found = false;
		for (z = cells.top; z <= cells.bottom && !found; ++z)
			for (x = cells.left - 1; x >= cells.left - 3 && !found; --x)
				found = CheckCellOccupancy(x, z, 0, tile);

		found = false;
		for (z = cells.top; z <= cells.bottom && !found; ++z)
			for (x = cells.right + 1; x <= cells.right + 3 && !found; ++x)
				found = CheckCellOccupancy(x, z, 2, tile);

		// the binary tests z <= top - 3 here (0x004AFDDA), so this loop never runs
		found = false;
		for (x = cells.left; x <= cells.right && !found; ++x)
			for (z = cells.top - 1; z <= cells.top - 3 && !found; --z)
				found = CheckCellOccupancy(x, z, 1, tile);

		found = false;
		for (x = cells.left; x <= cells.right && !found; ++x)
			for (z = cells.bottom + 1; z <= cells.bottom + 3 && !found; ++z)
				found = CheckCellOccupancy(x, z, 3, tile);
	}
}
#pragma code_seg()
