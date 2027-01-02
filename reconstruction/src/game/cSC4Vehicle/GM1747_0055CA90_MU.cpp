#include "cSC4Vehicle.h"

#pragma code_seg(".text$0055CA90")
bool cSC4Vehicle::DoStateTick(float elapsed)
{
	bool result = cSC4TrafficAutomaton::DoStateTick(elapsed);
	if (!states.empty() && !result)
	{
		switch (states.back()->stateType)
		{
		case 0xe: return DoPlummetTick(elapsed);
		case 0x15: return DoPullOverTick(elapsed);
		}
	}
	return result;
}
#pragma code_seg()
