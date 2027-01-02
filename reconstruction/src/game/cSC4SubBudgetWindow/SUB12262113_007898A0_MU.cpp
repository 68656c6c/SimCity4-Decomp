#include "cIGZWin.h"
#include "cIGZWinCtrlMgr.h"
#include "cIGZWinSlider.h"
#include "cIGZWinText.h"
#include "cISC4BudgetSimulator.h"
#include "cISC4City.h"
#include "cISC4DepartmentBudget.h"
#include "cISC4LineItem.h"
#include "cRZVariant.h"
#include "cSC4SubBudgetWindow.h"

extern cISC4City *DAT_00b43cec_007898A0;
cIGZWinCtrlMgr *RZGetWinCtrlMgr();   // 0x00913C72
void FormatMoney_007898A0(int64_t value, cRZString &out);   // 0x005F9AB0
void RZSprintf_007898A0(cRZString *out, const char *format, ...);   // 0x0090F574

class cISC4BudgetSimulator::BudgetGroupInfo
{
public:
	uint32_t id;
	cRZString name;   // +0x04
	int32_t pad_0x18[4];
};

// A function of its own, because the program reads the window before it releases the text pointer.
inline bool GetWinText_007898A0(cIGZWin *window, uint32_t id, cRZAutoRefCount<cIGZWinText> &text)
{
	return window->GetChildAs(id, 0x212cdc1f, text.AsPPVoid());
}

// 0x007795A0, expanded in the function below
inline void cSC4SubBudgetWindow::set_window_department(cIGZWin *window, uint32_t id, cISC4DepartmentBudget *department)
{
	cIGZWin *control = window->GetChildWindowFromIDRecursive(id);
	if (control)
		control->SetParam(0x4bfee088, new cRZVariant(reinterpret_cast<void *>(department)));
}

#pragma code_seg(".text$007898A0")
bool cSC4SubBudgetWindow::UpdateValues(cIGZWin *window)
{
	std::vector<cISC4LineItem *> lineItems;
	cRZString unusedText1;
	uint32_t sliderID = 0xabcdf00;
	uint32_t bitmapID = 0xabce200;
	uint32_t buttonID = 0xabce600;
	cRZString departmentName;
	cRZString lineItemName;
	cRZString unusedText2;
	cRZString unusedText3;
	cRZString unusedText4;
	cRZString valueText;
	if (mUpdating)
		return false;
	mUpdating = true;
	std::vector<cISC4BudgetSimulator::BudgetGroupInfo> groups;
	DAT_00b43cec_007898A0->GetBudgetSimulator()->GetAllGroups(groups);
	uint32_t groupIndex = 0;
	for (uint32_t i = 0; i < groups.size(); i++)
	{
		if (groups[i].id == mBudgetKind)
		{
			groupIndex = i;
			break;
		}
	}
	uint32_t visibleIncomeRows = mIncomeRows;
	if (visibleIncomeRows > 9)
		visibleIncomeRows = 9;
	std::vector<cISC4DepartmentBudget *> departments;
	DAT_00b43cec_007898A0->GetBudgetSimulator()->GetDepartmentBudgetsInGroup(groups[groupIndex].id, departments);
	mSliders.erase(mSliders.begin(), mSliders.end());
	uint32_t id = 0xabcde01;
	uint32_t row;
	uint32_t shown;
	uint32_t item;   // one slot in both sections of the binary, like row and shown
	if (mIncomeRows != 0)
	{
		id += 2;
		mTotal = 0;
		row = 0;
		shown = 0;
		for (uint32_t d = 0; d < departments.size(); d++)
		{
			int nameDone = 0;
			departments[d]->GetAllLineItems(lineItems);
			for (item = 0; item < lineItems.size(); item++)
			{
				if (lineItems[item]->GetType() == 1)
				{
					if (!nameDone)
					{
						if (!((mBudgetKind == 0x6a357b96 || mBudgetKind == 0xea597195 || mBudgetKind == 0xa5a72d1) && departments[d]->GetTotalIncome() == 0))
						{
							nameDone = 1;
							if (row >= mIncomeScroll && shown < 9)
							{
								departments[d]->GetDepartmentName(departmentName);
								mContentWindow->GetChildWindowFromIDRecursive(id)->SetCaption(departmentName);
								cRZAutoRefCount<cIGZWinText> text;
								if (GetWinText_007898A0(mContentWindow, id++, text))
									text->SetFont(RZGetWinCtrlMgr()->SystemFont(0xea85d306));
								FormatMoney_007898A0(departments[d]->GetTotalIncome() * mPeriodFactor, valueText);
								mTotal += departments[d]->GetTotalIncome() * mPeriodFactor;
								mContentWindow->GetChildWindowFromIDRecursive(id)->SetCaption(valueText);
								if (GetWinText_007898A0(mContentWindow, id++, text))
									text->SetFont(RZGetWinCtrlMgr()->SystemFont(0xea85d306));
								mContentWindow->GetChildWindowFromIDRecursive(id++)->SetFlag(1, false);
								shown++;
							}
							else
								mTotal += departments[d]->GetTotalIncome() * mPeriodFactor;
							row++;
						}
					}
					if (lineItems[item]->GetID() > 100 && lineItems[item]->GetIncome() == 0)
						continue;
					if (lineItems[item]->GetDisplayFlags() & 1)
					{
						if (row >= mIncomeScroll && shown < 9)
						{
							lineItems[item]->GetName(reinterpret_cast<void *&>(lineItemName));
							mContentWindow->GetChildWindowFromIDRecursive(id)->SetCaption(lineItemName);
							cRZAutoRefCount<cIGZWinText> text;
							if (GetWinText_007898A0(mContentWindow, id++, text))
								text->SetFont(RZGetWinCtrlMgr()->SystemFont(0xea85d305));
							FormatMoney_007898A0(lineItems[item]->GetIncome() * mPeriodFactor, valueText);
							mContentWindow->GetChildWindowFromIDRecursive(id)->SetCaption(valueText);
							if (GetWinText_007898A0(mContentWindow, id++, text))
								text->SetFont(RZGetWinCtrlMgr()->SystemFont(0xea85d305));
							RZSprintf_007898A0(&valueText, "%d", lineItems[item]->GetSecondaryInfoField());
							mContentWindow->GetChildWindowFromIDRecursive(id)->SetCaption(valueText);
							if (lineItems[item]->GetDisplayFlags() & 2)
								mContentWindow->GetChildWindowFromIDRecursive(id++)->SetFlag(1, true);
							else
								mContentWindow->GetChildWindowFromIDRecursive(id++)->SetFlag(1, false);
						}
						shown++;
					}
					row++;
				}
			}
			for (uint32_t i = 0; i < lineItems.size(); i++)
				lineItems[i]->Release();
			lineItems.clear();
		}
		if (!(visibleIncomeRows & 1))
			mIncomeY += mRowHeight;
		if (mIncomeRows >= 9 && shown < 9)
		{
			mContentWindow->GetChildWindowFromIDRecursive(id++)->SetCaption(cRZString());
			mContentWindow->GetChildWindowFromIDRecursive(id++)->SetCaption(cRZString());
			mContentWindow->GetChildWindowFromIDRecursive(id++)->SetCaption(cRZString());
		}
		id++;
		FormatMoney_007898A0(mTotal, valueText);
		mContentWindow->GetChildWindowFromIDRecursive(id++)->SetCaption(valueText);
	}
	if (mExpenseRows != 0)
	{
		id += 2;
		mTotal = 0;
		row = 0;
		shown = 0;
		for (uint32_t d = 0; d < departments.size(); d++)
		{
			int nameDone = 0;
			departments[d]->GetAllLineItems(lineItems);
			for (item = 0; item < lineItems.size(); item++)
			{
				if (lineItems[item]->GetType() == 0)
				{
					if (!nameDone)
					{
						if (!((mBudgetKind == 0x6a357b96 || mBudgetKind == 0xea597195 || mBudgetKind == 0xa5a72d1) && departments[d]->GetIdealMonthlyFunding() == 0))
						{
							nameDone = 1;
							if (row >= mExpenseScroll && shown < 9)
							{
								departments[d]->GetDepartmentName(departmentName);
								mContentWindow->GetChildWindowFromIDRecursive(id)->SetCaption(departmentName);
								cRZAutoRefCount<cIGZWinText> text;
								if (GetWinText_007898A0(mContentWindow, id++, text))
									text->SetFont(RZGetWinCtrlMgr()->SystemFont(0xea85d306));
								FormatMoney_007898A0(departments[d]->GetTotalExpenses() * mPeriodFactor, valueText);
								mTotal += departments[d]->GetTotalExpenses() * mPeriodFactor;
								mContentWindow->GetChildWindowFromIDRecursive(id)->SetCaption(valueText);
								if (GetWinText_007898A0(mContentWindow, id++, text))
									text->SetFont(RZGetWinCtrlMgr()->SystemFont(0xea85d306));
								mContentWindow->GetChildWindowFromIDRecursive(id++)->SetFlag(1, false);
								SliderInfo sliderItem;
								sliderItem.controlID = sliderID;
								sliderItem.department = departments[d];
								mSliders.push_back(sliderItem);
								cIGZWinSlider *slider;
								if (window->GetChildWindowFromIDRecursive(sliderID)->QueryInterface(0x21325207, (void**)&slider))
								{
									slider->SetMinimumValue(0);
									slider->SetMaximumValue((int)(*departments[d]->GetMaxAllowedFundingPercentage() * 100.0f));
									slider->SetValue((int)(*departments[d]->GetFundingPercentage() * 100.0f));
									slider->Release();
									slider = 0;
								}
								if (!departments[d]->GetIsFixedFunding())
								{
									cIGZWin *image = window->GetChildWindowFromIDRecursive(bitmapID);
									image->SetFlag(1, true);
									cRZRect area = *image->GetArea();
									image->GZWinMoveTo((int)(11000.0f / (*departments[d]->GetMaxAllowedFundingPercentage() * 100.0f) + 260.0f - 12.0f), area.top);
									window->GetChildWindowFromIDRecursive(sliderID)->SetFlag(1, true);
								}
								else
								{
									window->GetChildWindowFromIDRecursive(bitmapID)->SetFlag(1, false);
									window->GetChildWindowFromIDRecursive(sliderID)->SetFlag(1, false);
								}
								bool hasOccupants = false;
								switch (departments[d]->GetDepartmentID())
								{
								case 0x4a538cc6:
								case 0x09188f4c:
									hasOccupants = departments[d]->HasLocallyFundedItemsByPurpose(0xea5654b6);
									break;
								case 0x09188f42:
								case 0xaa538cb3:
									hasOccupants = departments[d]->HasLocallyFundedItemsByPurpose(0xca565486);
									break;
								case 0x28f55a9f:
									hasOccupants = departments[d]->HasLocallyFundedItemsByPurpose(0xea567bc3);
									break;
								case 0xa2963983:
								case 0xa2963984:
									hasOccupants = departments[d]->HasLocallyFundedItemsByPurpose(0x0a567baa);
									break;
								case 0x8910bc8a:
									hasOccupants = departments[d]->HasLocallyFundedItemsByPurpose(0xca58e540);
									break;
								}
								window->GetChildWindowFromIDRecursive(buttonID)->SetFlag(1, hasOccupants);
								set_window_department(window, buttonID, departments[d]);
								bitmapID++;
								sliderID++;
								buttonID++;
								shown++;
							}
							else
								mTotal += departments[d]->GetTotalExpenses() * mPeriodFactor;
							row++;
						}
					}
					if (lineItems[item]->GetID() > 100 && lineItems[item]->GetFullExpenses() == 0)
						continue;
					if (!(lineItems[item]->GetDisplayFlags() & 1))
						continue;
					if (row >= mExpenseScroll && shown < 9)
					{
						lineItemName.clear();
						lineItems[item]->GetName(reinterpret_cast<void *&>(lineItemName));
						mContentWindow->GetChildWindowFromIDRecursive(id)->SetCaption(lineItemName);
						cRZAutoRefCount<cIGZWinText> text;
						if (GetWinText_007898A0(mContentWindow, id++, text))
							text->SetFont(RZGetWinCtrlMgr()->SystemFont(0xea85d305));
						FormatMoney_007898A0(lineItems[item]->GetCurrentExpenses() * mPeriodFactor, valueText);
						mContentWindow->GetChildWindowFromIDRecursive(id)->SetCaption(valueText);
						if (GetWinText_007898A0(mContentWindow, id++, text))
							text->SetFont(RZGetWinCtrlMgr()->SystemFont(0xea85d305));
						RZSprintf_007898A0(&valueText, "%d", lineItems[item]->GetSecondaryInfoField());
						mContentWindow->GetChildWindowFromIDRecursive(id)->SetCaption(valueText);
						if (lineItems[item]->GetDisplayFlags() & 2)
							mContentWindow->GetChildWindowFromIDRecursive(id++)->SetFlag(1, true);
						else
							mContentWindow->GetChildWindowFromIDRecursive(id++)->SetFlag(1, false);
						SliderInfo sliderItem;
						sliderItem.controlID = sliderID;
						sliderItem.department = departments[d];
						mSliders.push_back(sliderItem);
						window->GetChildWindowFromIDRecursive(bitmapID)->SetFlag(1, false);
						window->GetChildWindowFromIDRecursive(sliderID)->SetFlag(1, false);
						window->GetChildWindowFromIDRecursive(buttonID)->SetFlag(1, false);
						set_window_department(window, buttonID, departments[d]);
						bitmapID++;
						sliderID++;
						buttonID++;
						shown++;
					}
					row++;
				}
			}
			for (uint32_t i = 0; i < lineItems.size(); i++)
				lineItems[i]->Release();
			lineItems.clear();
		}
		if (!(mExpenseRows & 1))
			mExpenseY += mRowHeight;
		if (mExpenseRows >= 9 && shown < 9)
		{
			mContentWindow->GetChildWindowFromIDRecursive(id++)->SetCaption(cRZString());
			mContentWindow->GetChildWindowFromIDRecursive(id++)->SetCaption(cRZString());
			mContentWindow->GetChildWindowFromIDRecursive(id++)->SetCaption(cRZString());
			window->GetChildWindowFromIDRecursive(bitmapID)->SetFlag(1, false);
			window->GetChildWindowFromIDRecursive(sliderID)->SetFlag(1, false);
		}
		FormatMoney_007898A0(mTotal, valueText);
		id++;
		mContentWindow->GetChildWindowFromIDRecursive(id)->SetCaption(valueText);
	}
	for (uint32_t i = 0; i < departments.size(); i++)
		departments[i]->Release();
	departments.clear();
	mUpdating = false;
	return true;
}
#pragma code_seg()
