#include "cSC4TrafficAutomataManager.h"

#pragma code_seg(".text$005516C0")
bool cSC4TrafficAutomataManager::HandleRemoveOccupant(cISC4Occupant *occupant)
{
	if (occupant)
	{
		std::vector<tResponseAutomataInfo>::iterator it = responseAutomata.begin();
		while (it != responseAutomata.end())
		{
			if (it->occupant == occupant)
			{
				it->occupant->Release();
				responseAutomata.erase(it);
			}
			else
				++it;
		}
	}
	return cSC4AutomataManager::HandleRemoveOccupant(occupant);
}
#pragma code_seg()
