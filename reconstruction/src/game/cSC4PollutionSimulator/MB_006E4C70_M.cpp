#include "cISC4Occupant.h"
#include "cSC4PollutionSimulator.h"

#pragma code_seg(".text$006E4C70")
// Adds the incinerators, waste to energy buildings and recycling centers to the list, each with a reference.
void cSC4PollutionSimulator::GetGarbageBuildings(tOccupantList &buildings)
{
	tOccupantList::iterator it, end;
	end = incinerators.end();
	for (it = incinerators.begin(); it != end; ++it)
	{
		(*it)->AddRef();
		buildings.push_back(*it);
	}
	end = wasteToEnergyBuildings.end();
	for (it = wasteToEnergyBuildings.begin(); it != end; ++it)
	{
		(*it)->AddRef();
		buildings.push_back(*it);
	}
	end = recyclingCenters.end();
	for (it = recyclingCenters.begin(); it != end; ++it)
	{
		(*it)->AddRef();
		buildings.push_back(*it);
	}
}
#pragma code_seg()
