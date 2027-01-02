#include "cSC4AutomataManager.h"
#include "cSC4Automaton.h"

#pragma code_seg(".text$00507430")
bool cSC4AutomataManager::RemoveAutomatonInternal(cISC4Automaton *automaton)
{
	cSC4Automaton *internal = static_cast<cSC4Automaton *>(automaton);
	if (internal)
	{
		if (internal->occupantFlags & 2)
			internal->PlaceInRenderer(false);
		if (internal->occupantFlags & 1)
			internal->PlaceInOccupantManager(false);
	}
	return true;
}
#pragma code_seg()
