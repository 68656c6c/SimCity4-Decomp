#include "cSC4PoliceSimulator.h"

extern SC4Percentage gNoPercentage_00B49B64;

#pragma code_seg(".text$006E1190")
void cSC4PoliceSimulator::CheckForJailbreakStart()
{
	for (SC4OccupantList::iterator it = jails.begin(); it != jails.end(); ++it)
	{
		cISC4Occupant *jail = *it;
		SC4Percentage chance = GetChanceOfJailbreak(jail);
		if (chance.value > gNoPercentage_00B49B64.value)
		{
			float roll = random.RandomDoubleUniform();
			if (roll < chance.value)
				BeginJailbreak(jail);
		}
	}
}
#pragma code_seg()

#pragma code_seg(".text$006E11F0")
void cSC4PoliceSimulator::CheckForJailbreakEnd()
{
	for (SC4OccupantList::iterator it = jailbreaks.begin(); it != jailbreaks.end(); )
	{
		cISC4Occupant *jail = *it;
		++it;   // first, because EndJailbreak() removes the entry
		SC4Percentage jailed = GetJailedPercentage();
		if (jailed.value < jailbreakEndPercentage.value)
			EndJailbreak(jail);
	}
}
#pragma code_seg()
