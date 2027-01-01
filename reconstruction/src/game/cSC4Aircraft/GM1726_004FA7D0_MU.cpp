#include "cSC4Aircraft.h"

#pragma code_seg(".text$004FA7D0")
bool cSC4Aircraft::HandleEnterState(tAutomataState *state)
{
	isPlayerDriven = (state && state->stateType == 0x10) || FindState(0x10);
	if (isPlayerDriven)
	{
		tAutomataStatePlayerDrive *drive = static_cast<tAutomataStatePlayerDrive *>(GetState());
		if (drive)
		{
			drive->field_0x128[7] = 15;
			drive->field_0x190[7] = 2000.0f;
		}
	}
	return cSC4Automaton::HandleEnterState(state);
}
#pragma code_seg()
