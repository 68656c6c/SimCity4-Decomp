#include <vector>
#include <list>
#include "cISC4Advice.h"
#include "cISC4AutomataManager.h"
#include "cSC4CitySituationManager.h"


#pragma code_seg(".text$0052AB00")
bool cSC4CitySituationManager::InitiateSituationByAutomataGroup(uint32_t automataGroup, bool forOccupant, bool createAutomaton)
{
	bool result = false;
	std::vector<uint32_t> groups;
	groups.push_back(automataGroup);
	cISC4CitySituationAdvice *situation = 0;
	for (std::list<tSituationTrack>::reverse_iterator it = situations.rbegin(), last = situations.rend(); it != last; ++it)
	{
		tSituationTrack &entry = *it;
		if (entry.situation && entry.situation->IsGroupRelevant(groups))
		{
			situation = entry.situation;
			break;
		}
	}
	if (situation)
		result = InitiateSituationByGuid(situation->AsAdvice()->GetGUID(), forOccupant, automataGroup);
	else if (createAutomaton)
	{
		cRZAutoRefCount<cISC4Automaton> automaton;
		tAutomatonSet automata(100);
		if (GetInstancesOfGroup(groups, automata))
		{
			tAutomatonSet::iterator it;
			for (it = automata.begin(); it != automata.end(); ++it)
			{
				cISC4Automaton *candidate = *it;
				if (candidate && CanPlayerDrive(candidate))
				{
					automaton = candidate;
					break;
				}
			}
			automataManagers[0]->ReleaseAutomatonSet(reinterpret_cast<void *>(&automata));
		}
		if (!automaton)
			automaton = CreateAutomatonForPlayerDrive(groups);
		if (automaton)
		{
			StartJoyride(automaton, true, 0);
			result = true;
		}
	}
	return result;
}
#pragma code_seg()
