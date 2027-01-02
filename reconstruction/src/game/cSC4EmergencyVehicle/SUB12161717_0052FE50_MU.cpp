#include "cISC4City.h"
#include "cSC4AutomataManager.h"
#include "cSC4EmergencyVehicle.h"

extern cISC4City *DAT_00b43cec_0052FE50;
extern float DAT_00b21cb4_0052FE50;   // seconds to wait before it looks for another route
extern unsigned char DAT_00b21cb9_0052FE50;   // how often it waits and tries again

// Looks for another route to where it was sent. It is removed after too many attempts, and when it is on no piece of network after the first one.
// A start without an occupant stands for its own position, cSC4TrafficAutomataManager::Dispatch() (0x00551730).
#pragma code_seg(".text$0052FE50")
bool cSC4EmergencyVehicle::DoRepathingTick(float elapsed)
{
	cISC4AutomataManager *manager = DAT_00b43cec_0052FE50->GetVehicleManager();
	if (!ValidateNetworkOccupant() && repathAttempts > 0)
	{
		Remove(false);
		return true;
	}
	if (manager)
	{
		cISC4AutomataManager::tDispatchLocation destination;
		cISC4AutomataManager::tDispatchLocation from;
		destination.position.x = dispatchDestination.x;
		destination.position.y = dispatchDestination.y;
		destination.position.z = dispatchDestination.z;
		destination.type = 1;
		from.type = 0;
		from.occupant = 0;
		if (manager->Dispatch(this, from, destination, 0, 3))
		{
			SetDispatchState(cISC4DispatchManager::kDispatchEnRoute);
			PopState();
			repathAttempts = 0;
			return true;
		}
	}
	if (++repathAttempts <= DAT_00b21cb9_0052FE50)
	{
		SendPathBlockedMessage();
		PushState(7, 0, DAT_00b21cb4_0052FE50 * 1000.0f, false, 0, 0, 0);
	}
	else
		Remove(false);
	return true;
}
#pragma code_seg()
