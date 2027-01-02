#include <algorithm>
#include "cSC4TrafficAutomaton.h"
#include "cSC4TrafficNetworkMap.h"

#pragma code_seg(".text$004B19F0")
void cSC4TrafficNetworkMap::MarkTrainInCell(cSC4TrafficAutomaton *train, int32_t x, int32_t z)
{
	IntersectionMap::iterator it;
	for (TileInfo *tile = SafeGetTileInfoAtCell(x, z); tile; tile = tile->next)
	{
		it = intersections.find(tile->occupant);
		if (it != intersections.end())
		{
			IntersectionArray &intersection = (*it).second;
			if (std::find(intersection.trains.begin(), intersection.trains.end(), train) == intersection.trains.end())
			{
				bool isFirst;
				if (reinterpret_cast<int32_t>(train->GetBehavior()) == 0x10)   // its declared result type is wrong: it is the number of the state; 0x10: the player drives
				{
					intersection.trains.push_front(train);
					isFirst = true;
				}
				else
				{
					intersection.trains.push_back(train);
					isFirst = intersection.trains.size() == 1;
				}
				train->AddRef();
				if (isFirst)
				{
					for (int side = 0; side < 4; side++)
					{
						if (intersection.sides[side].isOpen)
							intersection.needsPropUpdate = true;
						intersection.sides[side].isOpen = false;
					}
					if (intersection.needsPropUpdate)
						UpdateIntersectionProps((*it).first, intersection, false);
				}
			}
		}
	}
}
#pragma code_seg()
