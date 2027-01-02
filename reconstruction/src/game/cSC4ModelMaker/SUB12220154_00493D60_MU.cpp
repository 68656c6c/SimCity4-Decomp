#include "cISC4Lot.h"
#include "cISC4OccupantManager.h"
#include "cSC4ModelMaker.h"
#include "SC4LoadSave.h"

#pragma code_seg(".text$00493D60")
void cSC4ModelMaker::DoLotStateChanged(cISC4Lot *lot, uint32_t oldState, uint32_t newState)
{
	SC4OccupantList occupants;
	SC4Rect<int32_t> cells;
	lot->GetBoundingRect(cells);
	SC4Point<int32_t> from, to;
	from.x = cells.left;
	from.y = cells.top;
	to.x = cells.right;
	to.y = cells.bottom;
	occupantManager->GetOccupantsByStandardCityCells((std::list<cISC4Occupant *> &)occupants, &from, &to, (cISC4OccupantFilter *)0, -1);
	SC4OccupantList::iterator end = occupants.end();
	for (SC4OccupantList::iterator it = occupants.begin(); it != end; ++it)
	{
		cISC4Occupant *occupant = *it;
		if (occupant->GetPlaceableObject())
			ApplyStateEffectToModels(occupant, occupant->GetType(), newState, oldState);
		occupant->Release();
	}
}
#pragma code_seg()
