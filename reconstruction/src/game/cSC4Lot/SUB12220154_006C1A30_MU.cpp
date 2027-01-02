#include "cSC4Lot.h"
#include "cISC4BuildingOccupant.h"
#include "cISC4LotManager.h"
#include "cISC4NetworkOccupant.h"
#include "cISC4Occupant.h"
#include "cISC4OccupantManager.h"
#include "SC4LoadSave.h"
#include "SC4Point.h"

extern cISC4LotManager *DAT_00b43d08;
extern cISC4OccupantManager *DAT_00b43d0c;

#pragma code_seg(".text$006C1A30")
// Looks for a network with one of the flags 0x449 in the cells next to the lot: only on the side that the lot faces in the zones 1 to 6, on all
// four sides in the others.
bool cSC4Lot::CalculateRoadAccess()
{
	cISC4BuildingOccupant *building = GetBuilding();
	if (building && building->AsOccupant()->IsOccupantGroup(0x1304))   // ferry terminals
		return CalculateFerryTerminalRoadAccess();
	cISC4LotManager *lotManager = DAT_00b43d08;
	cISC4OccupantManager *occupantManager = DAT_00b43d0c;
	int32_t firstSide = 0;
	int32_t lastSide = 3;
	if (mZoneType > 0 && mZoneType <= 6)
		firstSide = lastSide = mFacing;
	for (int32_t side = firstSide; side <= lastSide; ++side)
	{
		SC4Rect<int32_t> lot(mCells.left, mCells.top, mCells.right, mCells.bottom);
		SC4Rect<int32_t> cells;
		lotManager->GetNeighborCellsAtEdgeOfLot(lot, 1 << side, cells);
		SC4Point<int32_t> first(cells.left, cells.top);
		SC4Point<int32_t> last(cells.right, cells.bottom);
		SC4OccupantList occupants;
		occupantManager->GetOccupantsByStandardCityCells(reinterpret_cast<std::list<cISC4Occupant *> &>(occupants), &first, &last, 0xc772bf98, -1);
		for (SC4OccupantList::iterator it = occupants.begin(); it != occupants.end(); ++it)
		{
			cRZAutoRefCount<cISC4NetworkOccupant> network;
			if ((*it)->QueryInterface(0xa821ef94, network.AsPPVoid()) && network->HasAnyNetworkFlag(0x449))
			{
				mRoadAccess[0] = true;
				occupantManager->ReleaseOccupantList(reinterpret_cast<std::list<cISC4Occupant *> &>(occupants));
				return true;
			}
		}
		occupantManager->ReleaseOccupantList(reinterpret_cast<std::list<cISC4Occupant *> &>(occupants));
	}
	mRoadAccess[0] = false;
	return false;
}
#pragma code_seg()
