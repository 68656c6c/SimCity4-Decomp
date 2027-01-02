#include "cIGZCOM.h"
#include "cIGZWin.h"
#include "cIGZWinGen.h"
#include "cSC4SubBudgetWindow.h"

cIGZCOM *GZCOM();   // 0x0090DDF1

#pragma code_seg(".text$0077A960")
void cSC4SubBudgetWindow::SetupWindowIndiv(cIGZWin *window, uint32_t count)
{
	{ cIGZWin *parent = mContentWindow; mHeight += GetBudgetSegment(0x2bfeb0cf, 0, mHeight, parent); }
	if (count)
	{
		{ cIGZWin *parent = mContentWindow; mHeight += GetBudgetSegment(0x2bfeb0cb, 0, mHeight, parent); }
		mExpenseY = mHeight;
		for (count >>= 1; count > 0; count--)   // a picture has two rows
		{
			cIGZWin *parent = mContentWindow;
			mHeight += GetBudgetSegment(0x2bfeb0cc, 0, mHeight, parent);
		}
		{ cIGZWin *parent = mContentWindow; mHeight += GetBudgetSegment(0x2bfeb0cd, 0, mHeight, parent); }
	}
	{ cIGZWin *parent = mContentWindow; mHeight += GetBudgetSegment(0x2bfeb0ce, 0, mHeight, parent); }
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
