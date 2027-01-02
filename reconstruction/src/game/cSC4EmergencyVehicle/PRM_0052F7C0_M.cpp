#include "cISndService.h"
#include "cSC4EmergencyVehicle.h"

extern cISndService *DAT_00b43cb8;
extern float DAT_00b21c84;   // seconds to fade in or out

#pragma code_seg(".text$0052F7C0")
bool cSC4EmergencyVehicle::HandleEnterState(tAutomataState *state)
{
	if (state)
	{
		switch (state->stateType)
		{
		case 0x10:
			cSC4Vehicle::HandleEnterState(state);
			dispatchState = cISC4DispatchManager::kDispatchEnRoute;
			SendCallbackMessage(7, GetDispatchState());
			ShowEmergencyLights(false);
			if (DAT_00b43cb8)
				DAT_00b43cb8->PostEvent(0x6a451908, reinterpret_cast<uint32_t>(this), 0, 0, 0);
			return true;
		case 0x34:
			ShowEmergencyLights(true);
			break;
		case kStateTeleport:
			SetOpacity(0, DAT_00b21c84);
		}
	}
	return cSC4Vehicle::HandleEnterState(state);
}
#pragma code_seg()
