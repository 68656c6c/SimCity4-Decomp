#include "cSC4Vehicle.h"

struct Sub55_0055B6D0 { float *FUN_0046b4a0(); };   // gives the tAutomataPlayerDriveParams of the parent group
struct Obj55_0055B6D0 { char pad_0x00[0xc]; Sub55_0055B6D0 *parent; char pad_0x10[0x54]; tAutomataPlayerDriveParams *params; };   // cSC4OccupantGroupTemplate

#pragma code_seg(".text$0055B6D0")
bool cSC4Vehicle::HandleEnterState(tAutomataState *state)
{
	if (state->stateType == 0x10)
	{
		tAutomataStatePlayerDrive *drive = static_cast<tAutomataStatePlayerDrive *>(state);
		drive->field_0x30 = 0.0f;
		// GetAutomataGroup() gives a pointer, its declared result type is wrong
		Obj55_0055B6D0 *group = reinterpret_cast<Obj55_0055B6D0 *>(GetAutomataGroup());
		if (group != 0)
		{
			tAutomataPlayerDriveParams *params;
			if (group->params != 0)
				params = group->params;
			else
			{
				if (group->parent == 0)
					goto fail;
				else
					params = reinterpret_cast<tAutomataPlayerDriveParams *>(group->parent->FUN_0046b4a0());
			}
			if (params != 0)
				drive->field_0x34 = params->maxSpeed;
			else
			{
			fail:
				drive->field_0x34 = 1.0f;
			}
		}
	}
	return cSC4TrafficAutomaton::HandleEnterState(state);
}
#pragma code_seg()
