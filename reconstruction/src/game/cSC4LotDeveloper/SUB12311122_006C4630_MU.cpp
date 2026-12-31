#include <algorithm>
#include <functional>
#include <stddef.h>
#include "cIGZVariant.h"
#include "SC4Percentage.h"
#include "cISCPropertyHolder.h"
#include "cISC4Lot.h"

#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V8 V4 V4
#define V16 V4 V4 V4 V4
class cISCProperty { public: V4 V1 virtual cIGZVariant *GetPropertyValue(); };
struct cBuildingProfile { int purpose; int wealth; };
class cISC4BuildingDevelopmentSimulator { public: V16 V16 V4 V1 V1 V1 virtual cBuildingProfile *GetBuildingProfile(uint32_t buildingType); };
class cSC4LotDeveloper
{
public:
	int TestCondition(cISC4Lot *lot, int, int);
private:
	// One level more while the lot is not occupied well enough. An inline helper that takes `above` as a parameter: written out in
	// place, cl assigns other registers. The helper is inferred from the bytes only.
	int RaiseLevel(int level, float occupancy, bool above) const
	{
		if (occupancy < field_0xc8 || (above && occupancy < field_0xc4))
			return level + 1;
		return level;
	}

	char pad_0x00[0x18];
	cISC4BuildingDevelopmentSimulator *buildingDevelopmentSimulator;   // +0x18
	char pad_0x1c[0xc0 - 0x1c];
	uint16_t field_0xc0;         // days
	SC4Percentage field_0xc4;    // 0.6 unless the tuning exemplar has another value
	SC4Percentage field_0xc8;    // 0.4, likewise
};

// Condition a lot changes to, by its state and the days since its last change. The conditions stand one above the levels:
// level 1 is condition 2. Level 0 is condition 0 or 1, by a property of the lot.
#pragma code_seg(".text$006C4630")
int cSC4LotDeveloper::TestCondition(cISC4Lot *lot, int, int)
{
	int state = lot->GetState();
	int condition = lot->GetCondition();
	int level = -1;   // stays negative when the condition is kept
	switch (state)
	{
	case 3:   // occupied: the level is how far the occupants' wealth lies below the building's
	{
		level = buildingDevelopmentSimulator->GetBuildingProfile(lot->GetBuildingType(false))->wealth - lot->GetOccupantWealth();
		// std::greater for a plain `>`: it takes const references, and the original keeps condition in memory as well. Found by trial.
		bool above = std::greater<int>()(condition - 1, level);
		if (above || lot->GetDaysSinceLastStateChange() > field_0xc0)
		{
			SC4Percentage occupancy = lot->GetOccupancy();
			level = RaiseLevel(level, occupancy, above);
		}
		if (level > 2)
			level = 2;
		else if (level == 0)
		{
			cISCProperty *property = lot->AsPropertyHolder()->GetProperty(0xe999b11f);
			if (property && property->GetPropertyValue()->AsUint32() != 0)
				return 1;
			return 0;
		}
		break;
	}
	case 4:   // vacated: one condition further, from 1 up to 4
		if (condition == 0)
			condition = 1;
		if (lot->GetDaysSinceLastStateChange() > field_0xc0)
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
