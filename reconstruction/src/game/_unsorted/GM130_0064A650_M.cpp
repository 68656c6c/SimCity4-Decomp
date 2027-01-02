#include "cSC4PowerPoleOccupant.h"
#include "cISC4OccupantManager.h"

extern cISC4OccupantManager *gOccupantManager;

#pragma code_seg(".text$0064A650")
void cSC4PowerPoleOccupant::InsertAllPowerLineOccupants()
{
	std::vector<tConnection>::iterator it = connections.begin();
	std::vector<tConnection>::iterator end = connections.end();
	cISC4OccupantManager *occupantManager = gOccupantManager;
	for (; it != end; it++)
	{
		if (!it->lineOccupantsInserted)
		{
			std::list<cSC4PowerLineOccupant *>::iterator last = it->lineOccupants.end();
			for (std::list<cSC4PowerLineOccupant *>::iterator line = it->lineOccupants.begin(); line != last; ++line)
				occupantManager->InsertOccupant(*line, 0);
			it->lineOccupantsInserted = true;
		}
	}
}
#pragma code_seg()
