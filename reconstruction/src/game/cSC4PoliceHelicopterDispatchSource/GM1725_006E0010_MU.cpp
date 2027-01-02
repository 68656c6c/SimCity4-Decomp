#include "cSC4FirePlaneDispatchSource.h"

#pragma code_seg(".text$006E0010")
bool cSC4FirePlaneDispatchSource::GetStations(SC4OccupantList &list)
{
	return CopyOccupants(list, stations) > 0;
}
#pragma code_seg()
