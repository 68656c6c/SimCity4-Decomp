#include <vector>
#include "cRZRandom.h"
#include "cISC4Lot.h"
#include "cGZPersistResourceKey.h"
#include "cIGZPersistResourceManager.h"
typedef unsigned int uint32_t;

extern cRZRandom DAT_00b49af0;

struct cBuildingProfile
{
	uint32_t field_0x00;
	int wealth;   // 0x04
};

class cISC4BuildingDevelopmentSimulator
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
	virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
	virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
	virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
	virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
	virtual void vfn_0x80(); virtual void vfn_0x84(); virtual void vfn_0x88(); virtual void vfn_0x8c();
	virtual void vfn_0x90(); virtual void vfn_0x94(); virtual void vfn_0x98();
	virtual cBuildingProfile *GetBuildingProfile(int id);   // +0x9c
};

extern cIGZPersistResourceManager *DAT_00b43ca8;

class cSC4LotDeveloper
{
public:
	uint32_t PickLotBaseTextureForLot(cISC4Lot *lot, const std::vector<uint32_t> &ids);

	char pad_0x00[0x18];
	cISC4BuildingDevelopmentSimulator *buildingDevelopmentSimulator;   // 0x18
};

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
				cBuildingProfile *profile = buildingDevelopmentSimulator->GetBuildingProfile(buildingType);
				wealth = profile->wealth;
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
