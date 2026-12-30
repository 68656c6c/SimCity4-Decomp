// Adds up what all landfill zones cost and writes the sum into the department budget line 0x1e.
#include <list>
#include "gzcom.h"
#include "cRZAutoRefCount.h"

class cSC4LandfillZone
{
public:
	__int64 GetMaintenanceCost();   // 0x006BAA70
};

class cISCDepartmentBudget_006B8FB0 : public cIGZUnknown   // slots named after their use here
{
public:
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual void vfn_0x24();
	virtual void vfn_0x28();
	virtual void vfn_0x2c();
	virtual void SetTotal(__int64 total);   // +0x30
};

class cISC4BudgetSimulator_006B8FB0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual void vfn_0x24();
	virtual void vfn_0x28();
	virtual void vfn_0x2c();
	virtual void vfn_0x30();
	virtual void vfn_0x34();
	virtual void vfn_0x38();
	virtual void vfn_0x3c();
	virtual void vfn_0x40();
	virtual void vfn_0x44();
	virtual void vfn_0x48();
	virtual void vfn_0x4c();
	virtual cISCDepartmentBudget_006B8FB0 *GetDepartmentBudget(uint32_t id);   // +0x50
};

class cSC4LandfillDeveloper_006B8FB0
{
public:
	void UpdateBudgetRequirements();

private:
	char pad_0x00[0x2c];
	cISC4BudgetSimulator_006B8FB0 *budgetSimulator;   // +0x2c
	std::list<cSC4LandfillZone *> zones;              // +0x30
	char pad_0x34[4];
	__int64 total;                                    // +0x38
};

#pragma code_seg(".text$006B8FB0")
void cSC4LandfillDeveloper_006B8FB0::UpdateBudgetRequirements()
{
	__int64 sum = 0;
	for (std::list<cSC4LandfillZone *>::iterator it = zones.begin(); it != zones.end(); ++it)
	{
		__int64 next = sum + (*it)->GetMaintenanceCost();
		if (next >= sum)
			sum = next;
		else
			sum = 0x7fffffffffffffff;
	}

	cRZAutoRefCount<cISCDepartmentBudget_006B8FB0> budget(budgetSimulator->GetDepartmentBudget(0x1e));
	budget->SetTotal(sum);
	budget = 0;   // the original releases it before it stores the sum
	total = sum;
}
#pragma code_seg()
