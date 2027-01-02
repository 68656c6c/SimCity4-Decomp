#include "cSC4Watercraft.h"

// GetBehavior() is declared with a pointer, but gives the number of the state.
#pragma code_seg(".text$00573340")
bool cSC4Watercraft::DoStateTick(float elapsed)
{
	switch (reinterpret_cast<int32_t>(GetBehavior())) {
	case 7:   // idle
		if ((adriftTime = elapsed + adriftTime) > 60000.0f)
			PushState(kStateFadeOut, 0, -1.0f, false, 0, 0, 0);
		else
			return cSC4Automaton::DoStateTick(elapsed);
		// falls through, as in the original
	case kStateRunAground:
	case kStateSinking:
		crashTime = elapsed + crashTime;   // DoCrashSequenceTick() adds it once more
		DoCrashSequenceTick(elapsed);
		break;
	case kStateRemove:
		Remove(true);
		return true;
	case kStateFadeOut:
		Remove(false);
		return true;
	case kStateQueueing:
		Ferry_DockRequests();
		break;
	case kStateDocking:
		if (!DoDockingTick(elapsed))
			PopState();
		break;
	case kStateFollowing:
		DoFollowingTick(elapsed);
		break;
	case kStateUndocking:
		if (!DoUndockingTick(elapsed))
			PopState();
		break;
	default:
		break;
	}
	return cSC4Automaton::DoStateTick(elapsed);
}
#pragma code_seg()
