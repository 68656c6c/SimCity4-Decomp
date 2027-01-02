#include "cISC4BudgetSimulator.h"
#include "cISC4Occupant.h"
#include "cSC4PoliceSimulator.h"

#pragma code_seg(".text$006E0C50")
bool cSC4PoliceSimulator::ProtectionGetStationFunding(cISC4Occupant *station, int32_t *funding)
{
	cISCPropertyHolder *properties = station->AsPropertyHolder();
	if (funding)
	{
		cISC4BudgetSimulator::BudgetItem item;
		if (!budgetSimulator->GetBudgetItemForPurpose(properties, budgetPurpose, item))
			return false;
		*funding = (int32_t)item.cost;
	}
	return true;
}
#pragma code_seg()
