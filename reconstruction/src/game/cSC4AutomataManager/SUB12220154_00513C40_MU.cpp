#include <hash_map>
#include <list>
#include "cISC4Automaton.h"
#include "cISC4Occupant.h"
#include "cSC4AutomataManager.h"
typedef std::hash_map<uint32_t, cSC4AutomataManager::tAutomatonSet> AutomatonGroupMap_00513C40;
#pragma code_seg(".text$00513C40")
bool cSC4AutomataManager::TrackAutomataGroupInstances(uint32_t group, bool track)
{
	bool result = true;
	if (CanCreateGroup(group))
	{
		if (track)
		{
			AutomatonGroupMap_00513C40::iterator found = trackedGroups.find(group);
			if (found == trackedGroups.end())
			{
				std::pair<AutomatonGroupMap_00513C40::iterator, bool> inserted = trackedGroups.insert(AutomatonGroupMap_00513C40::value_type(group, tAutomatonSet()));
				result = inserted.second;
				if (result)
				{
				found = inserted.first;
				tAutomatonSet &instances = found->second;
				for (std::list<cISC4Automaton *>::iterator it = automata.begin(); it != automata.end(); ++it)
				{
					cISC4Automaton *automaton = *it;
					if (automaton->AsOccupant()->IsOccupantGroup(group))
					{
						instances.insert(automaton);
						automaton->AddRef();
					}
				}
				}
			}
		}
		else
		{
			AutomatonGroupMap_00513C40::iterator found = trackedGroups.find(group);
			if (found != trackedGroups.end())
			{
				ReleaseAutomatonSet(&found->second);
				trackedGroups.erase(found);
			}
		}
	}
	return result;
}
#pragma code_seg()
