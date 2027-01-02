#include "cSC4ProtectionSimulator.h"

#pragma code_seg(".text$006F6A50")
bool cSC4ProtectionSimulator::GetStations(SC4OccupantList &list)
{
	return CopyOccupants(list, stations) > 0;
}
#pragma code_seg()
