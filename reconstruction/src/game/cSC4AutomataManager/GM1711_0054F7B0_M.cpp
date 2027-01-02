#include "cSC4TrafficAutomataManager.h"
#include "cSC4TrafficAutomaton.h"

#pragma code_seg(".text$0054F7B0")
// After a city was loaded: finds the paths and the leaders of the automata again.
void cSC4TrafficAutomataManager::HandlePostCityInit()
{
	cSC4AutomataManager::HandlePostCityInit();
	if (isLoaded)
	{
		for (std::list<cISC4Automaton *>::iterator it = automata.begin(); it != automata.end(); ++it)
		{
			cSC4TrafficAutomaton *automaton = static_cast<cSC4TrafficAutomaton *>(*it);
			if (automaton->networkOccupant)
			{
				automaton->pathInfo = automaton->networkOccupant->GetPathInfo();
				if (automaton->pathInfo)
					automaton->path = automaton->pathInfo->GetPath(automaton->pathKey, 0);
			}
			if (automaton->GetDetectCollisions())
				automaton->leader = automaton->FindLeader();
		}
	}
}
#pragma code_seg()
