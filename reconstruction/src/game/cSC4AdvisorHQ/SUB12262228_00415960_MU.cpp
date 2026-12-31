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
struct sTextKey_00415960
{
	int32_t a, b, c;
	sTextKey_00415960() : a(0), b(0), c(0) {}
};

class cTextRefBase_00415960 : public cRZString
{
public:
	cTextRefBase_00415960();                  // 0x00603000 (vtable 0xA85478)
	cTextRefBase_00415960(uint32_t group, uint32_t instance, bool flag);   // 0x00603580
	void GetKey_00415960(sTextKey_00415960 *key) const;   // 0x00602F70
	int32_t keyA, keyB, keyC;
};

class cISC4AdviceSubject_00415960;

// ---- cSC4Advisor_00415960 (Mac: cSC4Advisor_00415960, 0x40D380-0x411000) and its derived class
// cSC4AdvisorBase_00415960 (Mac name; Windows vtable 0xA812CC). Layout (inferred):
// +0 cRZUnknown (vtable 0xA81204), +8 cISC4Advisor (0xA811B0), +0xC cIGZSerializable
// (0xA81194), +0x10 cIGZMessageTarget_00415960 (0xA81184), members from +0x14.
#include <map>
#include <list>
#include "cISC4Advisor.h"
#include "cRZMessage2Standard.h"

// reference-counting smart pointer with copy semantics (the framework's cRZAutoRefCount
// as used for containers: copy constructor AddRefs, assignment swaps references)
template <class T> class cAdvRef_00415960
{
public:
	cAdvRef_00415960() : p(0) {}
	cAdvRef_00415960(T *q) : p(q)
	{
		if (p)
			p->AddRef();
	}
	cAdvRef_00415960(const cAdvRef_00415960 &o) : p(o.p)
	{
		if (p)
			p->AddRef();
	}
	~cAdvRef_00415960()
	{
		if (p)
			p->Release();
	}
	cAdvRef_00415960 &operator=(const cAdvRef_00415960 &o)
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

class cIGZMessage2_00415960;
class cIGZMessageTarget_00415960 : public cIGZUnknown
{
public:
	virtual bool DoMessage(cIGZMessage2_00415960 *msg) = 0;
};

// the entries of the current-advice list (16 bytes)
struct sAdviceEntry_00415960
{
	cAdvRef_00415960<cISC4Advice> advice;
	int32_t f4, f8, fc;
};

struct cAdviceLess_00415960
{
	bool operator()(const cAdvRef_00415960<cISC4Advice> &a, const cAdvRef_00415960<cISC4Advice> &b) const;   // 0x0040D990
};

class cSC4Advisor_00415960 : public cRZUnknown, public cISC4Advisor, public cIGZSerializable, public cIGZMessageTarget_00415960
{
public:
	cSC4Advisor_00415960();                           // 0x0040FEA0
	virtual ~cSC4Advisor_00415960();                  // 0x0040F250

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

	virtual bool DoMessage(cIGZMessage2_00415960 *msg);

	virtual void simulate_day_00415960();             // Mac names
	virtual void simulate_day_events_00415960();
	virtual void simulate_month_00415960();

	void PostAdvisorMessage_00415960(uint32_t a, uint32_t b);   // 0x0040D910 (inferred name)
	void OnAdviceActivation_00415960(sAdviceEntry_00415960 *entry);     // 0x0040DF20 (Mac: on_advice_activation)
	void OnAdviceDeactivation_00415960(sAdviceEntry_00415960 *entry);   // 0x0040DF90 (Mac: on_advice_deactivation)
	void SimulateDayBase_00415960();                  // 0x0040F460 (non-virtual alias of simulate_day_00415960, for calls)

protected:
	int32_t m14;                              // +0x14
	cSLString mName;                           // +0x18
	cSLString mPersonalName;                   // +0x38
	int32_t m58, mDay, mID, mCursor, m68;     // +0x58 .. +0x68 (+0x5C = current day, +0x60 = id)
	std::map<uint32_t, int32_t> m6c;          // +0x6C
	std::map<cAdvRef_00415960<cISC4Advice>, int32_t, cAdviceLess_00415960> mPending;   // +0x78
	std::vector<sAdviceEntry_00415960> mAdvices;       // +0x84
	int32_t mHeadIndex;                       // +0x90
	bool mHeadGender;                         // +0x94
	std::vector<int32_t> mHeads0;             // +0x98
	std::vector<int32_t> mHeads1;             // +0xA4
	std::list<std::pair<int32_t, cAdvRef_00415960<cIGZUnknown> > > mB0;   // +0xB0
	bool mB4;                                 // +0xB4
};

// the derived advisor class (Mac name: cSC4AdvisorBase_00415960; vtable 0xA812CC)
class cSC4AdvisorBase_00415960 : public cSC4Advisor_00415960
{
public:
	cSC4AdvisorBase_00415960();                       // 0x0040FFF0
	virtual ~cSC4AdvisorBase_00415960();              // 0x0040FCC0

	virtual bool Init(int32_t id);
	virtual bool Shutdown();
	virtual bool DoMessage(cIGZMessage2_00415960 *msg);
	virtual void simulate_day_00415960();
	virtual void simulate_month_00415960();
	virtual void update_variables_00415960();

protected:
	bool mB8;                                 // +0xB8
	bool mB9;                                 // +0xB9
	int32_t mBC;                              // +0xBC
};

// ---- stand-in service interfaces (only the used slots)
class cISC4SimpleOccupant_00415960 : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05_00415960() = 0; virtual void *AsPropertyHolder_00415960() = 0;
	virtual uint32_t GetType() = 0;                      // +0x1C
	virtual void S08() = 0; virtual void S09_00415960() = 0; virtual void S10_00415960() = 0; virtual void S11_00415960() = 0;
	virtual void S12() = 0; virtual void S13_00415960() = 0; virtual void S14_00415960() = 0; virtual void S15_00415960() = 0;
	virtual void S16() = 0; virtual void S17_00415960() = 0; virtual void S18() = 0; virtual void S19() = 0;
	virtual void S20() = 0; virtual void S21() = 0;
	virtual bool IsOccupantGroup_00415960(uint32_t group) = 0;   // +0x58
};

// raw red-black tree node/header (STLport _Rb_tree layout), for iteration the original inlined
struct sRbNode_00415960
{
	char color;
	sRbNode_00415960 *parent, *left, *right;
	int32_t key, value;
};
inline sRbNode_00415960 *RbInc_00415960(sRbNode_00415960 *x)
{
	if (x->right != 0)
	{
		x = x->right;
		while (x->left != 0)
			x = x->left;
	}
	else
	{
		sRbNode_00415960 *y = x->parent;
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
template <class T> class cAdvKeyRef_00415960
{
public:
	cAdvKeyRef_00415960(T *q) : p(q)
	{
		if (p)
			p->AddRef();
	}
	~cAdvKeyRef_00415960()
	{
		if (p)
			p->Release();
	}
	T *const p;
};
inline const cAdvRef_00415960<cISC4Advice> &AdvKey_00415960(const cAdvKeyRef_00415960<cISC4Advice> &k)
{
	return *(const cAdvRef_00415960<cISC4Advice> *)&k;
}

// ---- cSC4AdvisorHQ_00415960 (vtable 0xA81FDC); member +0xC0 (bool)
class cSC4AdvisorHQ_00415960 : public cSC4AdvisorBase_00415960
{
public:
	cSC4AdvisorHQ_00415960() : mC0_00415960(false) {}            // inline in the factory (0x00413D40)
	virtual ~cSC4AdvisorHQ_00415960() {}                // scalar deleting destructor at 0x00413D90

	virtual bool Init(int32_t id);             // 0x00415A00
	virtual bool Shutdown();                   // 0x00413EE0
	virtual uint32_t GetGZCLSID();             // 0x00413D30
	virtual bool DoMessage(cIGZMessage2_00415960 *msg); // 0x00415960
	virtual void update_variables_00415960();           // 0x00415480
	void update_occupant_variables_00415960();          // 0x00414290
protected:
	bool mC0_00415960;                                  // +0xC0
};

#pragma code_seg(".text$00415960")
bool cSC4AdvisorHQ_00415960::DoMessage(cIGZMessage2_00415960 *pmsg)
{
	cRZMessage2Standard *msg = (cRZMessage2Standard *)pmsg;
	switch (msg->GetType())
	{
	case 0xCA8F3DB6:
		if (mBC & 1)
			update_occupant_variables_00415960();
		mBC = 0;
		cSC4AdvisorBase_00415960::DoMessage(pmsg); break;
	case 0x99EF1142:
	case 0x99EF1143:
	{
		cISC4SimpleOccupant_00415960 *occ = (cISC4SimpleOccupant_00415960 *)msg->GetVoid1();
		if (occ->GetType() == 0x278128A0)
		{
			if (mBC == 0)
				PostAdvisorMessage_00415960(0, 0);
			mBC |= 1;
		}
		cSC4AdvisorBase_00415960::DoMessage(pmsg); break;
	}
	default: return cSC4AdvisorBase_00415960::DoMessage(pmsg);
	}
	return true;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
