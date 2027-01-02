#include "cSC4TrafficAutomataManager.h"
#include "cSC4TrafficAutomaton.h"

#pragma code_seg(".text$0054D690")
bool cSC4TrafficAutomataManager::RemoveAutomaton(cISC4Automaton *automaton, bool now)
{
	bool result = cSC4AutomataManager::RemoveAutomaton(automaton, now);
	RecalculateLeaders(static_cast<cSC4TrafficAutomaton *>(automaton));
	return result;
}
#pragma code_seg()
