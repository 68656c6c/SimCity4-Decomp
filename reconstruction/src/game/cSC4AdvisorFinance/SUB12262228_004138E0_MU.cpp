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
#include "cIGZOStream.h"
#include "cIGZIStream.h"
#include "cIGZSerializable.h"
#include "cISC4Advice.h"
#include "cSLString.h"

// event subject (location/object) of an advice; only the used slots
                   // 0x00B207C4

// text reference: a cRZString plus a three-word key (class derived from cRZString,
// vtable 0x00A812F8; constructor at 0x00417A30)
struct sTextKey_004138E0
{
	int32_t a, b, c;
	sTextKey_004138E0() : a(0), b(0), c(0) {}
};

class cTextRefBase_004138E0 : public cRZString
{
public:
	cTextRefBase_004138E0();                  // 0x00603000 (vtable 0xA85478)
	cTextRefBase_004138E0(uint32_t group, uint32_t instance, bool flag);   // 0x00603580
	void GetKey_004138E0(sTextKey_004138E0 *key) const;   // 0x00602F70
	int32_t keyA, keyB, keyC;
};

class cISC4AdviceSubject_004138E0;

// ---- cSC4Advisor_004138E0 (Mac: cSC4Advisor_004138E0, 0x40D380-0x411000) and its derived class
// cSC4AdvisorBase_004138E0 (Mac name; Windows vtable 0xA812CC). Layout (inferred):
// +0 cRZUnknown (vtable 0xA81204), +8 cISC4Advisor (0xA811B0), +0xC cIGZSerializable
// (0xA81194), +0x10 cIGZMessageTarget_004138E0 (0xA81184), members from +0x14.
#include <map>
#include <list>
#include "cISC4Advisor.h"
#include "cRZMessage2Standard.h"

// reference-counting smart pointer with copy semantics (the framework's cRZAutoRefCount
// as used for containers: copy constructor AddRefs, assignment swaps references)
template <class T> class cAdvRef_004138E0
{
public:
	cAdvRef_004138E0() : p(0) {}
	cAdvRef_004138E0(T *q) : p(q)
	{
		if (p)
			p->AddRef();
	}
	cAdvRef_004138E0(const cAdvRef_004138E0 &o) : p(o.p)
	{
		if (p)
			p->AddRef();
	}
	~cAdvRef_004138E0()
	{
		if (p)
			p->Release();
	}
	cAdvRef_004138E0 &operator=(const cAdvRef_004138E0 &o)
	{
		if (&o != this)
		{
			T *q = o.p;
			T *old = p;
			if (q != old)
			{
				if (q)
					q->AddRef();
				p = q;
				if (old)
					old->Release();
			}
		}
		return *this;
	}
	T *operator->() const { return p; }
	operator T *() const { return p; }
	void **AsPPVoid()
	{
		if (p)
		{
			T *old = p;
			p = 0;
			old->Release();
		}
		return (void **)&p;
	}
	T *p;
};

class cIGZMessage2_004138E0;
class cIGZMessageTarget_004138E0 : public cIGZUnknown
{
public:
	virtual bool DoMessage(cIGZMessage2_004138E0 *msg) = 0;
};

// the entries of the current-advice list (16 bytes)
struct sAdviceEntry_004138E0
{
	cAdvRef_004138E0<cISC4Advice> advice;
	int32_t f4, f8, fc;
};

struct cAdviceLess_004138E0
{
	bool operator()(const cAdvRef_004138E0<cISC4Advice> &a, const cAdvRef_004138E0<cISC4Advice> &b) const;   // 0x0040D990
};

class cSC4Advisor_004138E0 : public cRZUnknown, public cISC4Advisor, public cIGZSerializable, public cIGZMessageTarget_004138E0
{
public:
	cSC4Advisor_004138E0();                           // 0x0040FEA0
	virtual ~cSC4Advisor_004138E0();                  // 0x0040F250

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef() { return cRZUnknown::AddRef(); }
	virtual uint32_t Release() { return cRZUnknown::Release(); }

	virtual bool Init(int32_t id);
	virtual bool Shutdown();
	virtual int32_t GetID() const;
	virtual cRZString *GetName() const;
	virtual bool SetName(const cIGZString &name);
	virtual cRZString *GetPersonalName() const;
	virtual bool SetPersonalName(const cIGZString &name);
	virtual std::list<std::pair<int32_t, cRZAutoRefCount<cISC4Advice> > > &GetCurrentAdvices() const;
	virtual std::list<std::pair<int32_t, cRZAutoRefCount<cISC4Advice> > > &GetCurrentAdvices();
	virtual cISC4Advice *GetAdviceByGUID(int32_t guid);
	virtual cISC4Advice *GetAdviceBySessionID(int32_t sessionID) const;
	virtual bool Simulate(int32_t mode);
	virtual int32_t GetHeadAnimCount(bool gender);
	virtual bool SetHeadAnim(bool gender, int32_t anim);
	virtual int32_t GetHeadAnimID(int32_t index);
	virtual bool PushEvent(int32_t guid, cISC4AdviceSubject *subject);
	virtual bool CommandWouldTrigger(uint32_t commandID);
	virtual bool RetireAdvice(cISC4Advice *advice);

	virtual bool Write(cIGZOStream &out);
	virtual bool Read(cIGZIStream &in);
	virtual uint32_t GetGZCLSID();

	virtual bool DoMessage(cIGZMessage2_004138E0 *msg);

	virtual void simulate_day_004138E0();             // Mac names
	virtual void simulate_day_events_004138E0();
	virtual void simulate_month_004138E0();

	void PostAdvisorMessage_004138E0(uint32_t a, uint32_t b);   // 0x0040D910 (inferred name)
	void OnAdviceActivation_004138E0(sAdviceEntry_004138E0 *entry);     // 0x0040DF20 (Mac: on_advice_activation)
	void OnAdviceDeactivation_004138E0(sAdviceEntry_004138E0 *entry);   // 0x0040DF90 (Mac: on_advice_deactivation)
	void SimulateDayBase_004138E0();                  // 0x0040F460 (non-virtual alias of simulate_day_004138E0, for calls)

protected:
	int32_t m14;                              // +0x14
	cSLString mName;                           // +0x18
	cSLString mPersonalName;                   // +0x38
	int32_t m58, mDay, mID, mCursor, m68;     // +0x58 .. +0x68 (+0x5C = current day, +0x60 = id)
	std::map<uint32_t, int32_t> m6c;          // +0x6C
	std::map<cAdvRef_004138E0<cISC4Advice>, int32_t, cAdviceLess_004138E0> mPending;   // +0x78
	std::vector<sAdviceEntry_004138E0> mAdvices;       // +0x84
	int32_t mHeadIndex;                       // +0x90
	bool mHeadGender;                         // +0x94
	std::vector<int32_t> mHeads0;             // +0x98
	std::vector<int32_t> mHeads1;             // +0xA4
	std::list<std::pair<int32_t, cAdvRef_004138E0<cIGZUnknown> > > mB0;   // +0xB0
	bool mB4;                                 // +0xB4
};

// the derived advisor class (Mac name: cSC4AdvisorBase_004138E0; vtable 0xA812CC)
class cSC4AdvisorBase_004138E0 : public cSC4Advisor_004138E0
{
public:
	cSC4AdvisorBase_004138E0();                       // 0x0040FFF0
	virtual ~cSC4AdvisorBase_004138E0();              // 0x0040FCC0

	virtual bool Init(int32_t id);
	virtual bool Shutdown();
	virtual bool DoMessage(cIGZMessage2_004138E0 *msg);
	virtual void simulate_day_004138E0();
	virtual void simulate_month_004138E0();
	virtual void update_variables_004138E0();

protected:
	bool mB8;                                 // +0xB8
	bool mB9;                                 // +0xB9
	int32_t mBC;                              // +0xBC
};

// ---- stand-in service interfaces (only the used slots)
class cISC4SimpleOccupant_004138E0 : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05_004138E0() = 0; virtual void *AsPropertyHolder_004138E0() = 0;
	virtual uint32_t GetType() = 0;                      // +0x1C
	virtual void S08() = 0; virtual void S09_004138E0() = 0; virtual void S10_004138E0() = 0; virtual void S11_004138E0() = 0;
	virtual void S12() = 0; virtual void S13_004138E0() = 0; virtual void S14_004138E0() = 0; virtual void S15_004138E0() = 0;
	virtual void S16() = 0; virtual void S17_004138E0() = 0; virtual void S18() = 0; virtual void S19() = 0;
	virtual void S20() = 0; virtual void S21() = 0;
	virtual bool IsOccupantGroup_004138E0(uint32_t group) = 0;   // +0x58
};

// raw red-black tree node/header (STLport _Rb_tree layout), for iteration the original inlined
struct sRbNode_004138E0
{
	char color;
	sRbNode_004138E0 *parent, *left, *right;
	int32_t key, value;
};
inline sRbNode_004138E0 *RbInc_004138E0(sRbNode_004138E0 *x)
{
	if (x->right != 0)
	{
		x = x->right;
		while (x->left != 0)
			x = x->left;
	}
	else
	{
		sRbNode_004138E0 *y = x->parent;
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
template <class T> class cAdvKeyRef_004138E0
{
public:
	cAdvKeyRef_004138E0(T *q) : p(q)
	{
		if (p)
			p->AddRef();
	}
	~cAdvKeyRef_004138E0()
	{
		if (p)
			p->Release();
	}
	T *const p;
};
inline const cAdvRef_004138E0<cISC4Advice> &AdvKey_004138E0(const cAdvKeyRef_004138E0<cISC4Advice> &k)
{
	return *(const cAdvRef_004138E0<cISC4Advice> *)&k;
}
class cSC4AdvisorFinance_004138E0 : public cSC4AdvisorBase_004138E0
{
public:
	cSC4AdvisorFinance_004138E0() : mC0_004138E0(false) {}
	virtual ~cSC4AdvisorFinance_004138E0() {}

	virtual bool Init(int32_t id);             // 0x00413970 (folded with cSC4AdvisorCitySituations::Init)
	virtual bool Shutdown();                   // 0x004136A0 (folded)
	virtual uint32_t GetGZCLSID();             // 0x004138D0
	virtual bool DoMessage(cIGZMessage2_004138E0 *msg); // 0x004138E0
	virtual void update_variables_004138E0();           // 0x00413A10
protected:
	bool mC0_004138E0;                                  // +0xC0
};
#pragma code_seg(".text$004138E0")
bool cSC4AdvisorFinance_004138E0::DoMessage(cIGZMessage2_004138E0 *pmsg)
{
	cRZMessage2Standard *msg = (cRZMessage2Standard *)pmsg;
	int32_t type = msg->GetType();
	switch (type)
	{
	case (int32_t)0xCA8F3DB6:
		mBC = 0;
		cSC4AdvisorBase_004138E0::DoMessage(pmsg);
		break;
	case 0x99EF1142:
	case 0x99EF1143:
	{
		cISC4SimpleOccupant_004138E0 *occ = (cISC4SimpleOccupant_004138E0 *)msg->GetVoid1();
		if (occ->GetType() == 0x278128A0)
		{
			if (mBC == 0)
				PostAdvisorMessage_004138E0(0, 0);
			mBC |= 1;
		}
		cSC4AdvisorBase_004138E0::DoMessage(pmsg);
		break;
	}
	default:
		return cSC4AdvisorBase_004138E0::DoMessage(pmsg);
	}
	return true;
}

#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
