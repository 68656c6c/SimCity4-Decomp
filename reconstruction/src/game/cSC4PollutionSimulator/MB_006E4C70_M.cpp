#include <list>
#include "cGZAllocatorServiceSTLAllocator.h"
#include "cISC4Occupant.h"
#include "cSC4PollutionSimulator.h"

// The list of the headers with the allocator of the game written out: the original expands its calls here.
typedef std::list<cISC4Occupant *, cGZAllocatorServiceSTLAllocator<cISC4Occupant *> > tInlineList_006E4C70;

#pragma code_seg(".text$006E4C70")
// Adds the incinerators, waste to energy buildings and recycling centers to the list, each with a reference.
void cSC4PollutionSimulator::GetGarbageBuildings(std::list<cISC4Occupant *> &buildings)
{
	tInlineList_006E4C70 &list = reinterpret_cast<tInlineList_006E4C70 &>(buildings);
	tOccupantList::iterator it, end;
	end = incinerators.end();
	for (it = incinerators.begin(); it != end; ++it)
	{
		(*it)->AddRef();
		list.push_back(*it);
	}
	end = wasteToEnergyBuildings.end();
	for (it = wasteToEnergyBuildings.begin(); it != end; ++it)
	{
		(*it)->AddRef();
		list.push_back(*it);
	}
	end = recyclingCenters.end();
	for (it = recyclingCenters.begin(); it != end; ++it)
	{
		(*it)->AddRef();
		list.push_back(*it);
	}
}
#pragma code_seg()
