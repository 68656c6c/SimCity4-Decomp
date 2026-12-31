#include <string>
#include <vector>
#include "cRZString.h"
#include "cIGZWinBtn.h"
#include "cIGZWin.h"
#include "cIGZWinText.h"
#include "cISC4Ordinance.h"
#include "cISC4OrdinanceSimulator.h"

struct cSC4OrdinanceRowFlags_0077ADA0 { bool available; bool enabled; };
extern cISC4OrdinanceSimulator* DAT_00b43d90_0077ADA0;
void FormatMoney_0077ADA0(__int64 value, cRZString& out);   // 0x005F9AB0

class cSC4SubBudgetWindow_0077ADA0
{
public:
	void* vtable;                            // 0x00
	char pad_0x04[0x0c];
	cIGZWin* win;                            // 0x10
	char pad_0x14[0x60];
	std::vector<uint32_t> rowItems;          // 0x74, ordinance index of every visible row
	int height;                              // 0x80
	int width;                               // 0x84
	int rowHeight;                           // 0x88
	int pad_0x8c;
	__int64 total;                           // 0x90
	int incomeY;                             // 0x98
	int expenseY;                            // 0x9c
	uint32_t ordinanceCount;                 // 0xa0
	uint32_t* ordinanceIDs;                  // 0xa4
	cSC4OrdinanceRowFlags_0077ADA0* ordinanceFlags;   // 0xa8
	int pad_0xac;
	__int64 costScale;                       // 0xb0
	char pad_0xb8[0x64];
	uint32_t incomeScroll;                   // 0x11c
	uint32_t expenseScroll;                  // 0x120
	uint32_t incomeRows;                     // 0x124
	uint32_t expenseRows;                    // 0x128

	void updateOrdinanceBudget(cIGZWin* buttons);
};
#pragma code_seg(".text$0077ADA0")
// fills the income and the expense ordinance list, nine rows each from the scroll position, and their totals
void cSC4SubBudgetWindow_0077ADA0::updateOrdinanceBudget(cIGZWin* buttons)
{
	uint32_t buttonID = 300;
	uint32_t labelID = 500;
	cISC4OrdinanceSimulator* simulator = DAT_00b43d90_0077ADA0;
	cRZString text;
	uint32_t shown;
	uint32_t index;
	unsigned long i;   // not the element type of rowItems: push_back copies it to a temporary

	simulator->GetOrdinanceAvailableArray(ordinanceIDs, ordinanceCount);
	uint32_t id = 0xabcde01;
	rowItems.clear();

	if (incomeRows != 0)
	{
		total = 0;
		id += 2;
		shown = 0;
		index = 0;
		for (i = 0; i < ordinanceCount; i++)
		{
			__int64 cost = simulator->GetOrdinanceByID(ordinanceIDs[i])->GetCurrentMonthlyIncome();
			if (simulator->GetOrdinanceByID(ordinanceIDs[i])->IsIncomeOrdinance())
			{
				if (index >= incomeScroll && shown < 9)
				{
					// fetched before the label window is looked up
					cISC4Ordinance* ordinance = simulator->GetOrdinanceByID(ordinanceIDs[i]);
					win->GetChildWindowFromIDRecursive(id++)->SetCaption(*ordinance->GetName());
					if (ordinanceFlags[i].enabled)
					{
						FormatMoney_0077ADA0(cost * costScale, text);
						total += cost * costScale;
						cIGZWinBtn* button;
						if (buttons->GetChildWindowFromIDRecursive(buttonID)->QueryInterface(0x8810, (void**)&button))
						{
							button->SetChecked(true);
							button->Release();
							button = 0;
						}
					}
					else
					{
						text.erase();
						cIGZWinBtn* button;
						if (buttons->GetChildWindowFromIDRecursive(buttonID)->QueryInterface(0x8810, (void**)&button))
						{
							button->SetChecked(false);
							button->Release();
							button = 0;
						}
					}
					win->GetChildWindowFromIDRecursive(id++)->SetCaption(text);
					rowItems.push_back(i);
					buttonID++;
					labelID++;
					incomeY += rowHeight;
				}
				else if (ordinanceFlags[i].enabled)
					total += cost * costScale;
				if (shown < 9 && index >= incomeScroll)
					shown++;
				index++;
			}
		}
		if (incomeRows >= 9)
		{
			if (shown < 9)
			{
				win->GetChildWindowFromIDRecursive(id++)->SetCaption(cRZString());
				win->GetChildWindowFromIDRecursive(id++)->SetCaption(cRZString());
				buttons->GetChildWindowFromIDRecursive(buttonID++)->SetFlag(1, false);
				buttons->GetChildWindowFromIDRecursive(labelID++)->SetFlag(1, false);
			}
			else
			{
				buttons->GetChildWindowFromIDRecursive(buttonID - 1)->SetFlag(1, true);
				buttons->GetChildWindowFromIDRecursive(labelID - 1)->SetFlag(1, true);
			}
		}
		id++;
		FormatMoney_0077ADA0(total, text);
		cIGZWinText* totalText = 0;
		if (win->GetChildWindowFromIDRecursive(id++)->QueryInterface(0x212cdc1f, (void**)&totalText))
		{
			totalText->SetCaption(text);
			totalText->Release();
		}
	}

	if (expenseRows != 0)
	{
		id += 2;
		total = 0;
		shown = 0;
		index = 0;
		for (i = 0; i < ordinanceCount; i++)
		{
			__int64 cost = simulator->GetOrdinanceByID(ordinanceIDs[i])->GetCurrentMonthlyIncome();
			if (!simulator->GetOrdinanceByID(ordinanceIDs[i])->IsIncomeOrdinance())
			{
				if (index >= expenseScroll && shown < 9)
				{
					cIGZWinText* label = 0;
					if (win->GetChildWindowFromIDRecursive(id++)->QueryInterface(0x212cdc1f, (void**)&label))
					{
						label->SetCaption(*simulator->GetOrdinanceByID(ordinanceIDs[i])->GetName());
						label->Release();
						label = 0;
					}
					cIGZWinBtn* button;
					if (buttons->GetChildWindowFromIDRecursive(buttonID)->QueryInterface(0x8810, (void**)&button))
					{
						if (ordinanceFlags[i].enabled)
						{
							FormatMoney_0077ADA0(-(cost * costScale), text);
							total -= cost * costScale;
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
					if (win->GetChildWindowFromIDRecursive(id++)->QueryInterface(0x212cdc1f, (void**)&label))
					{
						label->SetCaption(text);
						label->Release();
						label = 0;
					}
					rowItems.push_back(i);
					buttonID++;
					labelID++;
					expenseY += rowHeight;
				}
				else if (ordinanceFlags[i].enabled)
					total -= cost * costScale;
				if (shown < 9 && index >= expenseScroll)
					shown++;
				index++;
			}
		}
		if (expenseRows >= 9)
		{
			if (shown < 9)
			{
				win->GetChildWindowFromIDRecursive(id++)->SetCaption(cRZString());
				win->GetChildWindowFromIDRecursive(id++)->SetCaption(cRZString());
				buttons->GetChildWindowFromIDRecursive(buttonID++)->SetFlag(1, false);
				buttons->GetChildWindowFromIDRecursive(labelID++)->SetFlag(1, false);
			}
			else
			{
				buttons->GetChildWindowFromIDRecursive(buttonID - 1)->SetFlag(1, true);
				buttons->GetChildWindowFromIDRecursive(labelID - 1)->SetFlag(1, true);
			}
		}
		FormatMoney_0077ADA0(total, text);
		cIGZWinText* totalText = 0;
		if (win->GetChildWindowFromIDRecursive(++id)->QueryInterface(0x212cdc1f, (void**)&totalText))
		{
			totalText->SetCaption(text);
			totalText->Release();
		}
	}
}
#pragma code_seg()
