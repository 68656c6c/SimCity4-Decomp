#include "cISC4City.h"
// cSC4TrafficAutomaton::UpdateCollision: stops the automaton behind a blocked tile or vehicle, lets it go again when the way is free.

extern cISC4City *DAT_00b43cec_0054E1A0;
extern float DAT_00b21c74_0054E1A0;

#include "cSC4TrafficAutomaton.h"

#pragma code_seg(".text$0054E1A0")
void cSC4TrafficAutomaton::UpdateCollision()
{
	cISC4TrafficNetworkMap *network = DAT_00b43cec_0054E1A0->GetTrafficNetwork();
	if (CheckAutomataFlag(8))
	{
		if (leader && leader->CheckAutomataFlag(1))
			leader = FindLeader();
		else if (leader && CheckAutomataFlag(0x10))
			leader = FindLeader();
	}
	if (CheckAutomataFlag(0x800) || (!(GetFlags() & 4) && CheckAutomataFlag(0x200000)))
	{
		SetAutomataFlag(0x10, false);
		if (!leader)
			ReturnToDefaultSpeed();
		return;
	}
	// GetBehavior() gives the number of the state (0x00509920), its declared result type is wrong
	if (reinterpret_cast<uint32_t>(GetBehavior()) == 0xd)
		return;
	float distance = 0.0f;
	bool stop = false;
	if (!IsTrain() && pathInfo && pathInfo->IsIntersection((pathKey >> 24) & 0xf))
		distance = 1.7f;
	else
	{
		int result = network->CheckIntersection(networkOccupant, this, GetPathKey(), distance);
		if (result != 0)
		{
			SetAutomataFlag(0x10, true);
			if (CheckAutomataFlag(0x20) && result == 1)
				PushState(0xd, 0, DAT_00b21c74_0054E1A0 * 1000.0f, false, 0, 0, 0);
			stop = true;
		}
	}
	if (!stop)
		stop = CheckAutomataFlag(0x10) && distance < 0.7f;
	if (stop)
	{
		SlowDownForStopLight();
		return;
	}
	SetAutomataFlag(0x10, false);
	ReturnToDefaultSpeed();
}
#pragma code_seg()
