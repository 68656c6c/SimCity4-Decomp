// flags: game
#include "cISC4City.h"
#include "cSC4TrafficAutomaton.h"

extern cISC4City *DAT_00b43cec_0054E920;

#pragma code_seg(".text$0054E920")
bool cSC4TrafficAutomaton::StartTrip(cISC4NetworkOccupant *occupant, uint32_t key, bool keepPosition)
{
	bool started = false;
	cISC4PathInfo *paths = occupant->GetPathInfo();
	uint32_t newKey = key;
	cISC4TrafficNetworkMap *traffic = DAT_00b43cec_0054E920->GetTrafficNetwork();
	uint32_t travelType = (key >> 24) & 0xf;
	uint8_t entryEdge = (uint8_t)(key >> 8);
	if (paths)
	{
		const cISC4PathInfo::tPathPoints *points;
		if (keepPosition)
		{
			points = paths->GetPath(key, 0);
			if (!points)
				points = paths->GetBestPath(travelType, entryEdge, (uint8_t)key, GetPathPos(), &newKey, 0);
		}
		else
			points = paths->GetPath(newKey, 0);
		if (points && points->size() >= 2)
		{
			SetPath(occupant, newKey, points, keepPosition);
			*traffic->GetLaneTick(occupant, populateLayer, travelType, entryEdge, key) = 0;
			started = true;
		}
	}
	return started;
}
#pragma code_seg()
