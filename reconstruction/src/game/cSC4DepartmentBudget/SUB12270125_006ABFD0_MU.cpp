// cSC4DepartmentBudget_006ABFD0: changes the full (100 percent) cost of one locally funded budget item.
// Class from the vtable slots and member offsets (submissions/improved/006AB340.cpp, integrated 006ABB50 and 006AB0C0).
#include <math.h>
#include <map>
#include <set>
#include "cISC4BudgetSimulator.h"
#include "SC4Percentage.h"

class cISCPropertyHolder;

// one budget item of an object, filled by the budget simulator
struct BudgetItem
{
	unsigned long budgetGroup;
	unsigned long lineItemId;                           // +0x04
	unsigned long purpose;                              // +0x08
	int field_0x0c;
	__int64 cost;                                       // +0x10
	int index;                                          // +0x18
	SC4Percentage funding;                              // +0x1c
};

class cSC4LineItem_006ABFD0
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
	virtual __int64 GetCurrentExpenses();               // +0x2c
	virtual void vfn_0x30();
	virtual void AddToFullExpenses(__int64 change);       // +0x34
	void SetCurrentExpenses(__int64 expenses) { currentExpenses = expenses < 0 ? 0 : expenses; }
	char pad_0x08[0x38];                                // the vptr is padded to 8 bytes before this
	__int64 currentExpenses;                            // +0x40
};
extern cISC4BudgetSimulator *DAT_00b43d64_006ABFD0;
extern const SC4Percentage DAT_00b0d284_006ABFD0;

typedef std::map<unsigned long, cSC4LineItem_006ABFD0 *> LineItemMap_006ABFD0;
typedef std::set<std::pair<cISCPropertyHolder *, unsigned long> > FundedObjectSet_006ABFD0;

// the funded part of a cost, in hundredths
inline int GetFundedCents_006ABFD0(__int64 cost, const SC4Percentage &funding)
{
	return (int)floor((float)cost * funding * 100.0f + 0.5f);
}

class cSC4DepartmentBudget_006ABFD0
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24();
	virtual const SC4Percentage &GetFundingPercentage_006ABFD0(); // +0x28
	virtual void vfn_0x2c();
	virtual const SC4Percentage &GetMaxAllowedFundingPercentage_006ABFD0(); // +0x30
	virtual void vfn_0x34();
	virtual __int64 GetIdealMonthlyFunding_006ABFD0();                  // +0x38
	char pad_0x04[0x4c - 0x04];
	LineItemMap_006ABFD0 lineItems;                              // +0x4c
	FundedObjectSet_006ABFD0 fundedObjects;                      // +0x58
	void SendExpensesChanged_006ABFD0();                         // 0x006A9980
	void SetFundingPercentage_006ABFD0(const SC4Percentage &funding, int arg, bool notify);   // 0x006AB810
	void SetLocalFullFunding(cISCPropertyHolder *object, __int64 cost, unsigned long purpose);
};
#pragma code_seg(".text$006ABFD0")
void cSC4DepartmentBudget_006ABFD0::SetLocalFullFunding(cISCPropertyHolder *object, __int64 cost, unsigned long purpose)
{
	if (fundedObjects.count(std::pair<cISCPropertyHolder *, unsigned long>(object, purpose)) > 0)
	{
		BudgetItem item;
		if (DAT_00b43d64_006ABFD0->GetBudgetItemForPurpose(object, purpose, reinterpret_cast<cISC4BudgetSimulator::BudgetItem &>(item)))
		{
			__int64 oldCost = item.cost;
			DAT_00b43d64_006ABFD0->ChangeBudgetItemCost(object, item.index, cost);
			__int64 change = cost - oldCost;
			SC4Percentage funding = item.funding;
			__int64 fundedChange = GetFundedCents_006ABFD0(change, funding);
			__int64 fullExpenses = GetIdealMonthlyFunding_006ABFD0();
			funding = GetFundingPercentage_006ABFD0();
			__int64 funded = GetFundedCents_006ABFD0(fullExpenses, funding);
			__int64 newFunded = funded + fundedChange;
			__int64 newExpenses = fullExpenses + change;
			funding = newExpenses != 0 ? SC4Percentage((float)newFunded / (float)newExpenses * 0.01f) : DAT_00b0d284_006ABFD0;
			cSC4LineItem_006ABFD0 *lineItem = lineItems[item.lineItemId];
			lineItem->AddToFullExpenses(cost - oldCost);
			lineItem->SetCurrentExpenses(lineItem->GetCurrentExpenses() + fundedChange / 100);
			SendExpensesChanged_006ABFD0();
			SetFundingPercentage_006ABFD0(funding, 0, false);
		}
	}
}
#pragma code_seg()
