#include "cSC4TrafficNetworkMap.h"

#pragma code_seg(".text$004B0990")
bool cSC4TrafficNetworkMap::ToggleTrainJunction(cISC4NetworkOccupant *occupant)
{
	bool isJunction = false;
	TrainJunctionMap::iterator it = trainJunctions.find(occupant);
	if (it != trainJunctions.end())
	{
		isJunction = true;
		for (uint8_t i = 0; i < 4; i++)
		{
			TrainJunctionSide &side = (*it).second.sides[i];
			if (!side.pathKeys.empty())
				side.current = (side.current + 1) % side.pathKeys.size();
		}
	}
	return isJunction;
}
#pragma code_seg()
