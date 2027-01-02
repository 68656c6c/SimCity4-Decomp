#include "cISC4NeighborDeal.h"
#include "cSC4SubBudgetWindow.h"

#pragma code_seg(".text$0077AB40")
void cSC4SubBudgetWindow::RestoreDeals()
{
	for (uint32_t i = 0; i < mDeals.size(); i++)
	{
		cRZAutoRefCount<cISC4NeighborDeal> deal(mDeals[i].deal);
		if (deal->GetFlags() & 2)
		{
			if (deal->GetLastAmount())
			{
				deal->SetAmount(deal->GetLastAmount());
				deal->SetIncAmount(deal->GetLastIncAmount());
			}
			else
			{
				deal->Cancel();
				deal->SetLastAmount(0);
				deal->SetLastIncAmount(0);
			}
		}
		if (deal->GetFlags() & 4)
		{
			if (deal->GetLastAmount())
			{
				deal->Activate();
				deal->SetAmount(deal->GetLastAmount());
				deal->SetIncAmount(deal->GetLastIncAmount());
			}
		}
	}
}
#pragma code_seg()
