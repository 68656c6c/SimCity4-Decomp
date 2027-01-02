#include <new>
#include <stdlib.h>
#include "cISC4GrowthDeveloper.h"
#include "cISC4Lot.h"
#include "cISC4LotManager.h"
#include "cISC4SimGrid.h"
#include "cSC4LotDeveloper.h"
#include "cSC4TractDeveloper.h"
#include "RandomIterator.h"

// The original has a function-local `static RandomIterator iterator;`. It is spelled out here (guard,
// constructor, atexit), as in the matched 00707FB0, because the build binds the compiler's name _$E2 for
// the exit function elsewhere.
extern unsigned int DAT_00b4b0fc_00709200;             // guard, bit 0
extern RandomIterator DAT_00b4b0cc_00709200;
void __cdecl Dtor_00A7D270_00709200();                 // frees the cell list

#pragma code_seg(".text$00709200")
// Lets the buildings of this developer that have been in use for 60 days or more be abandoned. The result is their capacity.
int32_t cSC4TractDeveloper::Decline(const cISC4BuildingDevelopmentSimulator::GrowthProfile &profile)
{
	if (!(DAT_00b4b0fc_00709200 & 1))
	{
		DAT_00b4b0fc_00709200 |= 1;
		new (&DAT_00b4b0cc_00709200) RandomIterator;
		atexit(Dtor_00A7D270_00709200);
	}
	RandomIterator &iterator = DAT_00b4b0cc_00709200;
	int32_t declined = 0;
	cISC4GrowthDeveloper *developer = profile.developer;
	int32_t shift = developer->GetDesirabilityMap()->GetTractShift();
	iterator.SetArea(SC4Rect<int32_t>(profile.tractX << shift, profile.tractZ << shift, ((profile.tractX + 1) << shift) - 1, ((profile.tractZ + 1) << shift) - 1));
	iterator.Reset(true);
	for (int32_t cellX, cellZ; iterator.GetNext(&cellX, &cellZ);)
	{
		cISC4Lot *lot = mLotManager->GetLot(cellX, cellZ, false);
		if (lot && lot->GetState() == 3 && lot->GetDaysSinceLastStateChange() >= 60)
		{
			uint32_t buildingType = lot->GetBuildingType(false);
			if (buildingType)
			{
				const cISC4BuildingOccupant::BuildingProfile &building = mBuildingDevelopmentSimulator->GetBuildingProfile(buildingType);
				int32_t wealth = lot->GetOccupantWealth();
				if (building.purpose == developer->GetPurpose() && wealth == developer->GetWealth())
				{
					declined += lot->GetCapacity(developer->GetSubType(), false);
					mLotDeveloper->AbandonBuilding(lot, 6);
				}
			}
		}
	}
	return declined;
}
#pragma code_seg()
