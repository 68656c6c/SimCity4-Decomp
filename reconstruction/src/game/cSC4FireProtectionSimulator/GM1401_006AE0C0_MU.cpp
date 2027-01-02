#include "cSC4FireProtectionSimulator.h"

#pragma code_seg(".text$006AE0C0")
void cSC4FireProtectionSimulator::DoMonthlySimulation()
{
	cSC4ProtectionSimulator::DoMonthlySimulation();
	bool isChanged = false;
	int32_t strikingStations = 0;
	SC4OccupantList::iterator end = stations.end();
	for (SC4OccupantList::iterator it = stations.begin(); it != end; ++it)
	{
		cISC4Occupant *station = *it;
		if (UpdateStrikingState(station))
			isChanged = true;
		if (IsStationOnStrike(station) && (++strikingStations, isChanged))
			BeginStrike(station);
	}
	if (isChanged)
	{
		if (strikingStations == 0 && IsOnStrike())
			EndStrike();
		UpdateUnadjustedProtectionGrid();
	}
}
#pragma code_seg()
