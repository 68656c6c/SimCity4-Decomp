#include "cISC4DepartmentBudget.h"
#include "cSC4PowerSimulator.h"

#pragma code_seg(".text$006EB180")
SC4Percentage *cSC4PowerSimulator::GetFundingPercent()
{
	return departmentBudget->GetFundingPercentage();
}
#pragma code_seg()
