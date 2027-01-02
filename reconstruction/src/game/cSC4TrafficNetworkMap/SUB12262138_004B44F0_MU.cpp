#include "cISC4NetworkOccupant.h"
#include "cISC4PathInfo.h"
#include "cSC4TrafficNetworkMap.h"

#pragma code_seg(".text$004B44F0")
// (re)reads the junction keys of the four sides of an occupant and keeps them when a side has some
void cSC4TrafficNetworkMap::AddTrainJunction(cISC4NetworkOccupant *occupant)
{
	if (!occupant)
		return;
	occupant->AddRef();
	cISC4PathInfo *pathInfo = occupant->GetPathInfo();
	if (!pathInfo)
	{
		occupant->Release();
		return;
	}
	{
		// block scope: the side counter and the insert result reuse this iterator's slot
		TrainJunctionMap::iterator it = trainJunctions.find(occupant);
		if (it != trainJunctions.end())
		{
			trainJunctions.erase(occupant);
			occupant->Release();
		}
	}
	{
		TrainJunctionArray junction;
		bool empty = true;
		for (uint8_t edge = 0; edge < 4; ++edge)
		{
			TrainJunctionSide *side = &junction.sides[edge];
			if (pathInfo->GetJunctionKeys(3, edge, side->pathKeys) || pathInfo->GetJunctionKeys(7, edge, side->pathKeys))
			{
				side->current = 0;
				empty = false;
			}
		}
		if (!empty)
		{
			if (trainJunctions.insert(TrainJunctionMap::value_type(occupant, junction)).second)
				occupant->AddRef();
		}
	}
	occupant->Release();
}
#pragma code_seg()
