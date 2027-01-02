// Chance that the stations strike: 1 - product of (1 - chance) over all of them.
#include "cISC4BudgetSimulator.h"
#include "cISC4Occupant.h"
#include "cSC4PoliceSimulator.h"

extern SC4Percentage gNoPercentage_00B49B64;
extern SC4Percentage gFullPercentage_00B0D3FC;

#pragma code_seg(".text$006E0F90")
SC4Percentage cSC4PoliceSimulator::GetChanceOfStrike()
{
	SC4Percentage chance = gNoPercentage_00B49B64;
	if (isOnStrike)
		chance = gFullPercentage_00B0D3FC;
	else
	{
		for (SC4OccupantList::iterator it = stations.begin(), end = stations.end(); it != end; ++it)
		{
			SC4Percentage funding = gFullPercentage_00B0D3FC;
			cISC4BudgetSimulator::BudgetItem item;
			if (budgetSimulator->GetBudgetItemForPurpose((*it)->AsPropertyHolder(), budgetPurpose, item))
				funding = item.funding;
			float response = strikeChanceCurve.GetOutputValue(funding.value * 100.0f);
			funding.value = response * 0.01f;
			chance.value = chance.value + funding.value - chance.value * funding.value;
		}
	}
	return chance;
}
#pragma code_seg()
