#include "cSC4PoliceSimulator.h"

#pragma code_seg(".text$006E2570")
void cSC4PoliceSimulator::CheckForStrikeStartOrEnd()
{
	SC4OccupantList::iterator end = stations.end();
	bool isChanged = false;
	int32_t strikingStations = 0;
	for (SC4OccupantList::iterator it = stations.begin(); it != end; ++it)
	{
		cISC4Occupant *station = *it;
		if (UpdateStrikingState(station))
			isChanged = true;
		if (IsStationOnStrike(station))
		{
			strikingStations++;
			if (isChanged)
				BeginStrike(station);
		}
	}
	if (isChanged)
	{
		if (strikingStations == 0 && IsOnStrike())
			EndStrike();
		UpdateUnadjustedProtectionGrid();
	}
}
#pragma code_seg()
