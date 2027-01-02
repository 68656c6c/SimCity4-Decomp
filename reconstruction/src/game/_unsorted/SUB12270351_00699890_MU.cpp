#include <list>
#include <map>
#include <vector>
#include "cIGZDate.h"
#include "cISC4Demand.h"
#include "cISC4Simulator.h"
#include "cRZRandom.h"
#include "cSC4BuildingDevelopmentSimulator.h"

extern cISC4Simulator *gSimulator;   // 0x00B43D5C
extern cRZRandom DAT_00b485f0_00699890;   // random numbers for this class

#pragma code_seg(".text$00699890")
// Draws the tracts of all developers with enough surplus in random order, weighted by that surplus, and plans one for each day.
void cSC4BuildingDevelopmentSimulator::PlanDecline()
{
	declinePlan.clear();
	std::map<cISC4GrowthDeveloper *, const cISC4GrowthDeveloper::GrowthItem *> nextItems;
	int count = 0;
	int total = 0;
	tDeveloperMap::iterator it;
	for (it = developers.begin(); it != developers.end(); ++it)
	{
		cISC4GrowthDeveloper *developer = it->second;
		if (developer->GetPurpose() != 5)
		{
			int demand = static_cast<int>(developer->GetSourceDemand()->QueryActiveDemandValue());
			if (demand < -20)
				total += developerWeightOffset - demand;
			nextItems[developer] = developer->GetDeclineList().begin();
		}
	}
	uint32_t today = gSimulator->GetSimDate()->DayNumber();
	bool more;
	do
	{
		int pick = DAT_00b485f0_00699890.RandomUint32Uniform(total);
		for (it = developers.begin(); it != developers.end(); ++it)
		{
			cISC4GrowthDeveloper *developer = it->second;
			if (developer->GetPurpose() != 5)
			{
				int demand = static_cast<int>(developer->GetSourceDemand()->QueryActiveDemandValue());
				if (demand < -20)
				{
					if (pick < developerWeightOffset - demand)
					{
						std::vector<cISC4GrowthDeveloper::GrowthItem> &items = developer->GetDeclineList();
						const cISC4GrowthDeveloper::GrowthItem *&item = nextItems[developer];
						if (item != items.end())
						{
							Plan plan;
							plan.tractX = item->tractX;
							plan.tractZ = item->tractZ;
							plan.day = count++;
							plan.developer = developer;
							plan.stage = 0;
							declinePlan.push_back(plan);
							++item;
						}
						break;
					}
					pick -= developerWeightOffset - demand;
				}
			}
		}
		more = false;
		for (it = developers.begin(); it != developers.end(); ++it)
		{
			cISC4GrowthDeveloper *developer = it->second;
			if (developer->GetPurpose() != 5)
			{
				int demand = static_cast<int>(developer->GetSourceDemand()->QueryActiveDemandValue());
				if (demand < -20 && nextItems[developer] != developer->GetDeclineList().end())
				{
					more = true;
					break;
				}
			}
		}
	}
	while (more);
	if (count > 0)
	{
		for (std::list<Plan>::iterator plan = declinePlan.begin(); plan != declinePlan.end(); ++plan)
			plan->day += static_cast<float>(today);
	}
}
#pragma code_seg()
