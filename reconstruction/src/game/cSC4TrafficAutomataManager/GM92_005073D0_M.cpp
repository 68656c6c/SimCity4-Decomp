#include "cSC4AutomataManager.h"
#include "cSC4Automaton.h"

#pragma code_seg(".text$005073D0")
bool cSC4AutomataManager::AddAutomatonInternal(cISC4Automaton *automaton)
{
	cSC4Automaton *internal = static_cast<cSC4Automaton *>(automaton);
	if (internal && (static_cast<cISC4Automaton *>(internal)->AsOccupant()->GetFlags() & 4) && !(internal->occupantFlags & 1) && internal->PlaceInOccupantManager(true))
	{
		if (!(internal->occupantFlags & 2))
			internal->PlaceInRenderer(true);
		return true;
	}
	return false;
}
#pragma code_seg()
