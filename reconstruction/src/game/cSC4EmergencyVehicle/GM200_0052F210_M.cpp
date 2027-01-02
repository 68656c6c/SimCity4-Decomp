#include "cSC4EmergencyVehicle.h"

extern float DAT_00b21cb4;   // seconds to wait before it looks for another route

#pragma code_seg(".text$0052F210")
void cSC4EmergencyVehicle::HandleReachedRouteDestination()
{
	if (!CheckAutomataFlag(0x80))
	{
		cSC4Vehicle::HandleReachedRouteDestination();
		return;
	}
	switch (dispatchState)
	{
	case cISC4DispatchManager::kDispatchRouteBlocked:
		return;
	case cISC4DispatchManager::kDispatchEnRoute:
		break;
	default:
		cSC4Vehicle::HandleReachedRouteDestination();
		return;
	}
	SendCallbackMessage(5, 0);
	if (CloseEnoughToDispatchDestination())
	{
		SetAutomataFlag(4, false);
		repathAttempts = 0;
		SetOpacity(1.0f, 0);
		SetState(kStateHandlingEvent, 0, -1.0f, false, 0, 0, 0);
		SetAutomataFlag(0x4000, true);
		SetDispatchState(cISC4DispatchManager::kDispatchHandlingEvent);
	}
	else
	{
		SetDispatchState(cISC4DispatchManager::kDispatchRouteBlocked);
		repathAttempts = 0;
		PushState(kStateRepathing, 0, -1.0f, false, 0, 0, 0);
		PushState(7, 0, DAT_00b21cb4 * 1000.0f, false, 0, 0, 0);
	}
}
#pragma code_seg()
