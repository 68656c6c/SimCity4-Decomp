// codegen-only: no vtable store for the root interface, plain form tested (4541 B)
#define GZ_UNKNOWN_NOVTABLE
#include "cIGZWin.h"
#include "cIGZWinBtn.h"
#include "cISC4Ordinance.h"
#include "cISC4OrdinanceSimulator.h"
#include "cSC4SubBudgetWindow.h"
#include "cSLString.h"

extern cISC4OrdinanceSimulator *gOrdinanceSimulator;   // 0x00B43D90
void FormatMoney_0077C660(int64_t amount, cRZString &out);   // 0x005F9AB0

#pragma code_seg(".text$0077C660")
void cSC4SubBudgetWindow::initOrdinanceBudget(cIGZWin *window)
{
	uint32_t buttonID = 300;
	uint32_t infoButtonID = 500;
	uint32_t id = 0xabcde00;
	cRZString text;
	cISC4OrdinanceSimulator *simulator = gOrdinanceSimulator;
	long i;   // not the element type of mRowOrdinances: push_back copies it to a temporary (as in 0x0077ADA0)

	mOrdinanceCount = simulator->GetOrdinanceAvailableCount();
	mOrdinanceIDs = new uint32_t[mOrdinanceCount];
	mOrdinanceStates = new OrdinanceState[mOrdinanceCount];
	simulator->GetOrdinanceAvailableArray(mOrdinanceIDs, mOrdinanceCount);
	for (i = 0; i < mOrdinanceCount; i++)
	{
		simulator->GetOrdinanceByID(mOrdinanceIDs[i])->GetCurrentMonthlyIncome();
		if (simulator->GetOrdinanceByID(mOrdinanceIDs[i])->IsIncomeOrdinance())
			mIncomeRows++;
		else
			mExpenseRows++;
		mOrdinanceStates[i].startOn = simulator->IsOrdinanceOn(mOrdinanceIDs[i]);
		mOrdinanceStates[i].on = simulator->IsOrdinanceOn(mOrdinanceIDs[i]);
	}
	uint32_t incomeShown = mIncomeRows;
	uint32_t expenseShown = mExpenseRows;
	if (mIncomeRows == 0 && mExpenseRows == 0)
	{
		cSLString title(0x6a3ff01c, 0x8a579f31, 1);
		cSLString message(0x6a3ff01c, 0x0a5cb1a1, 1);
		SetEmptyWindow(window, title, message);
		return;
	}
	if (incomeShown > 9)
		incomeShown = 9;
	if (expenseShown > 9)
		expenseShown = 9;
	SetupWindow(window, incomeShown, expenseShown);
	mRowOrdinances.clear();
	cRZString title = cSLString(0x6a3ff01c, 0x8a579f31, 1);
	add_text(mContentWindow, id++, 0x14, 8, title, 0, 0x4a809916, 0x44, 0x55, 0x66);
	int incomeTop = mIncomeY;
	int expenseTop = mExpenseY;
	uint32_t shown;
	if (mIncomeRows != 0)
	{
		mTotal = 0;
		add_text(mContentWindow, id++, 0x12, incomeTop - mRowHeight - 2, mIncomeLabel, 0, 0xea85d304, 0x44, 0x55, 0x66);
		add_text(mContentWindow, id++, mWidth - 0x26, mIncomeY - mRowHeight - 2, mIncomeValueLabel, 6, 0xea85d304, 0x44, 0x55, 0x66);
		shown = 0;
		for (i = 0; i < mOrdinanceCount; i++)
		{
			int64_t income = simulator->GetOrdinanceByID(mOrdinanceIDs[i])->GetCurrentMonthlyIncome();
			if (simulator->GetOrdinanceByID(mOrdinanceIDs[i])->IsIncomeOrdinance())
			{
				if (shown < 9)
				{
					add_image_button1(window, buttonID, 0x12, mIncomeY, 0x144161ea, 0, mOrdinanceStates[i].on);
					mRowOrdinances.push_back(i);
					buttonID++;
					add_image_button2(window, infoButtonID, 0x22, mIncomeY, 0x140155b7, 0, false);
					window->GetChildWindowFromIDRecursive(infoButtonID)->SetNotificationTarget(window);
					cIGZWinBtn *button;
					if (window->GetChildWindowFromIDRecursive(infoButtonID++)->QueryInterface(0x8810, (void**)&button))
					{
						button->SetTipText(cRZString(cSLString(0x6a231eaa, 0xaa8713ea, 1)));
						button->SetSoundID(0, 0x2a5c322b);
						button->Release();
						button = 0;
					}
					add_text(mContentWindow, id++, 0x44, mIncomeY, *simulator->GetOrdinanceByID(mOrdinanceIDs[i])->GetName(), 0, 0xea85d305, 0x44, 0x55, 0x66);
					if (mOrdinanceStates[i].on)
					{
						FormatMoney_0077C660(mPeriodFactor * income, text);
						mTotal += mPeriodFactor * income;
					}
					else
					{
						text.erase();
					}
					add_text(mContentWindow, id++, mWidth - 0x26, mIncomeY, text, 6, 0xea85d305, 0, 0x66, 0);
					mIncomeY += mRowHeight;
				}
				else if (mOrdinanceStates[i].on)
				{
					mTotal += mPeriodFactor * income;
				}
				if (shown < 9)
					shown++;
			}
		}
		if (!(incomeShown & 1))
			mIncomeY += mRowHeight;
		add_text(mContentWindow, id++, 0x96, mIncomeY, mTotalLabel, 0, 0xea85d304, 0x44, 0x55, 0x66);
		FormatMoney_0077C660(mTotal, text);
		add_text(mContentWindow, id++, mWidth - 0x26, mIncomeY, text, 6, 0xea85d304, 0, 0x66, 0);
	}
	shown = 0;
	if (mExpenseRows != 0)
	{
		mTotal = 0;
		add_text(mContentWindow, id++, 0x12, mExpenseY - mRowHeight - 2, mExpenseLabel, 0, 0xaa0f4a9e, 0x44, 0x55, 0x66);
		add_text(mContentWindow, id++, mWidth - 0x26, mExpenseY - mRowHeight - 2, mExpenseValueLabel, 6, 0xaa0f4a9e, 0x44, 0x55, 0x66);
		for (i = 0; i < mOrdinanceCount; i++)
		{
			int64_t income = simulator->GetOrdinanceByID(mOrdinanceIDs[i])->GetCurrentMonthlyIncome();
			if (!simulator->GetOrdinanceByID(mOrdinanceIDs[i])->IsIncomeOrdinance())
			{
				if (shown < 9)
				{
					add_image_button1(window, buttonID, 0x12, mExpenseY, 0x144161ea, 0, mOrdinanceStates[i].on);
					mRowOrdinances.push_back(i);
					buttonID++;
					add_image_button2(window, infoButtonID, 0x22, mExpenseY, 0x140155b7, 0, false);
					window->GetChildWindowFromIDRecursive(infoButtonID)->SetNotificationTarget(window);
					cIGZWinBtn *button;
					if (window->GetChildWindowFromIDRecursive(infoButtonID++)->QueryInterface(0x8810, (void**)&button))
					{
						button->SetTipText(cRZString(cSLString(0x6a231eaa, 0xaa8713ea, 1)));
						button->SetSoundID(0, 0x2a5c322b);
						button->Release();
						button = 0;
					}
					add_text(mContentWindow, id++, 0x44, mExpenseY, *simulator->GetOrdinanceByID(mOrdinanceIDs[i])->GetName(), 0, 0xea85d305, 0x44, 0x55, 0x66);
					if (mOrdinanceStates[i].on)
					{
						FormatMoney_0077C660(-(mPeriodFactor * income), text);
						mTotal -= mPeriodFactor * income;
					}
					else
					{
						text.erase();
					}
					add_text(mContentWindow, id++, mWidth - 0x26, mExpenseY, text, 6, 0xea85d305, 0x77, 0, 0);
					mExpenseY += mRowHeight;
				}
				else if (mOrdinanceStates[i].on)
				{
					mTotal -= mPeriodFactor * income;
				}
				if (shown < 9)
					shown++;
			}
		}
		if (!(expenseShown & 1))
			mExpenseY += mRowHeight;
		add_text(mContentWindow, id++, 0x96, mExpenseY, mTotalLabel, 0, 0xea85d304, 0x44, 0x55, 0x66);
		FormatMoney_0077C660(mTotal, text);
		add_text(mContentWindow, id++, mWidth - 0x26, mExpenseY, text, 6, 0xea85d304, 0x77, 0, 0);
	}
	add_image_button2(window, 0xcd, 0xe, mHeight - 0x28, 0x144161eb, 0, true);
	window->GetChildWindowFromIDRecursive(0xcd)->SetSize(0xb4, 0x1e);
	window->GetChildWindowFromIDRecursive(0x1cd)->SetSize(0xb4, 0x1e);
	window->GetChildWindowFromIDRecursive(0xcd)->SetCaption(cRZString(cSLString(0x0a554ae8, 0x2a6cd8fd, 1)));
	window->GetChildWindowFromIDRecursive(0xcd)->SetNotificationTarget(window);
	add_image_button2(window, 0x6d, mWidth - 0xc3, mHeight - 0x28, 0x144161eb, 0, true);
	window->GetChildWindowFromIDRecursive(0x6d)->SetSize(0xb4, 0x1e);
	window->GetChildWindowFromIDRecursive(0x16d)->SetSize(0xb4, 0x1e);
	window->GetChildWindowFromIDRecursive(0x6d)->SetCaption(cRZString(cSLString(0x6a231eaa, 0x6a56b0bb, 1)));
	window->GetChildWindowFromIDRecursive(0x6d)->SetNotificationTarget(window);
	add_image_button2(window, 0x451, mWidth - 0x21, incomeTop + 4, 0x140155cb, 0, false);
	window->GetChildWindowFromIDRecursive(0x451)->SetNotificationTarget(window);
	add_image_button2(window, 0x452, mWidth - 0x21, incomeTop + mRowHeight * 8 + 4, 0x140155cc, 0, false);
	window->GetChildWindowFromIDRecursive(0x452)->SetNotificationTarget(window);
	add_image_button2(window, 0x453, mWidth - 0x21, expenseTop + 4, 0x140155cb, 0, false);
	window->GetChildWindowFromIDRecursive(0x453)->SetNotificationTarget(window);
	add_image_button2(window, 0x454, mWidth - 0x21, expenseTop + mRowHeight * 8 + 4, 0x140155cc, 0, false);
	window->GetChildWindowFromIDRecursive(0x454)->SetNotificationTarget(window);
	window->GetChildWindowFromIDRecursive(0x451)->SetFlag(1, false);
	if (mIncomeRows < 9)
		window->GetChildWindowFromIDRecursive(0x452)->SetFlag(1, false);
	window->GetChildWindowFromIDRecursive(0x453)->SetFlag(1, false);
	if (mExpenseRows < 9)
		window->GetChildWindowFromIDRecursive(0x454)->SetFlag(1, false);
}
#pragma code_seg()
