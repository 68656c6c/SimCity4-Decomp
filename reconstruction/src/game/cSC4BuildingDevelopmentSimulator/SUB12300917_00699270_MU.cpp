#include <list>
#include "cIGZDate.h"
#include "cISC4Demand.h"
#include "cISC4Simulator.h"
#include "cISC4TractDeveloper.h"
#include "cSC4BuildingDevelopmentSimulator.h"

extern cISC4Simulator *gSimulator;   // 0x00B43D5C

#pragma code_seg(".text$00699270")
// Works off the planned tracts that are due: drops those without demand, stops after the first one that grows or at
// outcome 20, and remembers the day of those that failed for one of the listed reasons and may not be retried.
void cSC4BuildingDevelopmentSimulator::ExecuteGrowthPlan()
{
	uint32_t today = gSimulator->GetSimDate()->DayNumber();
	std::list<Plan>::iterator it = growthPlan.begin();
	while (it != growthPlan.end())
	{
		std::list<Plan>::iterator next;
		if (today >= it->day)
		{
			if (static_cast<int>(it->developer->GetSourceDemand()->QueryActiveDemandValue()) <= 5)
			{
				next = growthPlan.erase(it);
			}
			else
			{
				GrowthProfile profile;
				profile.developer = it->developer;
				profile.tractX = it->tractX;
				profile.tractZ = it->tractZ;
				profile.stage = it->stage;
				std::list<cISC4TractDeveloper::Outcome> outcomes;
				bool retry = false;
				if (tractDeveloper->Grow(profile, outcomes, retry) > 0)
				{
					lastBuildDays[it->developer->GetSubType()] = today;
					growthPlan.erase(it);
					return;
				}
				cISC4TractDeveloper::Outcome outcome = outcomes.back();
				if (outcome == 20)
					return;
				switch (outcome)
				{
				case 10:
				case 11:
				case 12:
				case 14:
				case 15:
				case 16:
				case 17:
				case 18:
				case 22:
					if (!retry)
						failedGrowth[profile] = today;
					break;
				}
				next = growthPlan.erase(it);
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
