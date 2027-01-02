#include "cSC4EmergencyVehicle.h"

#pragma code_seg(".text$0052F490")
bool cSC4EmergencyVehicle::DoStateTick(float elapsed)
{
	if (states.empty())
		return false;
	bool result = false;
	tAutomataState *state = GetState();
	if (state)
	{
		switch (state->stateType)
		{
		case kStateEnRoute:
			result = DoEnRouteTick(elapsed);
			break;
		case kStateRepathing:
			result = DoRepathingTick(elapsed);
			break;
		case kStateHandlingEvent:
			result = DoHandlingEventTick(elapsed);
			break;
		case kStateTeleport:
			result = DoTeleportTick(elapsed);
			break;
		default:
			result = cSC4Vehicle::DoStateTick(elapsed);
			if (!result)
				result = state != GetState();
		}
	}
	return result;
}
#pragma code_seg()
