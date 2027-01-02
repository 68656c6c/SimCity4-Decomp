#include "cIGZWin.h"
#include "cISC4DepartmentBudget.h"
#include "cISC4NeighborDeal.h"
#include "cISCPropertyHolder.h"
#include "cSC4SubBudgetWindow.h"

#pragma code_seg(".text$0077E440")
bool cSC4SubBudgetWindow::on_shutdown(cIGZWin *window)
{
	if (mInitialized)
	{
		mInitialized = false;
		mSliders.clear();
		mStartFundings.clear();
		mStartIndividual.clear();
		mCombos.clear();
		mActiveDeals.clear();
		mDeals.clear();
		mRowOrdinances.clear();
		if (mOrdinanceIDs)
			delete[] mOrdinanceIDs;
		if (mOrdinanceStates)
			delete[] mOrdinanceStates;
		mOrdinanceIDs = 0;
		AddRef();
		mWindow = 0;
		mContentWindow = 0;
		Release();
	}
	return true;
}
#pragma code_seg()
