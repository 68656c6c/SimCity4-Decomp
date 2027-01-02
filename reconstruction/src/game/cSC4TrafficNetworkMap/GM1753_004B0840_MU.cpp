#include <algorithm>
#include "cSC4TrafficAutomaton.h"
#include "cSC4TrafficNetworkMap.h"

#pragma code_seg(".text$004B0840")
void cSC4TrafficNetworkMap::UnmarkTrainInCell(cSC4TrafficAutomaton *train, int32_t x, int32_t z)
{
	TileInfo *tile = SafeGetTileInfoAtCell(x, z);
	if (!tile)
		return;
	IntersectionMap::iterator it;
	do
	{
		it = intersections.find(tile->occupant);
		if (it != intersections.end())
		{
			IntersectionArray &intersection = (*it).second;
			std::list<cSC4TrafficAutomaton *> &trains = intersection.trains;
			std::list<cSC4TrafficAutomaton *>::iterator found = std::find(trains.begin(), trains.end(), train);
			if (found != trains.end())
			{
				trains.erase(found);
				train->Release();
			}
			if (intersection.trains.empty())
			{
				for (int i = 0; i < 4; i++)
				{
					if (!intersection.sides[i].isOpen)
						intersection.needsPropUpdate = true;
					intersection.sides[i].isOpen = true;
				}
				if (intersection.needsPropUpdate)
					UpdateIntersectionProps((*it).first, intersection, false);
			}
		}
		tile = tile->next;
	} while (tile);
}
#pragma code_seg()
