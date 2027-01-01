#include "cISC4Occupant.h"
#include "cSC4ResidentialSimulator.h"

#pragma code_seg(".text$006FAEC0")
void cSC4ResidentialSimulator::GetOtherBuildings(tOccupantList &buildings)
{
	tOccupantList::iterator it, end = otherBuildings.end();
	for (it = otherBuildings.begin(); it != end; ++it)
	{
		cISC4Occupant *occupant = *it;
		occupant->AddRef();
		buildings.push_back(occupant);
	}
	end = newOtherBuildings.end();
	for (it = newOtherBuildings.begin(); it != end; ++it)
	{
		cISC4Occupant *occupant = *it;
		occupant->AddRef();
		buildings.push_back(occupant);
	}
}
#pragma code_seg()
