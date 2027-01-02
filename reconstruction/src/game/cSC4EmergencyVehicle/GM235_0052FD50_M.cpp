#include "cSC4EmergencyVehicle.h"

#pragma code_seg(".text$0052FD50")
bool cSC4EmergencyVehicle::DoEnRouteTick(float elapsed)
{
	if (!GetReachedDestination() && networkOccupant)
	{
		if (CheckAutomataFlag(0x2000))
			cSC4Vehicle::DoStraightLineTick(elapsed);
		else
			cSC4Vehicle::DoPathTick(elapsed);
	}
	if (GetReachedDestination() && !GetMarkedForRemove() && !ChooseNewDestination())
	{
		if (GetSpecialRouteFlag())
			HandleReachedRouteDestination();
		else
			Remove(false);
	}
	if (!ValidateNetworkOccupant())
	{
		Remove(false);
		return true;
	}
	if (!route.empty() && CheckAutomataFlag(0x20))
	{
		cISC4Automaton *other = leader;
		if (other && other->CheckAutomataFlag(0x20))
			leader = FindLeader();
	}
	return true;
}
#pragma code_seg()
