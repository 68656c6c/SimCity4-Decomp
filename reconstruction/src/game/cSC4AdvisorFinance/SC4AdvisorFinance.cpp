// cSC4Advice (clsid 0x8A09F5F4, interface cISC4Advice 0x8A09F5F5; Mac: cSC4Advice in
// ext/mac/.../function-details.tsv, method order of the cISC4Advice interface matches
// the vtable at 0x00A808B8). Layout (inferred): +0 cISC4Advice, +4 cRZUnknown (vtable
// 0xA8089C), +0xC cIGZSerializable (vtable 0xA80884), members from +0x10.
#include <string>
#include <list>
#include <string.h>
#include <vector>
#include "gzcom.h"
#include "cRZUnknown.h"
#include "cRZAutoRefCount.h"
#include "cRZString.h"
#include "cIGZIStream.h"
#include "cIGZOStream.h"
#include "cIGZSerializable.h"
#include "cISC4Advice.h"
#include "cSLString.h"
#include "cSC4AdvisorBase.h"

// event subject (location/object) of an advice; only the used slots
                   // 0x00B207C4

// text reference: a cRZString plus a three-word key (class derived from cRZString,
// vtable 0x00A812F8; constructor at 0x00417A30)


// ---- cSC4Advisor (Mac: cSC4Advisor, 0x40D380-0x411000) and its derived class
// cSC4AdvisorBase (Mac name; Windows vtable 0xA812CC). Layout (inferred):
// +0 cRZUnknown (vtable 0xA81204), +8 cISC4Advisor (0xA811B0), +0xC cIGZSerializable
// (0xA81194), +0x10 cIGZMessageTarget2 (0xA81184), members from +0x14.
#include <map>
#include <list>

// reference-counting smart pointer with copy semantics (the framework's cRZAutoRefCount
// as used for containers: copy constructor AddRefs, assignment swaps references)

class cIGZMessage2;

// the entries of the current-advice list (16 bytes)

class cAdvSysI : public cIGZUnknown
{
public:
	virtual bool Init() = 0;
	virtual bool Shutdown() = 0;
	virtual bool AddAdvisor(cISC4Advisor *a) = 0;
	virtual bool RemoveAdvisor(int32_t id) = 0;
	virtual cISC4Advisor *GetAdvisor(int32_t id) = 0;
	virtual void *GetAdvisors() = 0;
	virtual intptr_t GetRandom() = 0;
	virtual void *GetScriptingContext() = 0;
	virtual bool DoLink(const cIGZString &s) = 0;
	virtual bool SetGlobalValue(const char *name, double value) = 0;                      // +0x34
	virtual bool SetGlobalValue(const char *name, cIGZString *value) = 0;
	virtual bool SetLocalValue(const char *name, double value, void *subject) = 0;
	virtual bool PushEvent(int32_t evt, void *subject) = 0;
	virtual bool SubscribeToEvent(int32_t evt, cISC4Advisor *advisor) = 0;
	virtual bool UnsubscribeFromEvent(int32_t evt, cISC4Advisor *advisor) = 0;   // +0x44
};
extern cAdvSysI *gAdvisorSys;   // 0x00B207C0

// the derived advisor class (Mac name: cSC4AdvisorBase; vtable 0xA812CC)

// ---- stand-in service interfaces (only the used slots)
class cISC4DeptBudget : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05() = 0; virtual void S06() = 0;
	virtual void S07() = 0; virtual void S08() = 0; virtual void S09() = 0;
	virtual float *GetFundingPercentage() = 0;          // +0x28
};
class cISC4BudgetSimS : public cIGZUnknown
{
public:
	virtual void B03() = 0;
	virtual void B04() = 0;
	virtual void B05() = 0;
	virtual int64_t GetTotalFunds() = 0;                     // +0x18
	virtual void B07() = 0;
	virtual void B08() = 0;
	virtual void B09() = 0;
	virtual void B10() = 0;
	virtual void B11() = 0;
	virtual void B12() = 0;
	virtual void B13() = 0;
	virtual int64_t GetTotalMonthlyExpense() = 0;            // +0x38
	virtual void B15() = 0;
	virtual int64_t GetTotalMonthlyIncome() = 0;             // +0x40
	virtual void B17() = 0;
	virtual void B18() = 0;
	virtual int64_t GetTaxIncome() = 0;                      // +0x4C
	virtual void B20() = 0;
	virtual void B21() = 0;
	virtual void B22() = 0;
	virtual void B23() = 0;
	virtual void B24() = 0;
	virtual void B25() = 0;
	virtual void B26() = 0;
	virtual void B27() = 0;
	virtual cISC4DeptBudget *GetDepartmentBudget(uint32_t id) = 0;   // +0x70
	virtual void B29() = 0;
	virtual void B30() = 0;
	virtual void B31() = 0;
	virtual void B32() = 0;
	virtual void B33() = 0;
	virtual void B34() = 0;
	virtual void B35() = 0;
	virtual float GetTaxRate(uint32_t group) = 0;            // +0x90
	virtual void B37() = 0;
	virtual void B38() = 0;
	virtual void B39() = 0;
	virtual void B40() = 0;
	virtual int64_t GetTotalBorrowed() = 0;                  // +0xA4
	virtual int64_t GetCurrentBorrowingLimit() = 0;          // +0xA8
	virtual void B43() = 0;
	virtual void B44() = 0;
	virtual int64_t GetTotalMonthlyBondPayments() = 0;       // +0xB4
};
extern cISC4BudgetSimS *gBudgetSim;   // 0x00B43D64
class cSvcB43D8C : public cIGZUnknown
{
public:
	virtual void N03() = 0;
	virtual void N04() = 0;
	virtual void N05() = 0;
	virtual void N06() = 0;
	virtual void N07() = 0;
	virtual void N08() = 0;
	virtual void N09() = 0;
	virtual void N10() = 0;
	virtual void N11() = 0;
	virtual void N12() = 0;
	virtual void N13() = 0;
	virtual void N14() = 0;
	virtual void N15() = 0;
	virtual void N16() = 0;
	virtual void N17() = 0;
	virtual void N18() = 0;
	virtual void N19() = 0;
	virtual void N20() = 0;
	virtual void N21() = 0;
	virtual void N22() = 0;
	virtual void N23() = 0;
	virtual void N24() = 0;
	virtual void N25() = 0;
	virtual void N26() = 0;
	virtual void N27() = 0;
	virtual void N28() = 0;
	virtual void N29() = 0;
	virtual void N30() = 0;
	virtual void N31() = 0;
	virtual int64_t GetNDIncome() = 0;    // +0x80
	virtual int64_t GetNDExpense() = 0;   // +0x84
};
extern cSvcB43D8C *gSvcB43D8C;   // 0x00B43D8C

// raw red-black tree node/header (STLport _Rb_tree layout), for iteration the original inlined
struct sRbNode
{
	char color;
	sRbNode *parent, *left, *right;
	int32_t key, value;
};
inline sRbNode *RbInc(sRbNode *x)
{
	if (x->right != 0)
	{
		x = x->right;
		while (x->left != 0)
			x = x->left;
	}
	else
	{
		sRbNode *y = x->parent;
		while (x == y->right)
		{
			x = y;
			y = y->parent;
		}
		if (x->right != y)
			x = y;
	}
	return x;
}
// temporary key reference whose pointer the compiler knows is unchanged (const member)
template <class T> class cAdvKeyRef
{
public:
	cAdvKeyRef(T *q) : p(q)
	{
		if (p)
			p->AddRef();
	}
	~cAdvKeyRef()
	{
		if (p)
			p->Release();
	}
	T *const p;
};
inline const cRZAutoRefCount<cISC4Advice> &AdvKey(const cAdvKeyRef<cISC4Advice> &k)
{
	return *(const cRZAutoRefCount<cISC4Advice> *)&k;
}

// ---- cSC4AdvisorFinance (vtable 0xA81D4C); member +0xC0 (bool)
class cSC4AdvisorFinance : public cSC4AdvisorBase
{
public:
	cSC4AdvisorFinance() : mC0(false) {}       // inline in the factory (0x00413980)
	virtual ~cSC4AdvisorFinance() {}           // scalar deleting destructor at 0x004139D0

	virtual bool Init(int32_t id);             // 0x00413970 (folded with cSC4AdvisorCitySituations::Init)
	virtual bool Shutdown();                   // 0x004136A0 (folded)
	virtual uint32_t GetGZCLSID();             // 0x004138D0
	virtual bool DoMessage(cIGZMessage2 *msg); // 0x004138E0
	virtual void update_variables();           // 0x00413A10
protected:
	bool mC0;                                  // +0xC0
};

#pragma code_seg(".text$004138D0")
uint32_t cSC4AdvisorFinance::GetGZCLSID()
{
	return 0xAA5292D7;
}

#pragma code_seg(".text$00413980")
cISC4Advisor *CreateAdvisorFinance()
{
	return new cSC4AdvisorFinance;
}

#pragma code_seg(".text$00413A10")
void cSC4AdvisorFinance::update_variables()
{
	cAdvSysI *sys = gAdvisorSys;
	cISC4BudgetSimS *bs = gBudgetSim;
	sys->SetGlobalValue("g_funds", (double)bs->GetTotalFunds());
	sys->SetGlobalValue("g_income_monthly", (double)bs->GetTotalMonthlyIncome());
	sys->SetGlobalValue("g_expense_monthly", (double)bs->GetTotalMonthlyExpense());
	sys->SetGlobalValue("g_tax_rate_r_low", bs->GetTaxRate(0));
	sys->SetGlobalValue("g_tax_rate_r_med", bs->GetTaxRate(1));
	sys->SetGlobalValue("g_tax_rate_r_high", bs->GetTaxRate(2));
	sys->SetGlobalValue("g_tax_rate_cs_low", bs->GetTaxRate(3));
	sys->SetGlobalValue("g_tax_rate_cs_med", bs->GetTaxRate(4));
	sys->SetGlobalValue("g_tax_rate_cs_high", bs->GetTaxRate(5));
	sys->SetGlobalValue("g_tax_rate_co_med", bs->GetTaxRate(6));
	sys->SetGlobalValue("g_tax_rate_co_high", bs->GetTaxRate(7));
	sys->SetGlobalValue("g_tax_rate_i_resource", bs->GetTaxRate(8));
	sys->SetGlobalValue("g_tax_rate_i_dirty", bs->GetTaxRate(9));
	sys->SetGlobalValue("g_tax_rate_i_manufacturing", bs->GetTaxRate(10));
	sys->SetGlobalValue("g_tax_rate_i_hightech", bs->GetTaxRate(11));
	sys->SetGlobalValue("g_tax_income", (double)bs->GetTaxIncome());
	sys->SetGlobalValue("g_borrowed", (double)bs->GetTotalBorrowed());
	sys->SetGlobalValue("g_borrowing_limit", (double)bs->GetCurrentBorrowingLimit());
	sys->SetGlobalValue("g_bond_payments_monthly", (double)bs->GetTotalMonthlyBondPayments());
	cSvcB43D8C *nd = gSvcB43D8C;
	sys->SetGlobalValue("g_nd_income", (double)nd->GetNDIncome());
	sys->SetGlobalValue("g_nd_expense", (double)nd->GetNDExpense());
}

#pragma code_seg()
