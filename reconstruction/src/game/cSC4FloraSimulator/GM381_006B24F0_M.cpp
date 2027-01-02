#include "cISC4Occupant.h"
#include "cISC4OccupantManager.h"
#include "cSC4FloraSimulator.h"

#pragma code_seg(".text$006B24F0")
bool cSC4FloraSimulator::DemolishFloraInCellArea(const SC4Rect<int32_t> &cells, int32_t unknown2)
{
	bool isDone = true;
	SC4OccupantList occupants;
	if (occupantManager->GetOccupantsByStandardCityCells(reinterpret_cast<std::list<cISC4Occupant *> &>(occupants), reinterpret_cast<const SC4Point<int32_t> *>(&cells.left), reinterpret_cast<SC4Point<int32_t> *>(const_cast<int32_t *>(&cells.right)), 0x74758926, -1))
	{
		for (SC4OccupantList::iterator it = occupants.begin(); it != occupants.end(); ++it)
		{
			cISC4Occupant *occupant = *it;
			if (!DemolishFloraOccupant(occupant, 0))
				isDone = false;
			occupant->Release();
		}
		occupants.clear();
	}
	return isDone;
}
#pragma code_seg()
