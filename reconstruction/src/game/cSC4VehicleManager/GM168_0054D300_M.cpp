#include "cSC4TrafficAutomataManager.h"
#include "cISC4NetworkOccupant.h"

#pragma code_seg(".text$0054D300")
// Like the original, this hands the network types themselves to HasNetworkFlag(), not their flags.
int32_t cSC4TrafficAutomataManager::ChooseNetworkTypeForPathType(cISC4NetworkOccupant *occupant, int32_t pathType)
{
	switch (pathType)
	{
	case 1:
	case 2:
		if (occupant->HasNetworkFlag(2))
			return 2;
		if (occupant->HasNetworkFlag(6))
			return 6;
		if (occupant->HasNetworkFlag(0))
			return 0;
		if (occupant->HasNetworkFlag(3))
			return 3;
		break;
	case 3:
		if (occupant->HasNetworkFlag(1))
			return 1;
		break;
	case 4:
		if (occupant->HasNetworkFlag(7))
			return 7;
		break;
	}
	return -1;
}
#pragma code_seg()
