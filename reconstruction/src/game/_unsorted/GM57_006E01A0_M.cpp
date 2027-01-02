#include "cSC4PoliceSimulator.h"

#pragma code_seg(".text$006E01A0")
int32_t cSC4PoliceSimulator::GetJails(SC4OccupantList &list)
{
	return CopyOccupants(list, jails);
}
#pragma code_seg()
