#include "cSC4CitySituationManager.h"
#pragma code_seg(".text$0052C020")
void cSC4CitySituationManager::HandleAutomatonDisabled(cISC4Automaton *automaton)
{
	if (automaton)
		automaton->SetAutomataFlag(0x10000000, true);
	if (activeSituation)
	{
		int newStatus = currentStatus;
		if (automaton == activeAutomaton)
			newStatus = 2;
		else if (automaton->AsOccupant() == target)
		{
			switch (activeSituation->GetSuccessCondition())
			{
			case 1:
				if (!ChooseNextTarget())
					newStatus = 1;
				break;
			case 3:   // (its own copy of the body was found by trying: with shared labels one load moves)
				if (!ChooseNextTarget())
					newStatus = 1;
				break;
			default:
				newStatus = 2;
				break;
			}
		}
		HandleStatusChanged(newStatus);
	}
	if (trackedAutomata.count(automaton))
		HandleRemoveAutomaton(automaton);
}
#pragma code_seg()
