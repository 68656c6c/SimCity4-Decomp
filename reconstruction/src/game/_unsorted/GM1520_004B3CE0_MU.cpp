#include "cISC4NetworkOccupant.h"
#include "cSC4TrafficNetworkMap.h"

#pragma code_seg(".text$004B3CE0")
void cSC4TrafficNetworkMap::ClearTrainJunctionMap()
{
	TrainJunctionMap::iterator it;
	for (it = trainJunctions.begin(); it != trainJunctions.end(); ++it)
	{
		cISC4NetworkOccupant *occupant = (*it).first;
		if (occupant)
			occupant->Release();
	}
	trainJunctions.clear();
}
#pragma code_seg()
