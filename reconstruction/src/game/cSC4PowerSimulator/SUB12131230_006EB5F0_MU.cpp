#include "cISC4BudgetSimulator.h"
#include "cISC4Occupant.h"
#include "cSC4PowerSimulator.h"

extern cISC4BudgetSimulator *gBudgetSimulator_00B43D64;
extern SC4Percentage gFullPercentage_00B4A5B0;   // 100%

#pragma code_seg(".text$006EB5F0")
SC4Percentage cSC4PowerSimulator::GetCurrentPlantEfficiencyPercent(cISC4Occupant *occupant)
{
	SC4Percentage efficiency = gFullPercentage_00B4A5B0;
	if (occupant)
	{
		cISC4BudgetSimulator *budget = gBudgetSimulator_00B43D64;
		cISC4BudgetSimulator::BudgetItem item;
		if (budget->GetBudgetItemForPurpose(occupant->AsPropertyHolder(), 0xca58e540, item))
			efficiency.value = efficiencyCurve.GetOutputValue(item.funding.value * 100.0f) * 0.01f;
		efficiency.value *= GetCurrentPlantConditionPercent(occupant).value;
	}
	return efficiency;
}
#pragma code_seg()
