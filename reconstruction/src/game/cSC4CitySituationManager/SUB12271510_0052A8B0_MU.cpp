#include <vector>
#include "cISC4Advisor.h"
#include "cISC4AdvisorSystem.h"
#include "cISC4AutomataManager.h"
#include "cSC4CitySituationManager.h"

extern cISC4AdvisorSystem *gAdvisorSystem_0052A8B0;              // 0x00B43D34


#pragma code_seg(".text$0052A8B0")
bool cSC4CitySituationManager::InitiateSituationByGuid(uint32_t guid, bool forOccupant, uint32_t automataGroup)
{
	cRZAutoRefCount<cISC4CitySituationAdvice> situation;
	bool result = false;
	cISC4Advisor *advisor = gAdvisorSystem_0052A8B0->GetAdvisor(0x1d);
	if (advisor)
	{
		cIGZUnknown *advice = advisor->GetAdviceByGUID(guid);
		if (advice && advice->QueryInterface(0x6beb1e8a, situation.AsPPVoid()))
		{
			std::vector<uint32_t> groups;
			if (automataGroup == 0)
				groups = *situation->GetAutomataGroups();
			else
				groups.push_back(automataGroup);
			tAutomatonSet automata(100);
			if (GetInstancesOfGroup(groups, automata))
			{
				tAutomatonSet::iterator it;
				for (it = automata.begin(); it != automata.end(); ++it)
				{
					cISC4Automaton *automaton = *it;
					if (CanPlayerDrive(automaton))
					{
						if (forOccupant)
						{
							if (InitiateSituationForOccupant(automaton->AsOccupant(), situation))
							{
								result = true;
								break;
							}
						}
						else if (InitiateSituation(situation, automaton, false))
						{
							ActivateSituation();
							result = true;
							break;
						}
					}
				}
				automataManagers[0]->ReleaseAutomatonSet(reinterpret_cast<void *>(&automata));
			}
			if (!result)
			{
				cRZAutoRefCount<cISC4Automaton> automaton(CreateAutomatonForPlayerDrive(groups));
				if (automaton)
				{
					if (forOccupant)
						result = InitiateSituationForOccupant(automaton->AsOccupant(), situation);
					else if (InitiateSituation(situation, automaton, false))
					{
						result = true;
						ActivateSituation();
					}
					if (!result)
						automaton->Remove(false);
				}
				else
					InitiateSituation(situation, 0, true);
			}
		}
	}
	return result;
}
#pragma code_seg()
