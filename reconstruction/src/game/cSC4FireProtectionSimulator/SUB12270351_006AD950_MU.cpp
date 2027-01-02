// Chance that the stations strike: 1 - product of (1 - chance) over all of them.
#include "cISC4BudgetSimulator.h"
#include "cISC4Occupant.h"
#include "cSC4FireProtectionSimulator.h"

extern SC4Percentage gNoPercentage_00B49034;
extern SC4Percentage gFullPercentage_00B0D28C;

#pragma code_seg(".text$006AD950")
SC4Percentage cSC4FireProtectionSimulator::GetChanceOfStrike()
{
	SC4Percentage chance = gNoPercentage_00B49034;
	if (isOnStrike)
		chance = gFullPercentage_00B0D28C;
	else
	{
		for (SC4OccupantList::iterator it = stations.begin(), end = stations.end(); it != end; ++it)
		{
			SC4Percentage funding = gFullPercentage_00B0D28C;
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
