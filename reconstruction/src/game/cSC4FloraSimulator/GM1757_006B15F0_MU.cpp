#include "cISC4Occupant.h"
#include "cISC4OccupantManager.h"
#include "cSC4FloraSimulator.h"

#pragma code_seg(".text$006B15F0")
// Removes dead flora from the city, the oldest first.
void cSC4FloraSimulator::RemoveDeadFlora(int count)
{
	while (count != 0)
	{
		--count;
		if (deadOccupants.empty())
			break;
		cISC4Occupant *occupant = deadOccupants.front();
		deadOccupants.pop_front();
		occupantManager->RemoveOccupant(occupant, true, 0);
		occupant->Release();
	}
}
#pragma code_seg()
