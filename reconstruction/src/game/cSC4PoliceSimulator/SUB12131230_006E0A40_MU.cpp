#include "cISC4BudgetSimulator.h"
#include "cISC4Occupant.h"
#include "cSC4PoliceSimulator.h"

extern SC4Percentage gNoPercentage_00B49B64;

#pragma code_seg(".text$006E0A40")
int64_t cSC4PoliceSimulator::GetJailCurrentUpkeepCost(cISC4Occupant *pJail)
{
	cISC4BudgetSimulator::BudgetItem item;
	int64_t cost = 0;
	SC4Percentage funding = gNoPercentage_00B49B64;
	if (budgetSimulator->GetBudgetItemForPurpose(pJail->AsPropertyHolder(), 0xea56768a, item))
	{
		cost = item.cost;
		funding = item.funding;
	}
	return (int64_t)(cost * funding.value);
}
#pragma code_seg()
