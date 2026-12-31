#include "cISC4BudgetSimulator.h"
#include "cISC4DepartmentBudget.h"
#include "cISC4LineItem.h"
#include "cISCPropertyHolder.h"
#include "gzcom.h"
// cSC4DepartmentBudget_006AB0C0::AddLocallyFundedObject(cISCPropertyHolder_006AB0C0*, uint32_t)
// Fixes the draft: the budget simulator's +0xd8 call comes before its +0x84 call (draft swapped them).
struct cSC4LineItem_006AB0C0 : cISC4LineItem {   // TODO(layout)
    char pad_0x4[0x3c];
    __int64 currentExpense;                         // +0x40
};
struct FundedObject_006AB0C0 { cISCPropertyHolder *obj; uint32_t key; };
struct InsertResult_006AB0C0 { void *it; bool inserted; };
struct FundedObjectSet_006AB0C0 { void insert_unique(InsertResult_006AB0C0 *out, const FundedObject_006AB0C0 &v); char pad_0x0[0x20]; };   // 006AA700
struct LineItemMap_006AB0C0 { cSC4LineItem_006AB0C0 *&operator[](const uint32_t &key); char pad_0x0[0xc]; };         // 00497A00
struct cSC4DepartmentBudget_006AB0C0 : cISC4DepartmentBudget {
    virtual void AddLocallyFundedObject(cISCPropertyHolder *obj, uint32_t key);   // +0x58
    char pad_0x4[0x48];
    LineItemMap_006AB0C0 lineItems;          // +0x4c
    FundedObjectSet_006AB0C0 fundedObjects;  // +0x58
};
extern cISC4BudgetSimulator *DAT_00b43d64_006AB0C0;
#pragma code_seg(".text$006AB0C0")
void cSC4DepartmentBudget_006AB0C0::AddLocallyFundedObject(cISCPropertyHolder *obj, uint32_t key)
{
    cISC4BudgetSimulator::BudgetItem info;
    DAT_00b43d64_006AB0C0->GetBudgetItemForPurpose(obj, key, info);
    cIGZUnknown *probe;
    if (obj->QueryInterface(0xe4fda3d4, (void **)&probe))
        probe->Release();
    obj->AddRef();
    {
        FundedObject_006AB0C0 entry;
        entry.obj = obj;
        entry.key = key;
        InsertResult_006AB0C0 result;
        fundedObjects.insert_unique(&result, entry);
    }
    __int64 cost = info.cost;
    cSC4LineItem_006AB0C0 *item = lineItems[info.lineItem];
    item->AddToFullExpenses(cost);
    SC4Percentage *percent = GetFundingPercentage();
    float rate = *percent;
    __int64 expense = item->GetCurrentExpenses() + (__int64)((double)rate * cost);
    item->currentExpense = expense < 0 ? 0 : expense;
    DAT_00b43d64_006AB0C0->ChangeBudgetItemLocalFunding(obj, info.index, *percent);
    DAT_00b43d64_006AB0C0->FundingPercentageChanged(this);
}
#pragma code_seg()
