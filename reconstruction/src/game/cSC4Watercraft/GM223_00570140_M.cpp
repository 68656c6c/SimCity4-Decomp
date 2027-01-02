#include "cSC4Watercraft.h"

#pragma code_seg(".text$00570140")
bool cSC4Watercraft::HandleExitState(const tAutomataState *state)
{
	if (state) {
		switch (state->stateType) {
		case 0x10:
			EnableActiveSound(true);
			EndTowing();
			break;
		case kStateQueueing:
			SetAutomataFlag(0x10000000, false);
			isQueueing = false;
			break;
		case kStateFollowing:
			SetAutomataFlag(0x10000000, false);
			if (towingBoat) {
				towingBoat->towedBoat = 0;
				towingBoat = 0;
			}
			break;
		case kStateDocking:
			isDocking = false;
			Ferry_SwitchActiveStation();
			break;
		}
	}
	return cSC4Automaton::HandleExitState(state);
}
#pragma code_seg()
