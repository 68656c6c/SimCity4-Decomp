#include <map>
#include <set>
#include "cISC4DepartmentBudget.h"
#include "SC4MessageIDs.h"
#include "cRZMessage2Standard.h"
#include "cIGZMessageServer2.h"

// cRZMessage2Standard: 0x009134D6
// cRZMessage2Standard: 0x009133DA

struct sBudgetGroup_00690E80
{
    int name[6];
    __int64 expenses;
    __int64 income;
    std::set<uint32_t> departments;
};

class cSC4BudgetSimulator_00690E80
{
public:
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual cISC4DepartmentBudget* GetDepartmentBudget(uint32_t department);   // +0x70
    void DoBudgetGroupChanged(uint32_t groupId);

    char pad_0x04[0x60 - 4];
    std::map<uint32_t, sBudgetGroup_00690E80> groups;
};

extern cIGZMessageServer2* DAT_00b43ccc_00690E80;

// Adds up the budgets of a group's departments; tells the message server when a total has changed.
#pragma code_seg(".text$00690E80")
void cSC4BudgetSimulator_00690E80::DoBudgetGroupChanged(uint32_t groupId)
{
    std::map<uint32_t, sBudgetGroup_00690E80>::iterator found = groups.find(groupId);
    if (found != groups.end())
    {
        sBudgetGroup_00690E80& group = found->second;
        __int64 expenses = 0;
        __int64 income = 0;
        std::set<uint32_t>::iterator end = group.departments.end();
        for (std::set<uint32_t>::iterator it = group.departments.begin(); it != end; ++it)
        {
            uint32_t department = *it;
            cISC4DepartmentBudget* budget = GetDepartmentBudget(department);
            if (budget)
            {
                expenses += budget->GetTotalExpenses();
                income += budget->GetTotalIncome();
            }
        }
        if (expenses != group.expenses || income != group.income)
        {
            group.expenses = expenses;
            group.income = income;
            int newIncome = (int)income;
            cRZMessage2Standard* message = new cRZMessage2Standard;
            message->AddRef();
            message->SetType(kSC4MessageBudgetGroupChanged);
            message->SetData1(groupId);
            message->SetData2((int)expenses);
            message->SetData3(newIncome);
            DAT_00b43ccc_00690E80->MessagePost(message, false);
            message->Release();
        }
    }
}
#pragma code_seg()
