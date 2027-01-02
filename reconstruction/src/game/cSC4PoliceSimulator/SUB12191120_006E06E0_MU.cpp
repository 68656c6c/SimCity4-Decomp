#include "cISC4BudgetSimulator.h"
#include "cISC4DepartmentBudget.h"
#include "cSC4PoliceSimulator.h"

extern SC4Percentage gFullPercentage_00B0D3FC;

#pragma code_seg(".text$006E06E0")
SC4Percentage cSC4PoliceSimulator::CalculateJailEfficiency(cISCPropertyHolder *jail)
{
	SC4Percentage funding = gFullPercentage_00B0D3FC;
	cISC4BudgetSimulator::BudgetItem item;
	if (budgetSimulator->GetBudgetItemForPurpose(jail, 0xea56768a, item))
	{
		cISC4DepartmentBudget *department = budgetSimulator->GetDepartmentBudget(item.department);
		if (department)
		{
			if (department->IsLocallyFundedObjectInDepartment(jail, 0xea56768a))
				funding = item.funding;
			else
				funding = *department->GetFundingPercentage();
		}
	}
	float efficiency = jailEfficiencyCurve.GetOutputValue(funding.value * 100.0f);
	return efficiency * 0.01f;
}
#pragma code_seg()
