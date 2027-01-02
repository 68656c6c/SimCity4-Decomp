#include <algorithm>
#include "cISC4Occupant.h"
#include "cSC4PollutionSimulator.h"

#pragma code_seg(".text$006E45F0")
// False when the occupant to remove is not in the list.
bool cSC4PollutionSimulator::AddOrRemoveOccupant(tOccupantList &occupants, cISC4Occupant *occupant, bool isAdded)
{
	if (isAdded)
	{
		occupant->AddRef();
		occupants.push_front(occupant);
		return true;
	}
	tOccupantList::iterator it = std::find(occupants.begin(), occupants.end(), occupant);
	if (it != occupants.end())
	{
		occupants.erase(it);
		occupant->Release();
		return true;
	}
	return false;
}
#pragma code_seg()
