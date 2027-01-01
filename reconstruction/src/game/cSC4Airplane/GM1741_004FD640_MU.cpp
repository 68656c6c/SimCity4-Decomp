#include "cISC4AEMSEvents.h"
#include "cSC4Airplane.h"

cISC4AEMSEvents *FUN_00602640_004FD640(); // 0x602640
extern float g_a94498_4FD, g_a94494_4FD_004FD640;
#pragma code_seg(".text$004FD640")
bool cSC4Airplane::HandleEnterState(tAutomataState *state)
{
	bool result = cSC4Aircraft::HandleEnterState(state);
	if (state && state->stateType == 0x10)
	{
		tAutomataStatePlayerDrive *drive = static_cast<tAutomataStatePlayerDrive *>(state);
		LoadPlayerDriveParameters();
		drive->field_0x30 = 0.0f;
		drive->field_0x34 = 1.0f;
		drive->field_0x128[7] = reinterpret_cast<const int32_t &>(g_a94498_4FD);   // 15
		drive->field_0x15c[7] = 0;
		drive->field_0x190[7] = g_a94494_4FD_004FD640;   // 2000
		if (airplaneState)
			FUN_00602640_004FD640()->StartSound(8);
	}
	else
	{
		takeOffPhase = 0;
		landingPhase = 0;
		turnPhase = 0;
		approachCorner = 0;
	}
	if (state && state->stateType == 0x39)
		fireLocation = destination;
	isDropping = false;
	return result;
}
#pragma code_seg()
