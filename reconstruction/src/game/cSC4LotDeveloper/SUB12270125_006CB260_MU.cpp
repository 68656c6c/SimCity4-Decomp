#include <vector>
#include <list>
#include "cRZAutoRefCount.h"
#include "cRZRandom.h"
#include "cISC4BuildingDevelopmentSimulator.h"
#include "cISC4Lot.h"
#include "cISC4LotManager.h"
#include "cSC4LotDeveloper.h"

typedef std::list<cRZAutoRefCount<cISC4Lot> > LotList_006CB260;
struct cISC4BusinessUnit                                    // lots developed together
{
	cISC4BusinessUnit();                                    // 0x006C0800
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08();
	virtual void AddLot(cISC4Lot *lot);               // +0x0C
	virtual void vfn_0x10();
	virtual LotList_006CB260 *GetLots();         // +0x14
	char data[0x1c];
};
extern cRZRandom gRandom_006CB260;                             // 0x00B49AF0

#pragma code_seg(".text$006CB260")
void cSC4LotDeveloper::PickUnitToJoin(cISC4Lot *lot)
{
	int x, z;
	lot->GetLocation(x, z);
	if (lot->GetUnit())
		return;
	uint32_t buildingType = lot->GetBuildingType(1);
	if (!buildingType)
		return;
	const cISC4BuildingOccupant::BuildingProfile *info = &mBuildingDevelopmentSimulator->GetBuildingProfile(buildingType);
	if (info->purpose < 5 || info->purpose > 8)
		return;

	LotList_006CB260 neighbours;
	mLotManager->GetLotsSurroundingLot(lot, reinterpret_cast<std::list<cISC4Lot *> &>(neighbours), 1);
	mLotManager->GetLotsSurroundingLot(lot, reinterpret_cast<std::list<cISC4Lot *> &>(neighbours), 2);
	mLotManager->GetLotsSurroundingLot(lot, reinterpret_cast<std::list<cISC4Lot *> &>(neighbours), 4);
	mLotManager->GetLotsSurroundingLot(lot, reinterpret_cast<std::list<cISC4Lot *> &>(neighbours), 8);

	std::vector<cRZAutoRefCount<cISC4Lot> > candidates;
	for (LotList_006CB260::iterator it = neighbours.begin(); it != neighbours.end(); ++it)
	{
		cISC4Lot *other = *it;
		uint32_t otherType = other->GetBuildingType(1);
		if (otherType && (other->GetState() > 1 || other->GetUnit())
			&& mBuildingDevelopmentSimulator->GetBuildingProfile(otherType).purpose == info->purpose)
		{
			if (info->purpose == 5)
			{
				if (other->GetBuilding())
				{
					cRZAutoRefCount<cISC4Lot> reference(other);
					candidates.push_back(reference);
				}
			}
			else
			{
				bool joinable = other->HasRoadAccess();
				if (!joinable)
				{
					cISC4Lot *joined = other->GetTravelDesignate();
					joinable = joined && joined->HasRoadAccess();
				}
				if (joinable)
				{
					cRZAutoRefCount<cISC4Lot> reference(other);
					candidates.push_back(reference);
				}
			}
		}
	}

	int count = candidates.size();
	if (count > 0)
	{
		cISC4Lot *picked = candidates[gRandom_006CB260.RandomUint32Uniform(count)];
		cISC4BusinessUnit *unit = picked->GetUnit();
		if (!unit)
		{
			unit = new cISC4BusinessUnit;
			unit->AddLot(picked);
		}
		unit->AddLot(lot);
		if (info->purpose == 5)
			lot->SetTravelDesignate(unit->GetLots()->front());
		else
			mFlag_0x5E = true;
	}
}
#pragma code_seg()
