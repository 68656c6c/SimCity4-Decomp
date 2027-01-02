#include <algorithm>
#include "cSC4AutomataManager.h"
#include "cSC4Automaton.h"

class cSC4ViewInputControlAutomataDebug_0050C990
{
public:
	void AutomatonRemoved(cSC4Automaton *automaton);   // 0x00562D90
};
extern cSC4ViewInputControlAutomataDebug_0050C990 *DAT_00b21b98;   // cSC4AutomataManager::spDebugView
extern cISC4Automaton *DAT_00b21b8c;   // cSC4AutomataManager::spCamFollow
extern float DAT_00b21c84;

#pragma code_seg(".text$0050C990")
// Takes the automaton out of all lists (now), or only makes it fade out and marks it.
bool cSC4AutomataManager::RemoveAutomaton(cISC4Automaton *automaton, bool now)
{
	cSC4Automaton *ownAutomaton = static_cast<cSC4Automaton *>(automaton);
	if (automaton)
	{
		if (now)
		{
			ownAutomaton->SendCallbackMessage(3, 0);
			ownAutomaton->SetMarkedForRemove(true);
			if (DAT_00b21b98)
				DAT_00b21b98->AutomatonRemoved(ownAutomaton);
			for (std::hash_map<uint32_t, tAutomatonSet>::const_iterator it = trackedGroups.begin(); it != trackedGroups.end(); ++it)
			{
				if (automaton->AsOccupant()->IsOccupantGroup((*it).first))
				{
					tAutomatonSet &automatonSet = const_cast<tAutomatonSet &>((*it).second);
					if (automatonSet.count(automaton) > 0)
					{
						automatonSet.erase(automaton);
						automaton->Release();
					}
				}
			}
			std::list<cISC4Automaton *>::iterator place = std::find(automata.begin(), automata.end(), automaton);
			if (place != automata.end())
			{
				automata.erase(place);
				automataCount--;
			}
			if (automaton == DAT_00b21b8c)
				SetCameraFollow(0);
			RemoveAutomatonInternal(automaton);
			automaton->Shutdown();
			automaton->Release();
			return true;
		}
		ownAutomaton->SendCallbackMessage(2, 0);
		ownAutomaton->SetMarkedForRemove(true);
		automaton->SetOpacity(0.0f, DAT_00b21c84);
		ownAutomaton->effects.vfn_0x1c(1);
		ownAutomaton->effects.SetModel(0);
	}
	return true;
}
#pragma code_seg()
