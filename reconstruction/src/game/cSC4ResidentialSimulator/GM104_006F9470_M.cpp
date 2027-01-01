#include "cIGZDate.h"
#include "cISC4City.h"
#include "cISC4Simulator.h"
#include "cSC4ResidentialSimulator.h"

#pragma code_seg(".text$006F9470")
bool cSC4ResidentialSimulator::EndSchoolStrike()
{
	if (SchoolIsOnStrike())
		return EndStrike(education, city->GetSimulator()->GetSimDate()->DayNumber() - education.strikeStart);
	return false;
}
#pragma code_seg()
