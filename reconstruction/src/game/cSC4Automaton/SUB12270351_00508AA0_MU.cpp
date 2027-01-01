#include "cSC4Automaton.h"

#pragma code_seg(".text$00508AA0")
bool cSC4Automaton::DoStateTick(float elapsed)
{
	bool handled = false;
	if (!states.empty())
	{
		tAutomataState *state = states.back();
		if (state->timeLeft > 0.0f)
		{
			state->timeLeft -= elapsed;
			if (state->timeLeft < 0.0f)
			{
				PopState();
				if (states.empty())
					return true;
				state = states.back();
			}
		}
		if (state->controller)
			handled = state->controller->HandleStateTick(this, state->stateType, elapsed);
		if (!handled)
		{
			switch (state->stateType)
			{
			case 1:
				if (!GetMarkedForRemove())
					Remove(false);
				handled = true;
				break;
			case 7:
				handled = DoIdleTick(elapsed);
				break;
			case 11:
				handled = DoRandomWalkTick(elapsed);
				break;
			case 15:
				handled = DoPlopJumpTick(elapsed);
				break;
			case 16:
				handled = DoPlayerDriveTick(elapsed);
				break;
			case 20:
				handled = DoCollideTick(elapsed);
				break;
			case 18:
				handled = DoMagnetTick(elapsed);
				break;
			case 10:
				handled = DoScriptedTick(elapsed);
				break;
			case 19:
				handled = DoAttachAnimTick(elapsed);
				break;
			}
		}
	}
	return handled;
}
#pragma code_seg()
