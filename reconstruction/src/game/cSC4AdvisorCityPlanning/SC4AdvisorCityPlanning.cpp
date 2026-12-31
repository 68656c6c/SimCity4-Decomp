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
#include "cISC4Advice.h"
#include "cIGZSerializable.h"
#include "cSLString.h"

// event subject (location/object) of an advice; only the used slots
                   // 0x00B207C4

// text reference: a cRZString plus a three-word key (class derived from cRZString,
// vtable 0x00A812F8; constructor at 0x00417A30)


// ---- cSC4Advisor (Mac: cSC4Advisor, 0x40D380-0x411000) and its derived class
// cSC4AdvisorBase (Mac name; Windows vtable 0xA812CC). Layout (inferred):
// +0 cRZUnknown (vtable 0xA81204), +8 cISC4Advisor (0xA811B0), +0xC cIGZSerializable
// (0xA81194), +0x10 cIGZMessageTarget2 (0xA81184), members from +0x14.
#include <map>
#include <set>
#include <list>
#include "cRZMessage2Standard.h"
#include "cSC4AdvisorBase.h"
#include "cIGZMessageServer2.h"
#include "cISC4AdvisorSystem.h"

// reference-counting smart pointer with copy semantics (the framework's cRZAutoRefCount
// as used for containers: copy constructor AddRefs, assignment swaps references)

class cIGZMessage2;

extern cIGZMessageServer2 *gMessageServer;   // 0x00B43CCC

// the entries of the current-advice list (16 bytes)

extern cISC4AdvisorSystem *gAdvisorSys;   // 0x00B207C0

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

// raw red-black tree node/header (STLport _Rb_tree layout), for iteration the original inlined
struct sRbNode
{
	char color;
	sRbNode *parent, *left, *right;
	int32_t key, value;
};
struct sRbMap
{
	sRbNode *head;
	uint32_t count;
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

class cSC4AdvisorCityPlanning : public cSC4AdvisorBase
{
public:
	cSC4AdvisorCityPlanning();                       // 0x00412100
	virtual ~cSC4AdvisorCityPlanning();              // 0x00411E70

	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x00411810
	virtual bool Init(int32_t id);                   // 0x004118C0
	virtual bool Shutdown();                         // 0x004119F0
	virtual bool Write(cIGZOStream &out);            // 0x00411C80
	virtual bool Read(cIGZIStream &in);              // 0x004123E0
	virtual uint32_t GetGZCLSID();                   // 0x00411800
	virtual bool DoMessage(cIGZMessage2 *msg);       // 0x004121D0
	virtual void update_variables();                 // 0x00412530

	void update_occupant_variables();                // 0x00411BC0
	int32_t GetLandmarkCount(int32_t key);           // 0x00411F10
	bool HasLandmark(int32_t key);                   // 0x00411F50

protected:
	bool mC0;                                         // +0xC0
	int32_t mC4, mC8, mCC;                            // +0xC4 buildings, parks, recreation counts
	std::map<int32_t, int32_t> mD0;                   // +0xD0
};

#pragma code_seg(".text$00411800")
uint32_t cSC4AdvisorCityPlanning::GetGZCLSID()
{
	return 0x2A5F877D;
}

#pragma code_seg(".text$00411810")
bool cSC4AdvisorCityPlanning::QueryInterface(uint32_t iid, void **outPtr)
{
	switch (iid)
	{
	case 0x2A5F877D:
		*outPtr = this;
		AddRef();
		return true;
	}
	return cSC4Advisor::QueryInterface(iid, outPtr);
}

#pragma code_seg(".text$00411BC0")
void cSC4AdvisorCityPlanning::update_occupant_variables()
{
	cISC4AdvisorSystem *sys = gAdvisorSys;
	sys->SetGlobalValue("g_parks_funding_p", *gBudgetSim->GetDepartmentBudget(0x8A4260A6)->GetFundingPercentage() * 100.0f);
	sys->SetGlobalValue("g_landmarks_funding_p", *gBudgetSim->GetDepartmentBudget(0x8A416368)->GetFundingPercentage() * 100.0f);
	sys->SetGlobalValue("g_num_buildings", (double)mC4);
	sys->SetGlobalValue("g_num_parks", (double)mC8);
	sys->SetGlobalValue("g_num_recreation", (double)mCC);
}

#pragma code_seg(".text$00412100")
cSC4AdvisorCityPlanning::cSC4AdvisorCityPlanning()
	: mC0(false), mC4(0), mC8(0), mCC(0)
{
}

#pragma code_seg(".text$00411E70")
cSC4AdvisorCityPlanning::~cSC4AdvisorCityPlanning()
{
}

#pragma code_seg(".text$004121A0")
cISC4Advisor *CreateAdvisorCityPlanning()
{
	return new cSC4AdvisorCityPlanning;
}


#pragma code_seg(".text$004118C0")
bool cSC4AdvisorCityPlanning::Init(int32_t id)
{
	if (cSC4AdvisorBase::Init(id))
	{
		mB8 = true;
		if (!mC0)
		{
			mC0 = true;
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget2 *>(this), 0xEA394B74);
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget2 *>(this), 0xCB3BE815);
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget2 *>(this), 0xEB3BE415);
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget2 *>(this), 0x2B3BE44A);
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget2 *>(this), 0x6B3BE6D8);
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget2 *>(this), 0x0B3BE81A);
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget2 *>(this), 0x8A394DC4);
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget2 *>(this), 0x4A490D33);
		}
		return true;
	}
	return false;
}

#pragma code_seg(".text$004119F0")
bool cSC4AdvisorCityPlanning::Shutdown()
{
	if (mC0)
	{
		mC0 = false;
			gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0xEA394B74);
			gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0xCB3BE815);
			gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0xEB3BE415);
			gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0x2B3BE44A);
			gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0x6B3BE6D8);
			gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0x0B3BE81A);
			gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0x8A394DC4);
			gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0x4A490D33);
	}
	return cSC4AdvisorBase::Shutdown();
}


#pragma code_seg(".text$00411C80")
bool cSC4AdvisorCityPlanning::Write(cIGZOStream &out)
{
	out.SetUint16(3);
	if (cSC4Advisor::Write(out))
	{
		out.SetSint32(mC4);
		out.SetSint32(mC8);
		out.SetSint32(mCC);
		out.SetSint32((int32_t)mD0.size());
		for (sRbNode *n = ((sRbMap *)&mD0)->head->left; n != ((sRbMap *)&mD0)->head;)
		{
			out.SetSint32(n->key);
			out.SetSint32(n->value);
			n = RbInc(n);
		}
	}
	return !out.GetError();
}

#pragma code_seg(".text$004123E0")
bool cSC4AdvisorCityPlanning::Read(cIGZIStream &in)
{
	uint16_t version;
	in.GetUint16(version);
	if (cSC4Advisor::Read(in))
	{
		in.GetSint32(mC4);
		in.GetSint32(mC8);
		in.GetSint32(mCC);
		if (version > 2)
		{
			mD0.clear();
			int32_t n;
			in.GetSint32(n);
			while (n != 0)
			{
				--n;
				int32_t k = 0, v = 0;
				in.GetSint32(k);
				in.GetSint32(v);
				mD0.insert(std::pair<const int32_t, int32_t>(k, v));
			}
		}
	}
	return !in.GetError();
}


#pragma code_seg(".text$00411F10")
int32_t cSC4AdvisorCityPlanning::GetLandmarkCount(int32_t key)
{
	std::map<int32_t, int32_t>::iterator it = mD0.find(key);
if (it != mD0.end())		return it->second;	return 0;
}

#pragma code_seg(".text$00411F50")
bool cSC4AdvisorCityPlanning::HasLandmark(int32_t key)
{
	std::map<int32_t, int32_t>::iterator it = mD0.find(key);
	bool r = it != mD0.end();
	return r;
}

#pragma code_seg()
