#include <vector>
#include "cGZPersistResourceKey.h"
#include "cIGZPersistResourceManager.h"
#include "cISC4BuildingDevelopmentSimulator.h"
#include "cISC4Lot.h"
#include "cRZRandom.h"
#include "cSC4LotDeveloper.h"

extern cRZRandom DAT_00b49af0;
extern cIGZPersistResourceManager *DAT_00b43ca8;

#pragma code_seg(".text$006C60C0")
// Picks one of the texture ids at random and returns its most specific existing variant: the one for the
// wealth and the condition of the building, else only for the wealth, else only for the condition, else the id itself.
uint32_t cSC4LotDeveloper::PickLotBaseTextureForLot(cISC4Lot *lot, const std::vector<uint32_t> &ids)
{
	if (!ids.empty())
	{
		uint32_t id = ids[DAT_00b49af0.RandomUint32Uniform(ids.size())];
		int wealth = lot->GetOccupantWealth();
		int condition = 0;
		switch (lot->GetCondition())
		{
		case 0: case 1:
			condition = 0;
			break;
		case 2: case 3:
			condition = 1;
			break;
		case 4: case 5: case 6:
			condition = 2;
			break;
		}
		if (!wealth)
		{
			int buildingType = lot->GetBuildingType(false);
			if (buildingType)
			{
				cISC4BuildingOccupant::BuildingProfile &profile = mBuildingDevelopmentSimulator->GetBuildingProfile(buildingType);
				wealth = profile.wealth;
			}
			else
				wealth = 1;
		}
		const uint32_t base = id & 0xffff0000;
		cIGZPersistResourceManager *manager = DAT_00b43ca8;
		cGZPersistResourceKey key;
		key.type = 0x7ab50e44;
		key.group = 0x986135e;
		uint32_t both = ((wealth << 4 | condition) << 8) | base;
		key.instance = both;
		bool found = manager->TestForKey(key);
		if (found)
			return both;

		uint32_t wealthOnly = (wealth << 12) | base;
		key.instance = wealthOnly;
		found = manager->TestForKey(key);
		if (found)
			return wealthOnly;

		uint32_t conditionOnly = (condition << 8) | base;
		key.instance = conditionOnly;
		found = manager->TestForKey(key);
		if (found)
			return conditionOnly;

		// This test is always true here. Without it cl orders the exits and registers differently from the original; what the original
		// had instead is unknown.
		if (!found)
			return id;
	}
	return 0;
}
#pragma code_seg()
