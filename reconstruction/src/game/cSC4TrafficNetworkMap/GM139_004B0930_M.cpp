#include "cSC4TrafficNetworkMap.h"

#pragma code_seg(".text$004B0930")
uint32_t cSC4TrafficNetworkMap::GetTrainJunctionPath(cISC4NetworkOccupant *occupant, uint8_t edge) const
{
	uint32_t pathKey = 0;
	TrainJunctionMap::const_iterator it = trainJunctions.find(occupant);
	if (it != trainJunctions.end())
	{
		const TrainJunctionSide &side = (*it).second.sides[edge];
		if (!side.pathKeys.empty())
			pathKey = side.pathKeys[side.current];
	}
	return pathKey;
}
#pragma code_seg()
