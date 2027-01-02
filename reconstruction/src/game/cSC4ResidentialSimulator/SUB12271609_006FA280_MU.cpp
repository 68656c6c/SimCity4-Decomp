#include "cIGZDate.h"
#include "cISC4AutomataControllerManager.h"
#include "cISC4City.h"
#include "cISC4Occupant.h"
#include "cISC4Simulator.h"
#include "cSCPropertyHelp.h"
#include "cSC4ResidentialSimulator.h"
#include "SC4MessageIDs.h"

extern SC4Percentage gDefaultStrikeEndLevel_006FA280;    // 0xB0D440
extern SC4Percentage gDefaultStrikeStartLevel_006FA280;  // 0xB4AF90
extern const char *gStrikeHealth_006FA280;              // 0xB0D438, "striking_health"
extern const char *gStrikeEducation_006FA280;              // 0xB0D43C, "striking_education"
extern cISC4City *gCity_006FA280;                          // 0xB43CEC

#pragma code_seg(".text$006FA280")
bool cSC4ResidentialSimulator::UpdateStrikingState(cISC4Occupant *occupant, tDepartmentData &data, uint32_t staffGradeProperty, uint32_t gradeProperty)
{
	uint32_t today = city->GetSimulator()->GetSimDate()->DayNumber();
	uint32_t oldStart = 0;
	cSCPropertyHelp::GetPropertyValue(occupant->AsPropertyHolder(), 0xeaa69f83, oldStart);
	uint32_t start = oldStart;
	if (start != 0)
	{
		SC4Percentage level = gDefaultStrikeEndLevel_006FA280;
		float value;
		if (cSCPropertyHelp::GetPropertyValue(occupant->AsPropertyHolder(), staffGradeProperty, value))
			level.value = value;
		if (today - oldStart > data.strikeLength)
			start = 0;
		else if (level.value >= data.minimumStaffGrade.value)
			start = 0;
	}
	else
	{
		SC4Percentage level = gDefaultStrikeStartLevel_006FA280;
		float value;
		if (cSCPropertyHelp::GetPropertyValue(occupant->AsPropertyHolder(), gradeProperty, value))
			level.value = value;
		float chance = data.strikeChance.GetOutputValue(level.value * 100.0f);
		float roll = random.RandomDoubleRangeUniform(0.0, 100.0);
		if (roll < chance)
			start = today;
	}
	if (start != oldStart)
	{
		cSCPropertyHelp::SetPropertyValue(occupant->AsPropertyHolder(), 0xeaa69f83, start);
		cISC4AutomataControllerManager *controllerManager = gCity_006FA280->GetAutomataControllerManager();
		if (controllerManager)
		{
			// The start/stop pair is that of the matched 0x006ADBC0. One pair of calls per department was found by trying: the binary
			// holds one joined copy of the calls, and 13 forms with one pair (text chosen first or inside the call) are not exact.
			if (data.messageType == kSC4MessageHealthStrike)
			{
				if (start != 0)
					controllerManager->AddControllersFromOccupantGroup(gStrikeHealth_006FA280, occupant, 0);
				else
					controllerManager->RemoveControllersFromOccupantGroup(gStrikeHealth_006FA280, occupant);
			}
			else
			{
				if (start != 0)
					controllerManager->AddControllersFromOccupantGroup(gStrikeEducation_006FA280, occupant, 0);
				else
					controllerManager->RemoveControllersFromOccupantGroup(gStrikeEducation_006FA280, occupant);
			}
		}
		return true;
	}
	return false;
}
#pragma code_seg()
