#include "cSC4TrafficAutomataManager.h"
#include "cISC4NetworkOccupant.h"

#pragma code_seg(".text$0054D260")
// Whether traffic can come in over this side: the cell behind it is not visible, has no network, or only one with the flag 0x200000.
bool cSC4TrafficAutomataManager::IsOffscreenEntryEdge(cISC4TrafficNetworkMap::TileInfo *tile, int32_t x, int32_t z, uint8_t edge)
{
	const SC4Rect<int32_t> &visible = trafficNetwork->GetVisibleCellRect();
	switch (edge)
	{
	case 0:
		x--;
		break;
	case 1:
		z--;
		break;
	case 2:
		x++;
		break;
	case 3:
		z++;
		break;
	}
	if (visible.Contains(x, z))
	{
		cISC4NetworkOccupant *occupant = trafficNetwork->FindNetworkOccupant(x, z);
		if (occupant && !occupant->HasNetworkFlag(0x200000))
			return false;
	}
	return true;
}
#pragma code_seg()
