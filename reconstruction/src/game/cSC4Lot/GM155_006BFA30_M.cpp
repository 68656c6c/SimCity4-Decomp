#include "cSC4Lot.h"
#include "cISC4BuildingOccupant.h"
#include "cISC4Occupant.h"
#include "cISC4OccupantManager.h"
#include "SC4Point.h"

extern cISC4OccupantManager *DAT_00b43d0c;

#pragma code_seg(".text$006BFA30")
cISC4BuildingOccupant *cSC4Lot::GetBuilding() const
{
	cISC4BuildingOccupant *building = 0;
	if (mBuildingType)
	{
		cISC4Occupant *occupant;
		SC4Point<int32_t> first;
		SC4Point<int32_t> last;
		first.x = mCells.left;
		first.y = mCells.top;
		last.x = mCells.right;
		last.y = mCells.bottom;
		if (DAT_00b43d0c->GetFirstOccupantByStandardCityCells(occupant, &first, &last, 0x278128a0))
		{
			if (occupant->QueryInterface(0x87dda3a9, reinterpret_cast<void **>(&building)))
				building->Release();
			occupant->Release();
		}
	}
	return building;
}
#pragma code_seg()
