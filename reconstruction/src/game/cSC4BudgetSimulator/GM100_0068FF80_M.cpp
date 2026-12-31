#include "cSC4BudgetSimulator.h"
#include "cISC4DepartmentBudget.h"

#pragma code_seg(".text$0068FF80")
cISC4LineItem *cSC4BudgetSimulator::GetLineItemFromBudgetItem(BudgetItem &item)
{
	cISC4DepartmentBudget *department = GetDepartmentBudget(item.department);
	if (department)
		return department->GetLineItem(item.lineItem);
	return 0;
}
#pragma code_seg()
