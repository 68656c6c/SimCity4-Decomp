#include "cISC4BudgetSimulator.h"
#include "cISC4Occupant.h"
#include "cSC4FireProtectionSimulator.h"

#pragma code_seg(".text$006E08D0")
bool cSC4FireProtectionSimulator::GetStationFunding(cISC4Occupant *pStation, int32_t *pFunding, SC4Percentage *pFundingPercent) const
{
	cISC4BudgetSimulator::BudgetItem item;
	if (!budgetSimulator->GetBudgetItemForPurpose(pStation->AsPropertyHolder(), budgetPurpose, item))
		return false;
	if (pFundingPercent)
		*pFundingPercent = item.funding;
	if (pFunding)
		*pFunding = (int32_t)item.cost;
	return true;
}
#pragma code_seg()
