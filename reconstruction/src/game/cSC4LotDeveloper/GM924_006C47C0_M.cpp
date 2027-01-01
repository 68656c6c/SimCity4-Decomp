#include "cIGZVariant.h"
#include "cISC4BuildingDevelopmentSimulator.h"
#include "cISC4GrowthDeveloper.h"
#include "cISC4Lot.h"
#include "cISCProperty.h"
#include "cISCPropertyHolder.h"
#include "cRZRandom.h"
#include "cSC4LotDeveloper.h"

template <class T> class cISC4SimGrid
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0C();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
	virtual T GetCell(int x, int z);   // +0x1C
};

#pragma code_seg(".text$006C47C0")
// False when a lot on an undesirable cell has failed more tests than its cell allows, at least 2. The failed tests are counted in the
// property 0xc999e206 of the lot. The count goes back to 0 when the cell is desirable enough or there is nothing to test; for
// purpose 5 it stays as it is.
bool cSC4LotDeveloper::TestDesirability(cISC4Lot *lot, int32_t cellX, int32_t cellZ)
{
	cISCPropertyHolder *properties = lot->AsPropertyHolder();
	const cISCProperty *property = properties->GetProperty(0xc999e206);
	if (!property)
	{
		properties->AddProperty(0xc999e206, static_cast<uint32_t>(0), false);
		property = properties->GetProperty(0xc999e206);
	}
	cIGZVariant *failedTests = const_cast<cIGZVariant *>(property->GetPropertyValue());
	int count = failedTests->AsUint32();
	if (lot->IsInLivableState())
	{
		uint32_t buildingType = lot->GetBuildingType(false);
		const cISC4BuildingOccupant::BuildingProfile &profile = mBuildingDevelopmentSimulator->GetBuildingProfile(buildingType);
		int32_t wealth = lot->GetOccupantWealth();
		int32_t developerType = mBuildingDevelopmentSimulator->GetDeveloperType(profile.purpose, wealth);
		cISC4GrowthDeveloper *developer = mBuildingDevelopmentSimulator->GetDeveloper(developerType);
		if (developer)
		{
			if (developer->GetPurpose() == 5)
				return true;
			int16_t desirability = developer->GetDesirabilityMap()->GetCell(cellX, cellZ);
			if (desirability * 0.01f < field_0xCC)
			{
				cRZRandom random(cellX * 0x10000 + cellZ);
				int limit = random.RandomSint32RangeUniform(0, 7);
				uint32_t newCount = count + 1U;
				failedTests->SetValUint32(newCount);
				bool stays = limit + 2U >= newCount;
				return stays;
			}
		}
	}
	failedTests->SetValUint32(0);
	return true;
}
#pragma code_seg()
