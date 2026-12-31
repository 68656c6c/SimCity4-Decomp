// codegen-only: no vtable store for the root interface, plain form tested (4541 B)
#define GZ_UNKNOWN_NOVTABLE
#include <string>
#include <vector>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cRZString.h"
#include "cSLString.h"
#include "cIGZWin.h"
#include "cIGZWinBtn.h"

namespace _STL
{
// codegen-only: the game's string range constructor (0x00408420) copies char by char, not with memmove as this configuration does; plain form tested (rel 0.502)
template <> struct _OKToMemCpy<char, char> { typedef __false_type _Type; static _Type _Ret() { return _Type(); } };
}

class cISC4Ordinance_0077C660
{
public:
	virtual bool QueryInterface(uint32_t riid, void** ppv);   // 0x00
	virtual uint32_t AddRef();   // 0x04
	virtual uint32_t Release();   // 0x08
	virtual void vfn_0x0c_0077C660();
	virtual void vfn_0x10_0077C660();
	virtual __int64 GetCurrentMonthlyIncome();   // 0x14
	virtual void vfn_0x18_0077C660();
	virtual const cRZString& GetName();   // 0x1c
	virtual void vfn_0x20_0077C660();
	virtual void vfn_0x24_0077C660();
	virtual void vfn_0x28_0077C660();
	virtual void vfn_0x2c_0077C660();
	virtual void vfn_0x30_0077C660();
	virtual void vfn_0x34_0077C660();
	virtual void vfn_0x38_0077C660();
	virtual void vfn_0x3c_0077C660();
	virtual void vfn_0x40_0077C660();
	virtual void vfn_0x44_0077C660();
	virtual void vfn_0x48_0077C660();
	virtual void vfn_0x4c_0077C660();
	virtual void vfn_0x50_0077C660();
	virtual void vfn_0x54_0077C660();
	virtual bool IsIncomeOrdinance();   // 0x58
};
class cISC4OrdinanceSimulator_0077C660
{
public:
	virtual void vfn_0x00_0077C660();
	virtual void vfn_0x04_0077C660();
	virtual void vfn_0x08_0077C660();
	virtual void vfn_0x0c_0077C660();
	virtual void vfn_0x10_0077C660();
	virtual void vfn_0x14_0077C660();
	virtual void vfn_0x18_0077C660();
	virtual void vfn_0x1c_0077C660();
	virtual bool IsOrdinanceOn(uint32_t id);   // 0x20
	virtual void vfn_0x24_0077C660();
	virtual void vfn_0x28_0077C660();
	virtual uint32_t GetOrdinanceAvailableCount();   // 0x2c
	virtual void GetOrdinanceAvailableArray(uint32_t* ids, uint32_t* count);   // 0x30
	virtual void vfn_0x34_0077C660();
	virtual void vfn_0x38_0077C660();
	virtual void vfn_0x3c_0077C660();
	virtual void vfn_0x40_0077C660();
	virtual void vfn_0x44_0077C660();
	virtual void vfn_0x48_0077C660();
	virtual void vfn_0x4c_0077C660();
	virtual cISC4Ordinance_0077C660* GetOrdinanceByID(uint32_t id);   // 0x50
};
struct cSC4OrdinanceRowFlags_0077C660
{
	bool available;
	bool enabled;
};
extern cISC4OrdinanceSimulator_0077C660* DAT_00b43d90_0077C660;
void FormatMoney_0077C660(__int64 amount, cRZString& out);   // 0x005F9AB0
class cSC4SubBudgetWindow_0077C660
{
public:
	void* vtable;                          // 0x00
	char pad_0x04[0xc];
	cRZAutoRefCount<cIGZWin> window;       // 0x10
	char pad_0x14[0x60];
	std::vector<uint32_t> rowItems;        // 0x74
	int curY;                              // 0x80
	int width;                             // 0x84
	int rowHeight;                         // 0x88
	int pad_0x8c;
	__int64 total;                         // 0x90
	int incomeHeight;                      // 0x98
	int expenseHeight;                     // 0x9c
	uint32_t ordinanceCount;               // 0xa0
	uint32_t* ordinanceIDs;                // 0xa4
	cSC4OrdinanceRowFlags_0077C660* ordinanceFlags; // 0xa8
	int pad_0xac;
	__int64 costScale;                     // 0xb0
	cRZString incomeLabel;                 // 0xb8
	cRZString incomeCostLabel;             // 0xcc
	cRZString expenseLabel;                // 0xe0
	cRZString expenseCostLabel;            // 0xf4
	cRZString totalLabel;                  // 0x108
	char pad_0x11c[8];
	uint32_t incomeRows;                   // 0x124
	uint32_t expenseRows;                  // 0x128

	int add_text_0077C660(cIGZWin* parent, uint32_t id, int x, int y, const cRZString& s, int align, uint32_t font, int r, int g, int b);   // 0x00779660
	void add_check_button_0077C660(cIGZWin* w, uint32_t id, int x, int y, uint32_t imageId, int a6, bool on);   // 0x0077B7B0
	void add_image_button2_0077C660(cIGZWin* parent, uint32_t id, int x, int y, uint32_t imageId, int a6, int a7);   // 0x0077B960
	void SetupWindow_0077C660(cIGZWin* w, uint32_t incomeRows, uint32_t expenseRows);   // 0x0077A480
	void SetEmptyWindow_0077C660(cIGZWin* w, const cRZString& title_0077C660, const cRZString& text);   // 0x0077BEC0
	void initOrdinanceBudget(cIGZWin* w);
};

#pragma code_seg(".text$0077C660")
void cSC4SubBudgetWindow_0077C660::initOrdinanceBudget(cIGZWin* w)
{
	uint32_t buttonID = 300;
	uint32_t rowID = 500;
	uint32_t id = 0xabcde00;
	cRZString text;
	cISC4OrdinanceSimulator_0077C660* simulator = DAT_00b43d90_0077C660;
	long i;   // not the element type of rowItems: push_back copies it to a temporary (as in 0x0077ADA0)

	ordinanceCount = simulator->GetOrdinanceAvailableCount();
	ordinanceIDs = new uint32_t[ordinanceCount];
	ordinanceFlags = new cSC4OrdinanceRowFlags_0077C660[ordinanceCount];
	simulator->GetOrdinanceAvailableArray(ordinanceIDs, &ordinanceCount);
	for (i = 0; i < ordinanceCount; i++)
	{
		simulator->GetOrdinanceByID(ordinanceIDs[i])->GetCurrentMonthlyIncome();
		if (simulator->GetOrdinanceByID(ordinanceIDs[i])->IsIncomeOrdinance())
			incomeRows++;
		else
			expenseRows++;
		ordinanceFlags[i].available = simulator->IsOrdinanceOn(ordinanceIDs[i]);
		ordinanceFlags[i].enabled = simulator->IsOrdinanceOn(ordinanceIDs[i]);
	}
	uint32_t incomeShown = incomeRows;
	uint32_t expenseShown = expenseRows;
	if (incomeRows == 0 && expenseRows == 0)
	{
		cSLString title_0077C660(0x6a3ff01c, 0x8a579f31, 1);
		cSLString message(0x6a3ff01c, 0x0a5cb1a1, 1);
		SetEmptyWindow_0077C660(w, title_0077C660, message);
		return;
	}
	if (incomeShown > 9)
		incomeShown = 9;
	if (expenseShown > 9)
		expenseShown = 9;
	SetupWindow_0077C660(w, incomeShown, expenseShown);
	rowItems.clear();
	cRZString title_0077C660 = cSLString(0x6a3ff01c, 0x8a579f31, 1);
	add_text_0077C660(window, id++, 0x14, 8, title_0077C660, 0, 0x4a809916, 0x44, 0x55, 0x66);
	int incomeTop = incomeHeight;
	int expenseTop = expenseHeight;
	uint32_t shown;
	if (incomeRows != 0)
	{
		total = 0;
		add_text_0077C660(window, id++, 0x12, incomeTop - rowHeight - 2, incomeLabel, 0, 0xea85d304, 0x44, 0x55, 0x66);
		add_text_0077C660(window, id++, width - 0x26, incomeHeight - rowHeight - 2, incomeCostLabel, 6, 0xea85d304, 0x44, 0x55, 0x66);
		shown = 0;
		for (i = 0; i < ordinanceCount; i++)
		{
			__int64 cost = simulator->GetOrdinanceByID(ordinanceIDs[i])->GetCurrentMonthlyIncome();
			if (simulator->GetOrdinanceByID(ordinanceIDs[i])->IsIncomeOrdinance())
			{
				if (shown < 9)
				{
					add_check_button_0077C660(w, buttonID, 0x12, incomeHeight, 0x144161ea, 0, ordinanceFlags[i].enabled);
					rowItems.push_back(i);
					buttonID++;
					add_image_button2_0077C660(w, rowID, 0x22, incomeHeight, 0x140155b7, 0, 0);
					w->GetChildWindowFromIDRecursive(rowID)->SetNotificationTarget(w);
					cIGZWinBtn* button;
					if (w->GetChildWindowFromIDRecursive(rowID++)->QueryInterface(0x8810, (void**)&button))
					{
						button->SetTipText(cRZString(cSLString(0x6a231eaa, 0xaa8713ea, 1)));
						button->SetSoundID(0, 0x2a5c322b);
						button->Release();
						button = 0;
					}
					add_text_0077C660(window, id++, 0x44, incomeHeight, simulator->GetOrdinanceByID(ordinanceIDs[i])->GetName(), 0, 0xea85d305, 0x44, 0x55, 0x66);
					if (ordinanceFlags[i].enabled)
					{
						FormatMoney_0077C660(costScale * cost, text);
						total += costScale * cost;
					}
					else
					{
						text.erase();
					}
					add_text_0077C660(window, id++, width - 0x26, incomeHeight, text, 6, 0xea85d305, 0, 0x66, 0);
					incomeHeight += rowHeight;
				}
				else if (ordinanceFlags[i].enabled)
				{
					total += costScale * cost;
				}
				if (shown < 9)
					shown++;
			}
		}
		if (!(incomeShown & 1))
			incomeHeight += rowHeight;
		add_text_0077C660(window, id++, 0x96, incomeHeight, totalLabel, 0, 0xea85d304, 0x44, 0x55, 0x66);
		FormatMoney_0077C660(total, text);
		add_text_0077C660(window, id++, width - 0x26, incomeHeight, text, 6, 0xea85d304, 0, 0x66, 0);
	}
	shown = 0;
	if (expenseRows != 0)
	{
		total = 0;
		add_text_0077C660(window, id++, 0x12, expenseHeight - rowHeight - 2, expenseLabel, 0, 0xaa0f4a9e, 0x44, 0x55, 0x66);
		add_text_0077C660(window, id++, width - 0x26, expenseHeight - rowHeight - 2, expenseCostLabel, 6, 0xaa0f4a9e, 0x44, 0x55, 0x66);
		for (i = 0; i < ordinanceCount; i++)
		{
			__int64 cost = simulator->GetOrdinanceByID(ordinanceIDs[i])->GetCurrentMonthlyIncome();
			if (!simulator->GetOrdinanceByID(ordinanceIDs[i])->IsIncomeOrdinance())
			{
				if (shown < 9)
				{
					add_check_button_0077C660(w, buttonID, 0x12, expenseHeight, 0x144161ea, 0, ordinanceFlags[i].enabled);
					rowItems.push_back(i);
					buttonID++;
					add_image_button2_0077C660(w, rowID, 0x22, expenseHeight, 0x140155b7, 0, 0);
					w->GetChildWindowFromIDRecursive(rowID)->SetNotificationTarget(w);
					cIGZWinBtn* button;
					if (w->GetChildWindowFromIDRecursive(rowID++)->QueryInterface(0x8810, (void**)&button))
					{
						button->SetTipText(cRZString(cSLString(0x6a231eaa, 0xaa8713ea, 1)));
						button->SetSoundID(0, 0x2a5c322b);
						button->Release();
						button = 0;
					}
					add_text_0077C660(window, id++, 0x44, expenseHeight, simulator->GetOrdinanceByID(ordinanceIDs[i])->GetName(), 0, 0xea85d305, 0x44, 0x55, 0x66);
					if (ordinanceFlags[i].enabled)
					{
						FormatMoney_0077C660(-(costScale * cost), text);
						total -= costScale * cost;
					}
					else
					{
						text.erase();
					}
					add_text_0077C660(window, id++, width - 0x26, expenseHeight, text, 6, 0xea85d305, 0x77, 0, 0);
					expenseHeight += rowHeight;
				}
				else if (ordinanceFlags[i].enabled)
				{
					total -= costScale * cost;
				}
				if (shown < 9)
					shown++;
			}
		}
		if (!(expenseShown & 1))
			expenseHeight += rowHeight;
		add_text_0077C660(window, id++, 0x96, expenseHeight, totalLabel, 0, 0xea85d304, 0x44, 0x55, 0x66);
		FormatMoney_0077C660(total, text);
		add_text_0077C660(window, id++, width - 0x26, expenseHeight, text, 6, 0xea85d304, 0x77, 0, 0);
	}
	add_image_button2_0077C660(w, 0xcd, 0xe, curY - 0x28, 0x144161eb, 0, 1);
	w->GetChildWindowFromIDRecursive(0xcd)->SetSize(0xb4, 0x1e);
	w->GetChildWindowFromIDRecursive(0x1cd)->SetSize(0xb4, 0x1e);
	w->GetChildWindowFromIDRecursive(0xcd)->SetCaption(cRZString(cSLString(0x0a554ae8, 0x2a6cd8fd, 1)));
	w->GetChildWindowFromIDRecursive(0xcd)->SetNotificationTarget(w);
	add_image_button2_0077C660(w, 0x6d, width - 0xc3, curY - 0x28, 0x144161eb, 0, 1);
	w->GetChildWindowFromIDRecursive(0x6d)->SetSize(0xb4, 0x1e);
	w->GetChildWindowFromIDRecursive(0x16d)->SetSize(0xb4, 0x1e);
	w->GetChildWindowFromIDRecursive(0x6d)->SetCaption(cRZString(cSLString(0x6a231eaa, 0x6a56b0bb, 1)));
	w->GetChildWindowFromIDRecursive(0x6d)->SetNotificationTarget(w);
	add_image_button2_0077C660(w, 0x451, width - 0x21, incomeTop + 4, 0x140155cb, 0, 0);
	w->GetChildWindowFromIDRecursive(0x451)->SetNotificationTarget(w);
	add_image_button2_0077C660(w, 0x452, width - 0x21, incomeTop + rowHeight * 8 + 4, 0x140155cc, 0, 0);
	w->GetChildWindowFromIDRecursive(0x452)->SetNotificationTarget(w);
	add_image_button2_0077C660(w, 0x453, width - 0x21, expenseTop + 4, 0x140155cb, 0, 0);
	w->GetChildWindowFromIDRecursive(0x453)->SetNotificationTarget(w);
	add_image_button2_0077C660(w, 0x454, width - 0x21, expenseTop + rowHeight * 8 + 4, 0x140155cc, 0, 0);
	w->GetChildWindowFromIDRecursive(0x454)->SetNotificationTarget(w);
	w->GetChildWindowFromIDRecursive(0x451)->SetFlag(1, false);
	if (incomeRows < 9)
		w->GetChildWindowFromIDRecursive(0x452)->SetFlag(1, false);
	w->GetChildWindowFromIDRecursive(0x453)->SetFlag(1, false);
	if (expenseRows < 9)
		w->GetChildWindowFromIDRecursive(0x454)->SetFlag(1, false);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
