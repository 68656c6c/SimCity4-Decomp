#include <string>
#include <vector>
#include "cRZString.h"
#include "cRZAutoRefCount.h"
#include "cIGZWinGen.h"
#include "cISC4BudgetSimulator.h"
#include "cISC4City.h"
#include "cSLString.h"
#include "cIGZWin.h"

class cIGZWinSlider
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppv);   // 0x00
	virtual uint32_t AddRef();   // 0x04
	virtual uint32_t Release();   // 0x08
	virtual void vfn_0x0c_00766680();
	virtual void vfn_0x10_00766680();
	virtual void vfn_0x14_00766680();
	virtual void vfn_0x18_00766680();
	virtual void vfn_0x1c_00766680();
	virtual int GetValue();   // 0x20
	virtual void SetValue(int value);   // 0x24
	virtual void SetRange(int minimum, int maximum);   // 0x28
};
struct cSC4BudgetLoan_00766680
{
	uint32_t months;      // 0x00
	uint32_t years;       // 0x04
	__int64 amount;       // 0x08
	__int64 remaining;    // 0x10
	__int64 payment;      // 0x18
};
extern cISC4City *DAT_00b43cec_00766680;

class cSC4BudgetUIWinProc_00766680
{
public:
	char pad_0x00[0x10];                               // three interface bases and the reference count
	cRZAutoRefCount<cIGZWinGen> window;                // 0x10
	cRZAutoRefCount<cISC4BudgetSimulator> budgetSim;   // 0x14
	uint32_t pad_0x18;
	std::vector<cSC4BudgetLoan_00766680> loans;                 // 0x1c
	char pad_0x28[0x158];
	uint32_t loanScroll;     // 0x180
	uint32_t loanCount;      // 0x184
	uint32_t pad_0x188;
	uint32_t loanTotal;      // 0x18c
	uint32_t loanAmount;     // 0x190
	bool flag_0x194;         // 0x194
	uint32_t showYearly;     // 0x198

	void SetAmount_00766680(uint32_t id, __int64 value);   // 0x00765800
	void UpdateLoans();
};
#pragma code_seg(".text$00766680")
// fills the loan slider and the four visible rows of the loan table
void cSC4BudgetUIWinProc_00766680::UpdateLoans()
{
	uint32_t paymentScale = 1;
	cRZString empty;
	cIGZWin *main = window->AsIGZWin()->GetParentWin();
	if (!budgetSim)
		budgetSim = DAT_00b43cec_00766680->GetBudgetSimulator();
	if (showYearly)
		paymentScale = 12;
	main->GetChildWindowFromIDRecursive(0x4a4c33ad)->SetCaption(empty);
	main->GetChildWindowFromIDRecursive(0x8a4c33d0)->SetCaption(empty);
	main->GetChildWindowFromIDRecursive(0x0a4c3405)->SetCaption(empty);
	main->GetChildWindowFromIDRecursive(0xca4c3426)->SetCaption(empty);
	main->GetChildWindowFromIDRecursive(0x4a4c33ae)->SetCaption(empty);
	main->GetChildWindowFromIDRecursive(0x8a4c33d1)->SetCaption(empty);
	main->GetChildWindowFromIDRecursive(0x0a4c3406)->SetCaption(empty);
	main->GetChildWindowFromIDRecursive(0xca4c3427)->SetCaption(empty);
	main->GetChildWindowFromIDRecursive(0x4a4c33af)->SetCaption(empty);
	main->GetChildWindowFromIDRecursive(0x8a4c33d2)->SetCaption(empty);
	main->GetChildWindowFromIDRecursive(0x0a4c3407)->SetCaption(empty);
	main->GetChildWindowFromIDRecursive(0xca4c3428)->SetCaption(empty);
	main->GetChildWindowFromIDRecursive(0x4a4c33b0)->SetCaption(empty);
	main->GetChildWindowFromIDRecursive(0x8a4c33d3)->SetCaption(empty);
	main->GetChildWindowFromIDRecursive(0x0a4c3408)->SetCaption(empty);
	main->GetChildWindowFromIDRecursive(0xca4c3429)->SetCaption(empty);

	cRZAutoRefCount<cIGZWinSlider> slider;
	if (main->GetChildAsRecursive(0x8a4c34d4, 0x612ce0c3, slider.AsPPVoid()))
	{
		if (budgetSim->GetCurrentBorrowingLimit() - loanTotal - budgetSim->GetTotalBorrowed() != 0)
		{
			// both amounts are cut to 32 bits before they are subtracted
			slider->SetRange(budgetSim->GetBondIncrement(), (int)budgetSim->GetCurrentBorrowingLimit() - (int)budgetSim->GetTotalBorrowed() - loanTotal);
			slider->SetValue(loanAmount);
			main->GetChildWindowFromIDRecursive(0xaa4c33e6)->SetFlag(2, true);
		}
		else
		{
			slider->SetRange(0, 0);
			slider->SetValue(0);
			main->GetChildWindowFromIDRecursive(0xaa4c33e6)->SetFlag(2, false);
		}
	}
	SetAmount_00766680(0xca4c349d, budgetSim->GetTotalBorrowed() + loanTotal);

	int totalPayment = 0;
	loanCount = loans.size();
	uint32_t shown = 0;
	for (uint32_t i = 0; i < loanCount; i++)
	{
		if (i >= loanScroll && shown < 4)
		{
			cRZString term;
			term.Sprintf(cSLString(0x6a3ff01c, 0xea569d4b, 1).ToChar(), loans[i].years, loans[i].months);
			main->GetChildWindowFromIDRecursive(0x4a4c33ad + shown)->SetCaption(term);
			SetAmount_00766680(0x8a4c33d0 + shown, loans[i].amount);
			SetAmount_00766680(0x0a4c3405 + shown, loans[i].remaining);
			SetAmount_00766680(0xca4c3426 + shown, loans[i].payment * paymentScale);
			shown++;
		}
		totalPayment += loans[i].payment * paymentScale;
	}
	SetAmount_00766680(0x6a4c3494, totalPayment);

	if (loanScroll != 0)
		main->GetChildWindowFromIDRecursive(0x2a4c33a6)->SetFlag(1, true);
	else
		main->GetChildWindowFromIDRecursive(0x2a4c33a6)->SetFlag(1, false);
	if (loanScroll < loanCount - 4 && loanCount > 4)
		main->GetChildWindowFromIDRecursive(0xaa4c339c)->SetFlag(1, true);
	else
		main->GetChildWindowFromIDRecursive(0xaa4c339c)->SetFlag(1, false);

	if (loans.size() == DAT_00b43cec_00766680->GetBudgetSimulator()->GetCurrentMaxOutstandingBondsLimit())
	{
		cRZAutoRefCount<cIGZWinSlider> fullSlider;
		if (main->GetChildAsRecursive(0x8a4c34d4, 0x612ce0c3, fullSlider.AsPPVoid()))
		{
			fullSlider->SetRange(0, 0);
			fullSlider->SetValue(0);
			main->GetChildWindowFromIDRecursive(0xaa4c33e6)->SetFlag(2, false);
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
