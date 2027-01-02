#include <algorithm>
#include "cISC4BudgetSimulator.h"
#include "cISC4DepartmentBudget.h"
#include "cISC4Occupant.h"
#include "cSC4ProtectionSimulator.h"

#pragma code_seg(".text$006F64F0")
void cSC4ProtectionSimulator::DoOccupantRemoved(cISC4Occupant *occupant)
{
	if (occupant->GetType() == 0x278128a0)
	{
		SC4OccupantList::iterator it = std::find(stations.begin(), stations.end(), occupant);
		if (it != stations.end())
		{
			stations.erase(it);
			cISC4BudgetSimulator::BudgetItem item;
			if (budgetSimulator->GetBudgetItemForPurpose(occupant->AsPropertyHolder(), budgetPurpose, item))
			{
				cISC4DepartmentBudget *department = budgetSimulator->GetDepartmentBudget(item.department);
				if (department)
					department->RemoveLocallyFundedObject(occupant->AsPropertyHolder(), budgetPurpose);
			}
			ProtectionEffect effect;
			ProtectionGetStationEffect(occupant, &effect);
			UpdateBothGridsByPosition(effect.x, effect.z, effect.radius);
			occupant->Release();
		}
	}
}
#pragma code_seg()
