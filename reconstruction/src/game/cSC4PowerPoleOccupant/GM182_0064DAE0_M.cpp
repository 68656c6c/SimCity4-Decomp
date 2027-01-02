#include "cSC4PowerPoleOccupant.h"

#pragma code_seg(".text$0064DAE0")
void cSC4PowerPoleOccupant::BreakAllConnectionsAtDestination(bool silent)
{
	std::vector<tConnection>::iterator connection = connections.begin();
	std::vector<tConnection>::iterator last = connections.end();
	for (; connection != last; ++connection)
	{
		cSC4PowerPoleOccupant *pole = connection->pole;
		if (pole)
			pole->RemoveConnection(this, false);
		RemoveConnection(*connection, silent);
	}
}
#pragma code_seg()
