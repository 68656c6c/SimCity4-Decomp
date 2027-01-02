#include "cISC4BudgetSimulator.h"
#include "cISC4Occupant.h"
#include "cSC4FireProtectionSimulator.h"

#pragma code_seg(".text$006AD6B0")
bool cSC4FireProtectionSimulator::ProtectionGetStationFunding(cISC4Occupant *station, int32_t *funding)
{
	station->AsPropertyHolder();   // the result is not used
	if (funding)
	{
		cISC4BudgetSimulator::BudgetItem item;
		if (!budgetSimulator->GetBudgetItemForPurpose(station->AsPropertyHolder(), budgetPurpose, item))
			return false;
		*funding = (int32_t)item.cost;
	}
	return true;
}
#pragma code_seg()
