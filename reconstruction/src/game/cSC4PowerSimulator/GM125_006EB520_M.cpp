#include "cISC4BudgetSimulator.h"
#include "cISC4Occupant.h"
#include "cSC4PowerSimulator.h"

extern cISC4BudgetSimulator *gBudgetSimulator_00B43D64;

#pragma code_seg(".text$006EB520")
bool cSC4PowerSimulator::GetPowerPlantFundingPercentage(cISC4Occupant *occupant, SC4Percentage &fundingPercentage)
{
	cISC4BudgetSimulator::BudgetItem item;
	cISC4BudgetSimulator *budget = gBudgetSimulator_00B43D64;
	if (budget->GetBudgetItemForPurpose(occupant->AsPropertyHolder(), 0xca58e540, item))
	{
		fundingPercentage = item.funding;
		return true;
	}
	return false;
}
#pragma code_seg()
