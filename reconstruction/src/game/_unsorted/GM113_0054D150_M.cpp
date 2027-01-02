#include "cSC4TrafficAutomataManager.h"
#include "cISC4Automaton.h"
#include "cISC4Occupant.h"

#pragma code_seg(".text$0054D150")
bool cSC4TrafficAutomataManager::IsTrafficAutomaton(cISC4Automaton *automaton) const
{
	// the types of the vehicles and the pedestrians
	return automaton && (automaton->AsOccupant()->GetType() == 0xc7cc75f1 || automaton->AsOccupant()->GetType() == 0x496e5783);
}
#pragma code_seg()
