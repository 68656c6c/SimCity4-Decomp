#include "cIGZDate.h"
#include "cISC4City.h"
#include "cISC4Occupant.h"
#include "cISC4Simulator.h"
#include "cSCPropertyHelp.h"
#include "cSC4ResidentialSimulator.h"

#pragma code_seg(".text$006FAFF0")
void cSC4ResidentialSimulator::DoMonthlyStrikeCheck(tDepartmentData &data, const std::vector<tOccupantList> &buildings, uint32_t staffGradeProperty, uint32_t gradeProperty, uint32_t occupantGroup)
{
	bool changed = false;
	int onStrike = 0;
	for (unsigned i = 0; i < buildings.size(); i++)
	{
		for (tOccupantList::const_iterator it = buildings[i].begin(), end = buildings[i].end(); it != end; ++it)
		{
			cISC4Occupant *occupant = *it;
			if (occupant->IsOccupantGroup(occupantGroup))
			{
				if (UpdateStrikingState(occupant, data, staffGradeProperty, gradeProperty))
					changed = true;
				uint32_t strikeStart = 0;
				cISCPropertyHolder *holder = occupant->AsPropertyHolder();
				bool isOnStrike = false;
				if (cSCPropertyHelp::GetPropertyValue(holder, 0xeaa69f83, strikeStart))
					isOnStrike = strikeStart > 0;
				if (isOnStrike)
				{
					onStrike++;
					if (changed)
						BeginStrike(data, occupant);
				}
			}
		}
	}
	if (changed && data.isOnStrike && onStrike == 0)
		EndStrike(data, city->GetSimulator()->GetSimDate()->DayNumber() - data.strikeStart);
}
#pragma code_seg()
