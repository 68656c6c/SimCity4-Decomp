#include "cIGZWin.h"
#include "cIGZWinBtn.h"
#include "cIGZWinText.h"
#include "cISC4Ordinance.h"
#include "cISC4OrdinanceSimulator.h"
#include "cSC4SubBudgetWindow.h"

extern cISC4OrdinanceSimulator *DAT_00b43d90_0077ADA0;
void FormatMoney_0077ADA0(int64_t value, cRZString &out);   // 0x005F9AB0

#pragma code_seg(".text$0077ADA0")
// fills the income and the expense ordinance list, nine rows each from the scroll position, and their totals
void cSC4SubBudgetWindow::updateOrdinanceBudget(cIGZWin *window)
{
	uint32_t buttonID = 300;
	uint32_t infoButtonID = 500;
	cISC4OrdinanceSimulator *simulator = DAT_00b43d90_0077ADA0;
	cRZString text;
	uint32_t shown;
	uint32_t index;
	unsigned long i;   // not the element type of mRowOrdinances: push_back copies it to a temporary

	simulator->GetOrdinanceAvailableArray(mOrdinanceIDs, mOrdinanceCount);
	uint32_t id = 0xabcde01;
	mRowOrdinances.clear();

	if (mIncomeRows != 0)
	{
		mTotal = 0;
		id += 2;
		shown = 0;
		index = 0;
		for (i = 0; i < mOrdinanceCount; i++)
		{
			int64_t income = simulator->GetOrdinanceByID(mOrdinanceIDs[i])->GetCurrentMonthlyIncome();
			if (simulator->GetOrdinanceByID(mOrdinanceIDs[i])->IsIncomeOrdinance())
			{
				if (index >= mIncomeScroll && shown < 9)
				{
					// fetched before the label window is looked up
					cISC4Ordinance *ordinance = simulator->GetOrdinanceByID(mOrdinanceIDs[i]);
					mContentWindow->GetChildWindowFromIDRecursive(id++)->SetCaption(*ordinance->GetName());
					if (mOrdinanceStates[i].on)
					{
						FormatMoney_0077ADA0(income * mPeriodFactor, text);
						mTotal += income * mPeriodFactor;
						cIGZWinBtn *button;
						if (window->GetChildWindowFromIDRecursive(buttonID)->QueryInterface(0x8810, (void**)&button))
						{
							button->SetChecked(true);
							button->Release();
							button = 0;
						}
					}
					else
					{
						text.erase();
						cIGZWinBtn *button;
						if (window->GetChildWindowFromIDRecursive(buttonID)->QueryInterface(0x8810, (void**)&button))
						{
							button->SetChecked(false);
							button->Release();
							button = 0;
						}
					}
					mContentWindow->GetChildWindowFromIDRecursive(id++)->SetCaption(text);
					mRowOrdinances.push_back(i);
					buttonID++;
					infoButtonID++;
					mIncomeY += mRowHeight;
				}
				else if (mOrdinanceStates[i].on)
					mTotal += income * mPeriodFactor;
				if (shown < 9 && index >= mIncomeScroll)
					shown++;
				index++;
			}
		}
		if (mIncomeRows >= 9)
		{
			if (shown < 9)
			{
				mContentWindow->GetChildWindowFromIDRecursive(id++)->SetCaption(cRZString());
				mContentWindow->GetChildWindowFromIDRecursive(id++)->SetCaption(cRZString());
				window->GetChildWindowFromIDRecursive(buttonID++)->SetFlag(1, false);
				window->GetChildWindowFromIDRecursive(infoButtonID++)->SetFlag(1, false);
			}
			else
			{
				window->GetChildWindowFromIDRecursive(buttonID - 1)->SetFlag(1, true);
				window->GetChildWindowFromIDRecursive(infoButtonID - 1)->SetFlag(1, true);
			}
		}
		id++;
		FormatMoney_0077ADA0(mTotal, text);
		cIGZWinText *totalText = 0;
		if (mContentWindow->GetChildWindowFromIDRecursive(id++)->QueryInterface(0x212cdc1f, (void**)&totalText))
		{
			totalText->SetCaption(text);
			totalText->Release();
		}
	}

	if (mExpenseRows != 0)
	{
		id += 2;
		mTotal = 0;
		shown = 0;
		index = 0;
		for (i = 0; i < mOrdinanceCount; i++)
		{
			int64_t income = simulator->GetOrdinanceByID(mOrdinanceIDs[i])->GetCurrentMonthlyIncome();
			if (!simulator->GetOrdinanceByID(mOrdinanceIDs[i])->IsIncomeOrdinance())
			{
				if (index >= mExpenseScroll && shown < 9)
				{
					cIGZWinText *label = 0;
					if (mContentWindow->GetChildWindowFromIDRecursive(id++)->QueryInterface(0x212cdc1f, (void**)&label))
					{
						label->SetCaption(*simulator->GetOrdinanceByID(mOrdinanceIDs[i])->GetName());
						label->Release();
						label = 0;
					}
					cIGZWinBtn *button;
					if (window->GetChildWindowFromIDRecursive(buttonID)->QueryInterface(0x8810, (void**)&button))
					{
						if (mOrdinanceStates[i].on)
						{
							FormatMoney_0077ADA0(-(income * mPeriodFactor), text);
							mTotal -= income * mPeriodFactor;
							button->SetChecked(true);
						}
						else
						{
							text.erase();
							button->SetChecked(false);
						}
						button->Release();
						button = 0;
					}
					if (mContentWindow->GetChildWindowFromIDRecursive(id++)->QueryInterface(0x212cdc1f, (void**)&label))
					{
						label->SetCaption(text);
						label->Release();
						label = 0;
					}
					mRowOrdinances.push_back(i);
					buttonID++;
					infoButtonID++;
					mExpenseY += mRowHeight;
				}
				else if (mOrdinanceStates[i].on)
					mTotal -= income * mPeriodFactor;
				if (shown < 9 && index >= mExpenseScroll)
					shown++;
				index++;
			}
		}
		if (mExpenseRows >= 9)
		{
			if (shown < 9)
			{
				mContentWindow->GetChildWindowFromIDRecursive(id++)->SetCaption(cRZString());
				mContentWindow->GetChildWindowFromIDRecursive(id++)->SetCaption(cRZString());
				window->GetChildWindowFromIDRecursive(buttonID++)->SetFlag(1, false);
				window->GetChildWindowFromIDRecursive(infoButtonID++)->SetFlag(1, false);
			}
			else
			{
				window->GetChildWindowFromIDRecursive(buttonID - 1)->SetFlag(1, true);
				window->GetChildWindowFromIDRecursive(infoButtonID - 1)->SetFlag(1, true);
			}
		}
		FormatMoney_0077ADA0(mTotal, text);
		cIGZWinText *totalText = 0;
		if (mContentWindow->GetChildWindowFromIDRecursive(++id)->QueryInterface(0x212cdc1f, (void**)&totalText))
		{
			totalText->SetCaption(text);
			totalText->Release();
		}
	}
}
#pragma code_seg()
