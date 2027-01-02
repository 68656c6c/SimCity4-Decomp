#include <algorithm>
#include "cSC4PoliceSimulator.h"

extern SC4Percentage gNoPercentage_00B49B64;

#pragma code_seg(".text$006E10C0")
SC4Percentage cSC4PoliceSimulator::GetChanceOfJailbreak(cISC4Occupant *jail)
{
	SC4Percentage chance = gNoPercentage_00B49B64;
	if (jail && IsJail(jail) && jailPopulation > 0)
	{
		SC4OccupantList::iterator it = std::find(jailbreaks.begin(), jailbreaks.end(), jail);
		if (it != jailbreaks.end())
			chance = gNoPercentage_00B49B64;
		else
		{
			SC4Percentage jailed = GetJailedPercentage();
			chance.value = jailbreakChanceCurve.GetOutputValue(jailed.value * 100.0f) * 0.01f;
		}
	}
	return chance;
}
#pragma code_seg()
