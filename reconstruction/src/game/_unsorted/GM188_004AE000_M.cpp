#include "cISC4NetworkOccupant.h"
#include "cISC4PathInfo.h"
#include "cSC4TrafficNetworkMap.h"

#pragma code_seg(".text$004AE000")
bool cSC4TrafficNetworkMap::IsIntersection(cISC4NetworkOccupant *occupant)
{
	bool isIntersection = false;
	if (occupant)
	{
		cISC4PathInfo *pathInfo = occupant->GetPathInfo();
		if (pathInfo)
			isIntersection = pathInfo->IsIntersection(0);
	}
	return isIntersection;
}
#pragma code_seg()
