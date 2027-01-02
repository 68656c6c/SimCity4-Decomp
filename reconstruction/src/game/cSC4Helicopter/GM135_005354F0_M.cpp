#include "cSC4Helicopter.h"

#pragma code_seg(".text$005354F0")
bool cSC4Helicopter::HandleExitState(const tAutomataState *state)
{
	bool result = cSC4Aircraft::HandleExitState(state);
	if (state)
	{
		switch (state->stateType)
		{
		case 0x10:
			LoadDriveParameters(heliData->type);
			heliData->turnMass = heliData->type->mass;
			heliData->movement.mass = heliData->turnMass;
			break;
		case 0x35:
			SetDispatchState(2);
			break;
		}
	}
	return result;
}
#pragma code_seg()
