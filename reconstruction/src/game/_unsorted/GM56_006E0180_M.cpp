#include "cSC4FireProtectionSimulator.h"

#pragma code_seg(".text$006E0180")
int32_t cSC4FireProtectionSimulator::GetFireStations(SC4OccupantList &list)
{
	return CopyOccupants(list, stations);
}
#pragma code_seg()
