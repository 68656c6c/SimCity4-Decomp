#include "cISC4BudgetSimulator.h"
#include "cISC4DepartmentBudget.h"
#include "cISC4Lot.h"
#include "cISC4LotManager.h"
#include "cISC4Occupant.h"
#include "cSC4FireProtectionSimulator.h"

extern cISC4LotManager *gLotManager_00B43D08;
extern SC4Percentage gFullPercentage_00B0D28C;

#pragma code_seg(".text$006AD430")
SC4Percentage cSC4FireProtectionSimulator::GetStationEfficiency(cISC4Occupant *pStation)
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
			funding = gFullPercentage_00B0D28C;
	}
	float efficiency = efficiencyCurve.GetOutputValue(funding.value * 100.0f) * 0.01f;
	cISC4Lot *lot = gLotManager_00B43D08->GetOccupantLot(pStation);
	if (lot && !lot->HasRoadAccess())
		efficiency *= noRoadAccessFactor;
	if (IsStationOnStrike(pStation))
		efficiency *= strikeEfficiencyFactor;
	return efficiency;
}
#pragma code_seg()
