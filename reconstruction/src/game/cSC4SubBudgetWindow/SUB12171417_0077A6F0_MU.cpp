#include "cIGZCOM.h"
#include "cIGZWin.h"
#include "cIGZWinGen.h"
#include "cSC4SubBudgetWindow.h"

cIGZCOM *GZCOM();   // 0x0090DDF1

#pragma code_seg(".text$0077A6F0")
void cSC4SubBudgetWindow::SetupWindowBig(cIGZWin *window, uint32_t incomeCount, uint32_t expenseCount)
{
	{ cIGZWin *parent = mContentWindow; mHeight += GetBudgetSegment(0x140155d0, 0, mHeight, parent); }
	if (incomeCount)
	{
		{ cIGZWin *parent = mContentWindow; mHeight += GetBudgetSegment(0x140155d1, 0, mHeight, parent); }
		mIncomeY = mHeight;
		for (incomeCount >>= 1; incomeCount > 0; incomeCount--)   // a picture has two rows
		{
			cIGZWin *parent = mContentWindow;
			mHeight += GetBudgetSegment(0x140155d2, 0, mHeight, parent);
		}
		{ cIGZWin *parent = mContentWindow; mHeight += GetBudgetSegment(0x140155d3, 0, mHeight, parent); }
	}
	if (expenseCount)
	{
		{ cIGZWin *parent = mContentWindow; mHeight += GetBudgetSegment(0x140155d4, 0, mHeight, parent); }
		mExpenseY = mHeight;
		for (expenseCount >>= 1; expenseCount > 0; expenseCount--)   // a picture has two rows
		{
			cIGZWin *parent = mContentWindow;
			mHeight += GetBudgetSegment(0x140155d5, 0, mHeight, parent);
		}
		{ cIGZWin *parent = mContentWindow; mHeight += GetBudgetSegment(0x140155d6, 0, mHeight, parent); }
	}
	{ cIGZWin *parent = mContentWindow; mHeight += GetBudgetSegment(0x140155d7, 0, mHeight, parent); }
	window->SetSize(mWidth, mHeight);
	window->GZWinMoveTo((window->GetParentWin()->GetW() - window->GetW()) / 2, (window->GetParentWin()->GetH() - window->GetH()) / 2);
	mContentWindow->SetSize(mWidth, mHeight);
	cRZAutoRefCount<cIGZWinGen> general;
	if (GZCOM()->GetClassObject(0x4386d516, 0x5386d516, general.AsPPVoid()))
	{
		uint32_t halfHeight = static_cast<uint32_t>(mHeight) >> 1;
		uint32_t halfWidth = static_cast<uint32_t>(mWidth) >> 1;
		general->SetGutters(halfWidth, halfHeight, halfWidth, halfHeight);
	}
}
#pragma code_seg()
