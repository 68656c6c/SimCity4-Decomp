#include "cSC4AutomataManager.h"
#include "cISC4Automaton.h"

#pragma code_seg(".text$0050A740")
// Makes room for an automaton of this priority: removes one with a lower priority. False as well when there is no room left at all.
bool cSC4AutomataManager::AdjustCountForAutomaton(uint8_t priority)
{
	bool removed = false;
	if (automataCount >= softMaxAutomata)
		return false;
	if (priority > 0)
	{
		for (std::list<cISC4Automaton *>::iterator it = automata.begin(); it != automata.end(); ++it)
		{
			cISC4Automaton *automaton = *it;
			if (automaton->GetPriority() < priority)
			{
				automaton->Remove(false);
				removed = true;
				break;
			}
		}
	}
	return removed;
}
#pragma code_seg()
