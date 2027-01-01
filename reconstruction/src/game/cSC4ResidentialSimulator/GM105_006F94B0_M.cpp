#include "cIGZDate.h"
#include "cISC4City.h"
#include "cISC4Simulator.h"
#include "cSC4ResidentialSimulator.h"

#pragma code_seg(".text$006F94B0")
bool cSC4ResidentialSimulator::EndHealthStrike()
{
	if (HealthIsOnStrike())
		return EndStrike(health, city->GetSimulator()->GetSimDate()->DayNumber() - health.strikeStart);
	return false;
}
#pragma code_seg()
