#include "cSC4Lot.h"
#include "cISC4BuildingDevelopmentSimulator.h"
#include "cISC4LotManager.h"
#include "cSC4LotDeveloper.h"

extern cISC4LotManager *DAT_00b43d08;
extern cISC4BuildingDevelopmentSimulator *DAT_00b43d68;

typedef std::list<cRZAutoRefCount<cISC4Lot> > LotList_006C17E0;

#pragma code_seg(".text$006C17E0")
// A lot without a road of its own can use a lot next to it that has a building of the same purpose and road access.
bool cSC4Lot::CalculateOrganicRoadAccess(int32_t purposeType)
{
	if (HasRoadAccess())
	{
		mRoadAccess[purposeType] = true;
		return true;
	}
	mRoadAccess[purposeType] = false;
	cISC4LotManager *lotManager = DAT_00b43d08;
	cISC4BuildingDevelopmentSimulator *simulator = DAT_00b43d68;
	bool found = false;
	LotList_006C17E0 lots;
	lotManager->GetLotsSurroundingLot(this, reinterpret_cast<std::list<cISC4Lot *> &>(lots), 1);
	lotManager->GetLotsSurroundingLot(this, reinterpret_cast<std::list<cISC4Lot *> &>(lots), 2);
	lotManager->GetLotsSurroundingLot(this, reinterpret_cast<std::list<cISC4Lot *> &>(lots), 4);
	lotManager->GetLotsSurroundingLot(this, reinterpret_cast<std::list<cISC4Lot *> &>(lots), 8);
	for (LotList_006C17E0::iterator it = lots.begin(); it != lots.end(); ++it)
	{
		cISC4Lot *lot = *it;
		if (!found)
		{
			int32_t state = lot->GetState();
			if (state >= kStateConstruction && state <= kStateAbandoned)
			{
				uint32_t buildingType = lot->GetBuildingType(true);
				if (simulator->GetBuildingProfile(buildingType).purpose == purposeType)
					found = lot->HasOrganicRoadAccess(purposeType);
			}
		}
	}
	mRoadAccess[purposeType] = found;
	return found;
}
#pragma code_seg()
