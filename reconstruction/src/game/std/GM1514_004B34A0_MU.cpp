#include <algorithm>
#include "cISC4NetworkOccupant.h"
#include "cISC4Occupant.h"
#include "cSC4TrafficNetworkMap.h"

#pragma code_seg(".text$004B34A0")
void cSC4TrafficNetworkMap::RemoveUnusableNetworkOccupant(cISC4NetworkOccupant *occupant, SC4Rect<int32_t> *cells)
{
	if (!occupant)
		return;
	uint32_t key;
	if (!cells)
	{
		SC4Rect<int32_t> occupied;
		occupant->AsOccupant()->GetBoundingCityCells(occupied);
		key = occupied.left << 16 | occupied.top;
	}
	else
	{
		key = cells->left << 16 | cells->top;
	}
	UnusableRoadsMap::iterator it = unusableRoads.find(key);
	if (it != unusableRoads.end())
	{
		std::vector<cISC4NetworkOccupant *> &roads = (*it).second;
		std::vector<cISC4NetworkOccupant *>::iterator road = std::find(roads.begin(), roads.end(), occupant);
		if (road != roads.end())
		{
			roads.erase(road);
			occupant->Release();
			if (roads.empty())
				unusableRoads.erase(it);
		}
	}
}
#pragma code_seg()
