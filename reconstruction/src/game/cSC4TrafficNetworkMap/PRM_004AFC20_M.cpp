#include "cISC4NetworkOccupant.h"
#include "cSC4TrafficNetworkMap.h"

#pragma code_seg(".text$004AFC20")
void cSC4TrafficNetworkMap::InitializeIntersection(cISC4NetworkOccupant *occupant, IntersectionMap::iterator it)
{
	cISC4NetworkOccupant *neighbors[4] = {0, 0, 0, 0};
	IntersectionArray &intersection = (*it).second;
	if (occupant->GetPathInfo())
	{
		intersection.field_0x50 = false;
		intersection.needsPropUpdate = true;
		for (uint8_t i = 0; i < 4; ++i)
		{
			neighbors[i] = 0;
			TileInfo *tile = GetTileInfoAtNeighborEdge(occupant, i, false, 0);
			if (tile)
				neighbors[i] = tile->occupant;
			InitializeIntersectionEdge(occupant, neighbors[i], intersection, intersection.sides[i], i);
		}
		UpdateIntersectionProps(occupant, intersection, true);
		intersectionsChanged = true;
	}
}
#pragma code_seg()
