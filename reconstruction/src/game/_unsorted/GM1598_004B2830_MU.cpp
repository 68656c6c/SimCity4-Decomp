#include "cISC4City.h"
#include "cSC4TrafficNetworkMap.h"

extern cISC4City *DAT_00b43cec;

#pragma code_seg(".text$004B2830")
void cSC4TrafficNetworkMap::UpdateIntersectionMap()
{
	DAT_00b43cec->GetPropManager();   // not used
	IntersectionMap::iterator it;
	for (it = intersections.begin(); it != intersections.end(); ++it)
		InitIntersectionProps((*it).first, (*it).second);
}
#pragma code_seg()
