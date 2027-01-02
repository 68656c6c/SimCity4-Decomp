#include "cISC4NetworkOccupant.h"
#include "cSC4TrafficNetworkMap.h"

#pragma code_seg(".text$004B3580")
void cSC4TrafficNetworkMap::ClearUnusableRoadsMap()
{
	UnusableRoadsMap::iterator it;
	for (it = unusableRoads.begin(); it != unusableRoads.end(); ++it)
	{
		std::vector<cISC4NetworkOccupant *> &roads = (*it).second;
		for (std::vector<cISC4NetworkOccupant *>::iterator road = roads.begin(); road != roads.end(); ++road)
			(*road)->Release();
	}
	unusableRoads.clear();
}
#pragma code_seg()
