#include "cISC4BudgetSimulator.h"
#include "cISC4Occupant.h"
#include "cSC4ResidentialSimulator.h"

#pragma code_seg(".text$006F85F0")
SC4Percentage cSC4ResidentialSimulator::GetBaseStaffEfficiency(cISC4Occupant *occupant, bool isSchool)
{
	SC4Percentage staffFunding;
	SC4Percentage equipmentFunding;
	cISC4BudgetSimulator::BudgetItem item;
	GetOccupantFundingPercentages(occupant, staffFunding, equipmentFunding, isSchool);
	SC4Percentage efficiency = staffFunding;
	if (isSchool) {
		if (budgetSimulator->GetBudgetItemForPurpose(occupant->AsPropertyHolder(), 0xea5654b6, item))
		{
			float percent = education.staffEfficiency.GetOutputValue(staffFunding.value * 100.0f);
			efficiency.value = percent * 0.01f;
		}
	} else {
		if (budgetSimulator->GetBudgetItemForPurpose(occupant->AsPropertyHolder(), 0xca565486, item))
		{
			float percent = health.staffEfficiency.GetOutputValue(staffFunding.value * 100.0f);
			efficiency.value = percent * 0.01f;
		}
	}
	return efficiency;
}
#pragma code_seg()
