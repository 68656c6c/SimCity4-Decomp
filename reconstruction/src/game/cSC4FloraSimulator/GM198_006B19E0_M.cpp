#include "cISC4Occupant.h"
#include "cISC4OccupantManager.h"
#include "cSC4FloraSimulator.h"

#pragma code_seg(".text$006B19E0")
void cSC4FloraSimulator::EnableFlora(bool isEnabled)
{
	if (isFloraEnabled != isEnabled)
	{
		isFloraEnabled = isEnabled;
		if (!isEnabled)
		{
			SC4OccupantList occupants;
			if (occupantManager->GetOccupantsByStandardCityCells(reinterpret_cast<std::list<cISC4Occupant *> &>(occupants), 0, 0, 0x74758926, -1))
			{
				SC4OccupantList::iterator end = occupants.end();
				for (SC4OccupantList::iterator it = occupants.begin(); it != end; ++it)
				{
					cISC4Occupant *occupant = *it;
					DemolishFloraOccupant(occupant, 0);
					occupant->Release();
				}
			}
		}
	}
}
#pragma code_seg()
