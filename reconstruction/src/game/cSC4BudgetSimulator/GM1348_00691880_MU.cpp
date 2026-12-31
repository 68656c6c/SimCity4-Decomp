#include "cSC4BudgetSimulator.h"

#pragma code_seg(".text$00691880")
bool cSC4BudgetSimulator::GetBudgetItemForPurpose(cISCPropertyHolder *holder, uint32_t purpose, BudgetItem &item)
{
	std::vector<BudgetItem> items;
	if (GetBudgetItemInfo(holder, items))
	{
		for (std::vector<BudgetItem>::iterator it = items.begin(); it != items.end(); ++it)
		{
			if (it->purpose == purpose)
			{
				item = *it;
				return true;
			}
		}
	}
	return false;
}
#pragma code_seg()
