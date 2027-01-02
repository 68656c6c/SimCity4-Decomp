#include "cISC4BudgetSimulator.h"
#include "cISC4LineItem.h"
#include "cISC4Occupant.h"
#include "cSC4PollutionSimulator.h"

extern cISC4BudgetSimulator *gBudgetSimulator_00B43D64;

#pragma code_seg(".text$006E4100")
// Brings the maintenance cost of each occupant into its budget item and the difference into the line of the budget.
void cSC4PollutionSimulator::CalcMaintenanceCosts(tOccupantList &occupants)
{
	int64_t cost;
	tOccupantList::iterator end = occupants.end();
	for (tOccupantList::iterator it = occupants.begin(); it != end; ++it)
	{
		cISCPropertyHolder *holder = (*it)->AsPropertyHolder();
		cost = 0;
		if (CalcOccupantMaintenanceCost(*it, cost))
		{
			cISC4BudgetSimulator *budget = gBudgetSimulator_00B43D64;
			cISC4BudgetSimulator::BudgetItem item;
			if (budget->GetBudgetItemForPurpose(holder, 0xca58edc7, item))
			{
				if (cost != item.cost)
				{
					cISC4LineItem *line = budget->GetLineItemFromBudgetItem(item);
					if (line)
					{
						line->AddToFullExpenses(cost - item.cost);
						budget->ChangeBudgetItemCost(holder, item.index, cost);
					}
				}
			}
		}
	}
}
#pragma code_seg()
