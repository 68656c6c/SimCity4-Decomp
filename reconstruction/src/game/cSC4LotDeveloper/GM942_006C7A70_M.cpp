#include <list>
#include "cISC4BuildingDevelopmentSimulator.h"
#include "cISC4BuildingOccupant.h"
#include "cISC4Lot.h"
#include "cISC4LotManager.h"
#include "cISC4Occupant.h"
#include "cRZAutoRefCount.h"
#include "cSC4LotDeveloper.h"

typedef std::list<cRZAutoRefCount<cISC4Lot> > LotList;

#pragma code_seg(".text$006C7A70")
// Only for purposes 6 to 8: true if a building in the area belongs to the occupant group 0x3000, or if no developed lot around the
// area has that purpose.
bool cSC4LotDeveloper::NeedsAnchorBuilding(const SC4Rect<int32_t> &bounds, int32_t purpose)
{
	if (purpose >= 6 && purpose <= 8)
	{
		LotList lots;
		std::list<cISC4Lot *> &plainLots = reinterpret_cast<std::list<cISC4Lot *> &>(lots);
		mLotManager->GetLotsInCellRect(plainLots, bounds.left, bounds.top, bounds.right, bounds.bottom, false);
		for (LotList::iterator it = lots.begin(); it != lots.end(); ++it)
		{
			cISC4BuildingOccupant *building = (*it)->GetBuilding();
			if (building && building->AsOccupant()->IsOccupantGroup(0x3000))
				return true;
		}
		lots.clear();
		mLotManager->GetLotsSurroundingRect(bounds, plainLots, 1);
		mLotManager->GetLotsSurroundingRect(bounds, plainLots, 2);
		mLotManager->GetLotsSurroundingRect(bounds, plainLots, 4);
		mLotManager->GetLotsSurroundingRect(bounds, plainLots, 8);
		for (LotList::iterator it = lots.begin(); it != lots.end(); ++it)
		{
			cISC4Lot *lot = *it;
			uint32_t buildingType = lot->GetBuildingType(true);
			if (buildingType && (lot->GetState() > 1 || lot->GetUnit()))
			{
				if (mBuildingDevelopmentSimulator->GetBuildingProfile(buildingType).purpose == purpose)
					return false;
			}
		}
		return true;
	}
	return false;
}
#pragma code_seg()
