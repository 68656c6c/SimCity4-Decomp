#include <list>
#include <map>
#include <vector>
#include "cIGZDate.h"
#include "cISC4Demand.h"
#include "cISC4Simulator.h"
#include "cRZRandom.h"
#include "cSC4BuildingDevelopmentSimulator.h"

extern cISC4Simulator *gSimulator;   // 0x00B43D5C
extern cRZRandom gRandom_00699440;   // 0x00B485F0

typedef std::map<cISC4GrowthDeveloper *, const cISC4GrowthDeveloper::GrowthItem *> ItemCursorMap_00699440;

#pragma code_seg(".text$00699440")
// Draws the tracts of all developers with enough demand in random order, weighted by the demand, and plans one for each day.
void cSC4BuildingDevelopmentSimulator::PlanGrowth()
{
	growthPlan.clear();
	ItemCursorMap_00699440 cursors;
	uint32_t count = 0;
	int weightSum = 0;
	int itemCount = 0;
	for (tDeveloperMap::iterator it = developers.begin(); it != developers.end(); ++it)
	{
		cISC4GrowthDeveloper *developer = it->second;
		int demand = static_cast<int>(developer->GetSourceDemand()->QueryActiveDemandValue());
		if (demand > 5)
			weightSum += developerWeightOffset + demand;
		itemCount += developer->GetGrowthList().size();
		cursors[developer] = &*developer->GetGrowthList().begin();
	}
	if (failedGrowthDelay == 0)
		failedGrowthDelay = itemCount;
	uint32_t today = gSimulator->GetSimDate()->DayNumber();
	bool more;
	do
	{
		int pick = gRandom_00699440.RandomUint32Uniform(weightSum);
		for (tDeveloperMap::iterator it = developers.begin(); it != developers.end(); ++it)
		{
			cISC4GrowthDeveloper *developer = it->second;
			int demand = static_cast<int>(developer->GetSourceDemand()->QueryActiveDemandValue());
			if (demand > 5)
			{
				if (pick < developerWeightOffset + demand)
				{
					const std::vector<cISC4GrowthDeveloper::GrowthItem> &items = developer->GetGrowthList();
					const cISC4GrowthDeveloper::GrowthItem *&cursor = cursors[developer];
					if (cursor != &*items.end())
					{
						int x = cursor->tractX;
						int z = cursor->tractZ;
						int stage = cursor->stage;
						GrowthProfile profile;
						profile.developer = developer;
						profile.tractX = x;
						profile.tractZ = z;
						profile.stage = stage;
						std::hash_map<GrowthProfile, uint32_t, GrowthProfileHashFunction>::iterator failed = failedGrowth.find(profile);
						if (failed == failedGrowth.end() || today - failed->second >= failedGrowthDelay)
						{
							for (std::list<Plan>::iterator planned = growthPlan.begin(); planned != growthPlan.end(); ++planned)
							{
								if (planned->developer->GetPurpose() == developer->GetPurpose() && planned->tractX == x && planned->tractZ == z)
									goto alreadyPlanned;
							}
							{
								uint32_t day = count++;
								growthPlan.push_back(Plan(day, x, z, developer, stage));
							}
						}
					alreadyPlanned:
						++cursor;
					}
					break;
				}
				pick -= developerWeightOffset + demand;
			}
		}
		more = false;
		for (tDeveloperMap::iterator it = developers.begin(); it != developers.end(); ++it)
		{
			cISC4GrowthDeveloper *developer = it->second;
			int demand = static_cast<int>(developer->GetSourceDemand()->QueryActiveDemandValue());
			if (demand > 5 && cursors[developer] != &*developer->GetGrowthList().end())
			{
				more = true;
				break;
			}
		}
	} while (more);
	if (static_cast<int>(count) > 0)
	{
		for (std::list<Plan>::iterator planned = growthPlan.begin(); planned != growthPlan.end(); ++planned)
			planned->day += static_cast<float>(today);
	}
	failedGrowthDelay = count;
}
#pragma code_seg()
