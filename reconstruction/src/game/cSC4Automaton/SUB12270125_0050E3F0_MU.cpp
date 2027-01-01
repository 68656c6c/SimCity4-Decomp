#include "cSC4Automaton.h"
extern "C" void *memset(void *, int, unsigned int);
#pragma intrinsic(memset)
#pragma code_seg(".text$0050E3F0")
bool cSC4Automaton::HandleExitState(const tAutomataState *state)
{
	if (state)
	{
	switch (state->stateType)
	{
	case 0x14:
		const_cast<tAutomataState *>(state)->Shutdown(this);
		break;
	case 0x13:
	{
		tAutomataStateAttachAnim *attached = static_cast<tAutomataStateAttachAnim *>(const_cast<tAutomataState *>(state));
		if (attached->model)
		{
			RemoveModelInstance(attached->model);
			attached->model = 0;
		}
		break;
	}
	case 0x10:
	{
		tAutomataStatePlayerDrive *drive = static_cast<tAutomataStatePlayerDrive *>(const_cast<tAutomataState *>(state));
		for (int i = 0; i < 13; i++)
			drive->keepEffect[i] = false;
		StopKeyEffects();
		drive->Shutdown(this);
		break;
	}
	}
	if (state->sound)
		StopSFX(state->sound);
	automataFlags = (automataFlags & 0x600c001) | state->savedFlags;
	SendCallbackMessage(0xd, state->stateType);
	if (state->controller)
		return state->controller->HandleExitState(this, state->stateType);
	return true;
	}
	return false;
}
#pragma code_seg()
