#include <algorithm>
#include "cISC4BudgetSimulator.h"
#include "cISC4DepartmentBudget.h"
#include "cISC4Occupant.h"
#include "cRZAutoRefCount.h"
#include "cSC4PowerSimulator.h"
#include "cSCPropertyHelp.h"

#pragma code_seg(".text$006EBA30")
// The plant with the least funding, and the one that is nearest to the end of its life.
void cSC4PowerSimulator::FindPowerPlants(cISC4Occupant **weakest, SC4Percentage &weakestFunding, cISC4Occupant **mostWorn, int32_t &mostWornPercent)
{
	cRZAutoRefCount<cISC4Occupant> weak;
	cRZAutoRefCount<cISC4Occupant> worn;
	float wear = 0.0f;
	SC4Percentage funding(2.0f);
	for (std::list<PowerPlantNode>::iterator it = powerPlants.begin(), end = powerPlants.end(); it != end; ++it)
	{
		cISCPropertyHolder *properties = it->plant->AsPropertyHolder();
		cISC4BudgetSimulator::BudgetItem item;
		if (budgetSimulator->GetBudgetItemForPurpose(properties, 0xca58e540, item) && departmentBudget->IsLocallyFundedObjectInDepartment(properties, 0xca58e540) && item.funding.value < funding.value)
		{
			weak = it->plant;
			funding = item.funding;
		}
		float age = 0.0f;
		float maxAge = 99.0f;
		float explosionAge = 99.0f;
		cSCPropertyHelp::GetPropertyValue(properties, 0xc910b4cf, age);
		cSCPropertyHelp::GetPropertyValue(properties, 0xea1cf221, maxAge);
		cSCPropertyHelp::GetPropertyValue(properties, 0xea1cf222, explosionAge);
		age /= std::max(explosionAge, maxAge);
		if (wear < age)
		{
			worn = it->plant;
			wear = age;
		}
	}
	if (worn && mostWorn)
	{
		*mostWorn = worn;
		worn->AddRef();
		mostWornPercent = (int32_t)(wear * 100.0f);
	}
	if (weak && weakest)
	{
		*weakest = weak;
		weak->AddRef();
		weakestFunding = funding;
	}
}
#pragma code_seg()
