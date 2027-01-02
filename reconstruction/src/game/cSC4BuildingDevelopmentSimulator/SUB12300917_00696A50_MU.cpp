#include <list>
#include "cIGZDate.h"
#include "cISC4Demand.h"
#include "cISC4Simulator.h"
#include "cISC4TractDeveloper.h"
#include "cSC4BuildingDevelopmentSimulator.h"

extern cISC4Simulator *gSimulator;   // 0x00B43D5C

#pragma code_seg(".text$00696A50")
// Works off the planned declines that are due: drops those whose demand has recovered and stops after the first one that succeeds.
void cSC4BuildingDevelopmentSimulator::ExecuteDeclinePlan()
{
	uint32_t today = gSimulator->GetSimDate()->DayNumber();
	std::list<Plan>::iterator it = declinePlan.begin();
	while (it != declinePlan.end())
	{
		std::list<Plan>::iterator next;
		if (today >= it->day)
		{
			if (static_cast<int>(it->developer->GetSourceDemand()->QueryActiveDemandValue()) > -20)
			{
				next = declinePlan.erase(it);
			}
			else
			{
				GrowthProfile profile;
				profile.developer = it->developer;
				profile.tractX = it->tractX;
				profile.tractZ = it->tractZ;
				profile.stage = it->stage;
				std::list<cISC4TractDeveloper::Outcome> outcomes;   // not used, but the original builds and destroys it
				if (tractDeveloper->Decline(profile) > 0)
				{
					declinePlan.erase(it);
					return;
				}
				next = declinePlan.erase(it);
			}
		}
		else
		{
			next = it;
			++next;
		}
		it = next;
	}
}
#pragma code_seg()
