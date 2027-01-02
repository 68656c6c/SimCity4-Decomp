#include "cISC4DepartmentBudget.h"
#include "cISCPropertyHolder.h"
#include "cSC4SubBudgetWindow.h"

#pragma code_seg(".text$0077C5E0")
void cSC4SubBudgetWindow::RestoreStartSettings(cIGZWin *window)
{
	if (mDepartmentID)
	{
		std::vector<IndividualRestoreInfo>::iterator end = mStartIndividual.end();
		for (std::vector<IndividualRestoreInfo>::iterator item = mStartIndividual.begin(); item != end; item++)
		{
			SetOccupantFundingLevel(item->building, false, item->staffFunding);
			SetOccupantFundingLevel(item->building, true, item->equipmentFunding);
		}
	}
	else
	{
		for (uint32_t i = 0; i < mStartFundings.size(); i++)
			mStartFundings[i].department->SetFundingPercentage(mStartFundings[i].funding, 0);
	}
}
#pragma code_seg()
