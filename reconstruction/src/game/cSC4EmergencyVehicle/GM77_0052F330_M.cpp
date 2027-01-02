#include "cSC4EmergencyVehicle.h"

#pragma code_seg(".text$0052F330")
void cSC4EmergencyVehicle::ReturnToSourceOccupant()
{
	if (GetDispatchState() != cISC4DispatchManager::kDispatchReturningHome && !FindState(0x10))
	{
		SetDispatchState(cISC4DispatchManager::kDispatchReturningHome);
		PushState(kStateTeleport, 0, -1.0f, false, 0, 0, 0);
	}
}
#pragma code_seg()
