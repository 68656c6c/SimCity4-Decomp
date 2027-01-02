#include "cISC4Occupant.h"
#include "cSC4FireProtectionSimulator.h"

#pragma code_seg(".text$006AE170")
int32_t cSC4FireProtectionSimulator::GetStrikingStations(SC4OccupantList &list)
{
	int32_t count = 0;
	SC4OccupantList::iterator end = stations.end();
	for (SC4OccupantList::iterator it = stations.begin(); it != end; ++it)
	{
		cISC4Occupant *station = *it;
		if (IsStationOnStrike(station))
		{
			station->AddRef();
			list.push_back(station);
			count++;
		}
	}
	return count;
}
#pragma code_seg()
