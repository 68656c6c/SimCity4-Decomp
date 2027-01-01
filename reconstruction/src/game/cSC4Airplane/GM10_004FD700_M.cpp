#include "cSC4Airplane.h"

#pragma code_seg(".text$004FD700")
bool cSC4Airplane::HandleExitState(const tAutomataState *state)
{
	bool result = cSC4Aircraft::HandleExitState(state);
	if (state && state->stateType == 0x10)
	{
		LoadDriveParameters();
		takeOffPhase = 0;
		landingPhase = 0;
		turnPhase = 0;
		approachCorner = 0;
	}
	isDropping = false;
	return result;
}
#pragma code_seg()
