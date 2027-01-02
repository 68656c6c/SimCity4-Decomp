#include "cSC4TrafficAutomataManager.h"
#include "cSC4TrafficAutomaton.h"

#pragma code_seg(".text$0054FBC0")
// The automata that follow this one look for another leader.
void cSC4TrafficAutomataManager::RecalculateLeaders(cSC4TrafficAutomaton *automaton)
{
	for (std::list<cISC4Automaton *>::iterator it = automata.begin(); it != automata.end(); ++it)
	{
		cSC4TrafficAutomaton *follower = static_cast<cSC4TrafficAutomaton *>(*it);
		if (follower->leader == automaton)
			follower->leader = follower->FindLeader();
	}
}
#pragma code_seg()
