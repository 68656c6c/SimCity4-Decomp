#include "cSC4TrafficAutomataManager.h"
#include "cSC4TrafficAutomaton.h"

#pragma code_seg(".text$0054D6C0")
int32_t cSC4TrafficAutomataManager::GetDefaultPathType(cSC4TrafficAutomaton *automaton) const
{
	if (automaton->IsTrain())
	{
		if (automaton->IsOccupantGroup(0x422f) || automaton->IsOccupantGroup(0x422e))
			return 7;
		if (automaton->IsOccupantGroup(0x422d) || automaton->IsOccupantGroup(0x422c))
			return 6;
		if (automaton->IsOccupantGroup(0x4208) || automaton->IsOccupantGroup(0x4217))
			return 4;
		return 3;
	}
	return defaultPathType;
}
#pragma code_seg()
