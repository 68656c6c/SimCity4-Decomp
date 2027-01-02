// flags: /G6
#include "cSC4EmergencyVehicle.h"

// An emergency vehicle on duty only collides with others on duty: always while the other one does not have flag 0x20,
// otherwise when this one has no route left and is near the end of its path.
#pragma code_seg(".text$005304B0")
bool cSC4EmergencyVehicle::ShouldCollide(cSC4Automaton *other)
{
	bool result = false;
	if (!CheckAutomataFlag(0x80))
		result = cSC4Vehicle::ShouldCollide(other);
	else if (other != this && other && other->CheckAutomataFlag(0x80))
	{
		if (!other->CheckAutomataFlag(0x20))
			result = true;
		else if (route.empty() && lookahead.size() < 3)
			result = true;
	}
	return result;
}
#pragma code_seg()
