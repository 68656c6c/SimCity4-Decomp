#include "cISC4BudgetSimulator.h"
#include "cISC4Occupant.h"
#include "cSCPropertyHelp.h"
#include "cSC4ResidentialSimulator.h"

extern float gDefaultFundingRatio_006F7E80;                      // 0xB0D440

#pragma code_seg(".text$006F7E80")
bool cSC4ResidentialSimulator::GetHospitalQueryData(cISC4Occupant *occupant, void *queryData)
{
	tQueryData &data = *static_cast<tQueryData *>(queryData);
	cISCPropertyHolder *properties = occupant->AsPropertyHolder();
	uint32_t capacity;
	if (cSCPropertyHelp::GetPropertyValue(properties, 0x69220415, capacity))
	{
		cISC4BudgetSimulator::BudgetItem budget;
		float coverage;
		if (cSCPropertyHelp::GetPropertyValue(properties, 0x69220415, data.capacity) && cSCPropertyHelp::GetPropertyValue(properties, 0x49244b21, data.demand)
			&& cSCPropertyHelp::GetPropertyValue(properties, 0xc922015c, data.covered) && cSCPropertyHelp::GetPropertyValue(properties, 0x092453cb, coverage)
			&& budgetSimulator->GetBudgetItemForPurpose(properties, 0xca565486, budget))
		{
			data.grade = coverage;
			if (data.covered == 0xffffffff)
				data.covered = 0;
			data.capacityUnits = data.capacity / patientsPerDoctor;
			data.demandUnits = data.demand / patientsPerDoctor;
			data.staffExpenses = budget.cost;
			data.staffFunding = budget.funding;
			if (budgetSimulator->GetBudgetItemForPurpose(properties, 0xea56549e, budget))
			{
				data.equipmentExpenses = budget.cost;
				data.equipmentFunding = budget.funding;
			}
			else
			{
				data.equipmentExpenses = 0;
				data.equipmentFunding = gDefaultFundingRatio_006F7E80;
			}
			return true;
		}
	}
	return false;
}
#pragma code_seg()
