#include "cISC4Occupant.h"
#include "cSC4PoliceSimulator.h"

#pragma code_seg(".text$006E1A00")
int32_t cSC4PoliceSimulator::GetStrikingStations(SC4OccupantList &list)
{
	if (!IsOnStrike())
		return 0;
	int32_t count = 0;
	for (SC4OccupantList::iterator it = stations.begin(), end = stations.end(); it != end; ++it)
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
