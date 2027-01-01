#include <vector>
#include "cISC4AutomataManager.h"
#include "cSC4CitySituationManager.h"

extern cISC4AutomataManager *gVehicleManager_0052A1E0;   // 0x00B43D44

#pragma code_seg(".text$0052A1E0")
__forceinline bool IsIdle_0052A1E0(cISC4Automaton *automaton)
{
	if (automaton && automaton->CheckAutomataFlag(2) && !automaton->CheckAutomataFlag(1) && !automaton->CheckAutomataFlag(0x8000000)
		&& !automaton->CheckAutomataFlag(0x10000000))
	{
		int behavior = reinterpret_cast<int>(automaton->GetBehavior());
		return behavior != 0x34 && behavior != 0x14;
	}
	return false;
}

// Picks an automaton of the situation's group that is not in use by another situation.
cRZAutoRefCount<cISC4Automaton> cSC4CitySituationManager::FindAutomatonForSituation(cISC4CitySituationAdvice *situation)
{
	cRZAutoRefCount<cISC4Automaton> result;
	tAutomatonSet candidates(100);
	const std::vector<unsigned> *groups = situation->GetAutomataGroups();
	GetInstancesOfGroup(*groups, candidates);
	tAutomatonSet::iterator it;
	for (it = candidates.begin(); it != candidates.end(); ++it)
	{
		cISC4Automaton *automaton = *it;
		if (IsIdle_0052A1E0(automaton) && trackedAutomata.count(automaton) == 0)
		{
			result = automaton;
			break;
		}
	}
	gVehicleManager_0052A1E0->ReleaseAutomatonSet(reinterpret_cast<void *>(&candidates));
	return result;
}
#pragma code_seg()
