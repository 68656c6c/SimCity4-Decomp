#include "cISC4NetworkOccupant.h"
#include "cSC4TrafficNetworkMap.h"

#pragma code_seg(".text$004B48B0")
// After loading: makes the pieces of road usable that were not usable before, finds the props of the intersections again and sets up the
// railway junctions. Then removes the networks that have one of the two flags 0x30 from the map.
bool cSC4TrafficNetworkMap::HandlePostCityInit()
{
	if (isLoaded)
	{
		for (UnusableRoadsMap::const_iterator it = unusableRoads.begin(); it != unusableRoads.end(); ++it)
		{
			for (std::vector<cISC4NetworkOccupant *>::const_iterator road = (*it).second.begin(); road != (*it).second.end(); ++road)
			{
				cISC4NetworkOccupant *occupant = *road;
				occupant->ClearNetworkFlag(0x4000);
				occupant->SetNetworkFlag(0x10000000);
				occupant->Release();
				HandleNetworkOccupantUsable(occupant, false);   // false: unusableRoads is cleared below
			}
		}
		unusableRoads.clear();
		IntersectionMap::iterator it;
		for (it = intersections.begin(); it != intersections.end(); ++it)
			InitIntersectionProps((*it).first, (*it).second);
		std::list<cISC4NetworkOccupant *> occupants;
		uint32_t count = cellCountZ * cellCountX;
		for (uint32_t i = 0; i < count; ++i)
		{
			for (TileInfo *tile = tiles[i]; tile; tile = tile->next)
			{
				if (tile->occupant)
				{
					AddTrainJunction(tile->occupant);
					cISC4NetworkOccupant *occupant = tile->occupant;
					if (occupant->HasAnyNetworkFlag(0x30))
					{
						occupants.push_back(occupant);
						occupant->AddRef();
					}
				}
			}
		}
		while (!occupants.empty())
		{
			cISC4NetworkOccupant *occupant = occupants.front();
			HandleRemoveNetworkOccupant(occupant);
			occupants.pop_front();
			occupant->Release();
		}
	}
	return true;
}
#pragma code_seg()
