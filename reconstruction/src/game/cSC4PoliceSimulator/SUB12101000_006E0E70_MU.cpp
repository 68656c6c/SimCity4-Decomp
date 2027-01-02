#include "cISC4BudgetSimulator.h"
#include "cISC4DepartmentBudget.h"
#include "cISC4Occupant.h"
#include "cSC4PoliceSimulator.h"

extern SC4Percentage gFullPercentage_00B0D3FC;

#pragma code_seg(".text$006E0E70")
SC4Percentage cSC4PoliceSimulator::GetStationEfficiency(cISC4Occupant *pStation)
{
	cISCPropertyHolder *properties = pStation->AsPropertyHolder();
	cISC4BudgetSimulator::BudgetItem item;
	SC4Percentage funding;
	if (budgetSimulator->GetBudgetItemForPurpose(properties, budgetPurpose, item))
	{
		cISC4DepartmentBudget *department = budgetSimulator->GetDepartmentBudget(item.department);
		if (department)
		{
			if (department->IsLocallyFundedObjectInDepartment(properties, budgetPurpose))
				funding = item.funding;
			else
				funding = *department->GetFundingPercentage();
		}
		else
			funding = gFullPercentage_00B0D3FC;
	}
	float response = efficiencyCurve.GetOutputValue(funding.value * 100.0f);
	SC4Percentage efficiency = response * 0.01f;
	if (IsStationOnStrike(pStation))
		efficiency.value *= strikeEfficiencyFactor.value;
	return efficiency;
}
#pragma code_seg()
