#include "cISC4BudgetSimulator.h"
#include "cISC4DepartmentBudget.h"
#include "cISC4Occupant.h"
#include "cSC4PowerSimulator.h"

extern cISC4BudgetSimulator *gBudgetSimulator_00B43D64;

#pragma code_seg(".text$006EB580")
bool cSC4PowerSimulator::SetPowerPlantFundingPercentage(cISC4Occupant *occupant, const SC4Percentage &fundingPercentage)
{
	cISC4BudgetSimulator::BudgetItem item;
	cISC4BudgetSimulator *budget = gBudgetSimulator_00B43D64;
	cISCPropertyHolder *properties = occupant->AsPropertyHolder();
	if (budget->GetBudgetItemForPurpose(properties, 0xca58e540, item))
	{
		cISC4DepartmentBudget *department = budget->GetDepartmentBudget(item.department);
		if (department)
		{
			department->SetLocalFundingPercent(properties, const_cast<SC4Percentage *>(&fundingPercentage), 0xca58e540);
			return true;
		}
	}
	return false;
}
#pragma code_seg()
