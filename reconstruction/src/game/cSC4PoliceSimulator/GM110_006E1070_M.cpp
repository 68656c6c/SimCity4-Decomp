#include "cSC4PoliceSimulator.h"

#pragma code_seg(".text$006E1070")
bool cSC4PoliceSimulator::IsInJailbreak(cISC4Occupant *pJail)
{
	if (pJail && IsJail(pJail))
	{
		SC4OccupantList::iterator it = jailbreaks.begin();
		while (it != jailbreaks.end() && !(pJail == *it))
			++it;
		return it != jailbreaks.end();
	}
	return false;
}
#pragma code_seg()
