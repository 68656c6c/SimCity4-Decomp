#include "cISC4Occupant.h"
#include "cISC4OccupantManager.h"
#include "cSC4FloraSimulator.h"

#pragma code_seg(".text$006B2620")
bool cSC4FloraSimulator::DemolishFloraInBoundingBox(const float *low, const float *high, int32_t unknown3)
{
	bool isDone = true;
	SC4OccupantList occupants;
	if (occupantManager->GetOccupantsByBBox(reinterpret_cast<std::list<cISC4Occupant *> &>(occupants), low, high, 0x74758926, -1))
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
