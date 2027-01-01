#include "cISC4City.h"
#include "cSC4TrafficAutomaton.h"

extern cISC4City *DAT_00b43cec_005500D0;

#pragma code_seg(".text$005500D0")
bool cSC4TrafficAutomaton::DoStopSignTick(float elapsed)
{
	tAutomataState *state = states.back();
	if (state->timeLeft > 0.0f)
	{
		if (!CheckAutomataFlag(0x20))
			return false;
		if ((state->timeLeft -= cSC4Automaton::GetSpeedModifier() * elapsed) > 0.0f)
			return true;
	}
	ReturnToDefaultSpeed();
	SetAutomataFlag(0x20, false);
	SetAutomataFlag(0x10, false);
	cISC4TrafficNetworkMap *network = DAT_00b43cec_005500D0->GetTrafficNetwork();
	float distance;
	if (!network->CheckIntersection(networkOccupant, this, GetPathKey(), distance))
		PopState();
	return false;
}
#pragma code_seg()
