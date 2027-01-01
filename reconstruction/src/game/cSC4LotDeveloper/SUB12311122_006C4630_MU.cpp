#include <algorithm>
#include <functional>
#include "cIGZVariant.h"
#include "SC4Percentage.h"
#include "cISCProperty.h"
#include "cISCPropertyHolder.h"
#include "cISC4BuildingDevelopmentSimulator.h"
#include "cISC4Lot.h"
#include "cSC4LotDeveloper.h"

// One level more while the lot is not occupied well enough. An inline helper that takes `above` as a parameter: written out in
// place, cl assigns other registers. The helper is inferred from the bytes only.
inline int RaiseLevel_006C4630(const cSC4LotDeveloper *developer, int level, float occupancy, bool above)
{
	if (occupancy < developer->field_0xC8 || (above && occupancy < developer->field_0xC4))
		return level + 1;
	return level;
}

// Condition a lot changes to, by its state and the days since its last change. The conditions stand one above the levels:
// level 1 is condition 2. Level 0 is condition 0 or 1, by a property of the lot.

#pragma code_seg(".text$006C4630")
int32_t cSC4LotDeveloper::TestCondition(cISC4Lot *lot, int32_t, int32_t)
{
	int state = lot->GetState();
	int condition = lot->GetCondition();
	int level = -1;   // stays negative when the condition is kept
	switch (state)
	{
	case 3:   // occupied: the level is how far the occupants' wealth lies below the building's
	{
		level = mBuildingDevelopmentSimulator->GetBuildingProfile(lot->GetBuildingType(false)).wealth - lot->GetOccupantWealth();
		// std::greater for a plain `>`: it takes const references, and the original keeps condition in memory as well. Found by trial.
		bool above = std::greater<int>()(condition - 1, level);
		if (above || lot->GetDaysSinceLastStateChange() > field_0xC0)
		{
			SC4Percentage occupancy = lot->GetOccupancy();
			level = RaiseLevel_006C4630(this, level, occupancy, above);
		}
		if (level > 2)
			level = 2;
		else if (level == 0)
		{
			const cISCProperty *property = lot->AsPropertyHolder()->GetProperty(0xe999b11f);
			if (property && const_cast<cIGZVariant *>(property->GetPropertyValue())->AsUint32() != 0)
				return 1;
			return 0;
		}
		break;
	}
	case 4:   // vacated: one condition further, from 1 up to 4
		if (condition == 0)
			condition = 1;
		if (lot->GetDaysSinceLastStateChange() > field_0xC0)
		{
			switch (condition)
			{
			case 0:   // never reached, but the original's jump table has it
			case 1: level = 1; break;
			case 2: level = 2; break;
			case 3: level = 3; break;
			}
		}
		break;
	}
	if (level >= 0)
		condition = level + 1;
	return condition;
}
#pragma code_seg()
