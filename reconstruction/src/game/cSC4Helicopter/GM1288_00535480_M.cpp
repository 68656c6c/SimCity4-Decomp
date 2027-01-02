#include "cSC4Helicopter.h"

extern int g88_a94498;   // 15
extern float g88_a94494;   // 2000

#pragma code_seg(".text$00535480")
bool cSC4Helicopter::HandleEnterState(tAutomataState *state)
{
	bool result = cSC4Aircraft::HandleEnterState(state);
	if (state && state->stateType == 0x10)
	{
		tAutomataStatePlayerDrive *drive = static_cast<tAutomataStatePlayerDrive *>(state);
		LoadPlayerDriveParameters(heliData->type);
		OnPlayerTakeOver();
		drive->field_0x30 = -100.0f;
		drive->field_0x34 = 100.0f;
		drive->field_0x128[7] = g88_a94498;
		drive->field_0x15c[7] = 0;
		drive->field_0x190[7] = g88_a94494;
	}
	return result;
}
#pragma code_seg()
