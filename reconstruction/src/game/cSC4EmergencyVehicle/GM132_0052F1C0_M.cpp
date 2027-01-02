#include "cSC4EmergencyVehicle.h"

#pragma code_seg(".text$0052F1C0")
bool cSC4EmergencyVehicle::HandleExitState(const tAutomataState *state)
{
	if (state)
	{
		switch (state->stateType)
		{
		case 0x10:
			ShowEmergencyLights(false);
			break;
		case 0x34:
			ShowEmergencyLights(false);
			break;
		}
	}
	return cSC4Vehicle::HandleExitState(state);
}
#pragma code_seg()
