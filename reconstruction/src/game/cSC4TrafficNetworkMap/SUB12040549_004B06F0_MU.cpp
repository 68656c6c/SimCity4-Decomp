#include "cISC4NetworkOccupant.h"
#include "cSC4TrafficNetworkMap.h"

// What holds the automaton up: a train at a crossing that is not the automaton itself, or a light that is not green.
__forceinline void CheckSide_004B06F0(cISC4TrafficNetworkMap::IntersectionInfo &side, cISC4TrafficNetworkMap::IntersectionArray &intersection, cSC4TrafficAutomaton *automaton, int32_t &result)
{
	if (side.type == 3)
	{
		if (intersection.trains.empty())
			result = 0;
		else
			result = automaton == intersection.trains.front() ? 0 : 3;
	}
	else if (!side.isOpen)
		result = side.type;
}

#pragma code_seg(".text$004B06F0")
int32_t cSC4TrafficNetworkMap::CheckIntersection(cISC4NetworkOccupant *occupant, cSC4TrafficAutomaton *automaton, uint32_t pathKey, float &timeInState)
{
	int32_t result = 0;
	timeInState = 3.402823466e+38F;
	if (occupant)
	{
		int32_t x, z;
		occupant->GetOccupiedCell(reinterpret_cast<uint32_t &>(x), reinterpret_cast<uint32_t &>(z));
		if (visibleCells.Contains(x, z))
		{
			uint8_t exitEdge = static_cast<uint8_t>(pathKey);
			if (exitEdge >= 4)
				return 0;
			TileInfo *tile = GetTileInfoAtNeighborEdge(occupant, exitEdge, false, 0);
			if (tile)
			{
				cISC4NetworkOccupant *neighbor = tile->occupant;
				IntersectionMap::iterator it = intersections.find(neighbor);
				if (it != intersections.end())
				{
					IntersectionArray &intersection = (*it).second;
					IntersectionInfo &side = intersection.sides[(uint8_t)((exitEdge + 2) % 4)];
					int32_t type = side.type;
					if (type)
					{
						CheckSide_004B06F0(side, intersection, automaton, result);
						if (type == 2)
						{
							if (!side.isOpen)
							{
								timeInState = side.closedTime - side.timeLeft;
								return result;
							}
							timeInState = side.openTime - side.timeLeft;
						}
					}
				}
			}
		}
	}
	return result;
}
#pragma code_seg()
