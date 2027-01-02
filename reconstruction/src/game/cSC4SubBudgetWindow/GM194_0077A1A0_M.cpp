#include "cIGZWin.h"
#include "cISC4City.h"
#include "cISC4NeighborDeal.h"
#include "cISC4NeighborsSimulator.h"
#include "cISC4Simulator.h"
#include "cSC4SubBudgetWindow.h"

extern cISC4City *DAT_00b43cec;
extern cISC4Simulator *gSimulator;   // 0x00B43D5C

#pragma code_seg(".text$0077A1A0")
bool cSC4SubBudgetWindow::DestroySubBudgetWindow()
{
	if (mBudgetKind == 2)
	{
		cISC4NeighborsSimulator *neighbors = DAT_00b43cec->GetNeighborsSimulator();
		for (uint32_t i = 0; i < mDeals.size(); i++)
		{
			cRZAutoRefCount<cISC4NeighborDeal> deal(mDeals[i].deal);
			if (deal->GetFlags() & 1)
				deal->Cancel();
		}
		neighbors->SetUIDisableFlag(false);
		neighbors->MarkDealsDirty();
	}
	gSimulator->HiddenResume();
	if (mWindow)
		return end_dialog(mWindow, 0x42b7c353);
	return true;
}
#pragma code_seg()
