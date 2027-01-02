#include "cSC4PoliceSimulator.h"

#pragma code_seg(".text$006E08A0")
int32_t cSC4PoliceSimulator::GetJailbreakBuildings(SC4OccupantList &list)
{
	if (!jailbreaks.empty())
		return CopyOccupants(list, jailbreaks);
	return 0;
}
#pragma code_seg()
