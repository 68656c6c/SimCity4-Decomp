#include "cISC4BudgetSimulator.h"
#include "cISC4DepartmentBudget.h"
#include "cISC4Occupant.h"
#include "cSC4FireProtectionSimulator.h"

#pragma code_seg(".text$006AD530")
bool cSC4FireProtectionSimulator::SetStationFunding(cISC4Occupant *pStation, const SC4Percentage &sFundingPercent)
{
	cISC4BudgetSimulator::BudgetItem item;
	if (!budgetSimulator->GetBudgetItemForPurpose(pStation->AsPropertyHolder(), budgetPurpose, item))
		return false;
	cISC4DepartmentBudget *department = budgetSimulator->GetDepartmentBudget(item.department);
	if (!department)
		return false;
	department->SetLocalFundingPercent(pStation->AsPropertyHolder(), const_cast<SC4Percentage *>(&sFundingPercent), budgetPurpose);
	return true;
}
#pragma code_seg()
