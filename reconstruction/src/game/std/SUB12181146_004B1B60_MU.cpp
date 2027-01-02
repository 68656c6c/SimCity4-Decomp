#include "cSC4TrafficNetworkMap.h"

#pragma code_seg(".text$004B1B60")
int32_t cSC4TrafficNetworkMap::GetTrainJunctionKeys(cISC4NetworkOccupant *occupant, uint8_t edge, std::vector<uint32_t> &keys, uint16_t &current) const
{
	keys.clear();
	current = 0;
	TrainJunctionMap::const_iterator it = trainJunctions.find(occupant);
	if (it != trainJunctions.end())
	{
		const TrainJunctionSide &side = (*it).second.sides[edge];
		if (!side.pathKeys.empty())
		{
			keys = side.pathKeys;
			int count = keys.size();
			current = side.current;
			return count;
		}
	}
	return 0;
}
#pragma code_seg()
