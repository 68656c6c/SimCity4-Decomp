#include "cSC4TrafficNetworkMap.h"

#pragma code_seg(".text$004AE190")
cISC4NetworkOccupant *cSC4TrafficNetworkMap::FindNetworkOccupant(const float *position, uint32_t networkFlags, bool searchAll) const
{
	return FindNetworkOccupant(static_cast<int32_t>(position[0] * 0.0625f), static_cast<int32_t>(position[2] * 0.0625f), networkFlags, searchAll);
}
#pragma code_seg()
