#include "cISC4BudgetSimulator.h"
#include "cISC4DepartmentBudget.h"
#include "cISC4Occupant.h"
#include "cISCPropertyHolder.h"
#include "cSC4ResidentialSimulator.h"

#pragma code_seg(".text$006F8290")
void cSC4ResidentialSimulator::SetOccupantFundingPercentages(cISC4Occupant *occupant, const SC4Percentage &staffFunding, const SC4Percentage &equipmentFunding, bool isSchool)
{
	cISCPropertyHolder *holder = occupant->AsPropertyHolder();
	cISC4BudgetSimulator::BudgetItem item;
	uint32_t staffPurpose = isSchool ? 0xEA5654B6 : 0xCA565486;
	uint32_t equipmentPurpose = isSchool ? 0x4A5654BA : 0xEA56549E;
	if (budgetSimulator->GetBudgetItemForPurpose(holder, staffPurpose, item))
	{
		cISC4DepartmentBudget *budget = budgetSimulator->GetDepartmentBudget(item.department);
		if (!budget)
			return;
		budget->SetLocalFundingPercent(holder, const_cast<SC4Percentage *>(&staffFunding), staffPurpose);
		if (budgetSimulator->GetBudgetItemForPurpose(holder, equipmentPurpose, item))
		{
			budget = budgetSimulator->GetDepartmentBudget(item.department);
			if (!budget)
				return;
			budget->SetLocalFundingPercent(holder, const_cast<SC4Percentage *>(&equipmentFunding), equipmentPurpose);
		}
	}
	buildingsChanged = true;
}
#pragma code_seg()
