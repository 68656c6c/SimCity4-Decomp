#include "cSC4EmergencyVehicle.h"

#pragma code_seg(".text$0052F300")
void cSC4EmergencyVehicle::HandleNetworkOccupantRemoved()
{
	if (!CheckAutomataFlag(0x80))
	{
		cSC4TrafficAutomaton::HandleNetworkOccupantRemoved();
		return;
	}
	HandleReachedRouteDestination();
}
#pragma code_seg()
