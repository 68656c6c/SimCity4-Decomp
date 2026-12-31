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
#include "cGZPersistResourceKey.h"
#include "cIGZIStream.h"
#include "cIGZOStream.h"
#include "cIGZSerializable.h"
#include "cISC4Advice.h"
#include "cSLString.h"

// event subject (location/object) of an advice; only the used slots
                   // 0x00B207C4

// text reference: a cRZString plus a three-word key (class derived from cRZString,
// vtable 0x00A812F8; constructor at 0x00417A30)
struct sTextKey_004121D0
{
	int32_t a, b, c;
	sTextKey_004121D0() : a(0), b(0), c(0) {}
};

class cTextRefBase_004121D0 : public cRZString
{
public:
	cTextRefBase_004121D0();                  // 0x00603000 (vtable 0xA85478)
	cTextRefBase_004121D0(uint32_t group, uint32_t instance, bool flag);   // 0x00603580
	void GetKey_004121D0(sTextKey_004121D0 *key) const;   // 0x00602F70
	int32_t keyA, keyB, keyC;
};

class cISC4AdviceSubject_004121D0;

// ---- cSC4Advisor_004121D0 (Mac: cSC4Advisor_004121D0, 0x40D380-0x411000) and its derived class
// cSC4AdvisorBase_004121D0 (Mac name; Windows vtable 0xA812CC). Layout (inferred):
// +0 cRZUnknown (vtable 0xA81204), +8 cISC4Advisor (0xA811B0), +0xC cIGZSerializable
// (0xA81194), +0x10 cIGZMessageTarget_004121D0 (0xA81184), members from +0x14.
#include <map>
#include <set>
#include <list>
#include "cISC4BuildingOccupant.h"
#include "cISC4Advisor.h"
#include "cISC4BuildingDevelopmentSimulator.h"
#include "cRZMessage2Standard.h"

// reference-counting smart pointer with copy semantics (the framework's cRZAutoRefCount
// as used for containers: copy constructor AddRefs, assignment swaps references)
template <class T> class cAdvRef_004121D0
{
public:
	cAdvRef_004121D0() : p(0) {}
	cAdvRef_004121D0(T *q) : p(q)
	{
		if (p)
			p->AddRef();
	}
	cAdvRef_004121D0(const cAdvRef_004121D0 &o) : p(o.p)
	{
		if (p)
			p->AddRef();
	}
	~cAdvRef_004121D0()
	{
		if (p)
			p->Release();
	}
	cAdvRef_004121D0 &operator=(const cAdvRef_004121D0 &o)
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

class cIGZMessage2_004121D0;
class cIGZMessageTarget_004121D0 : public cIGZUnknown
{
public:
	virtual bool DoMessage(cIGZMessage2_004121D0 *msg) = 0;
};

// the entries of the current-advice list (16 bytes)
struct sAdviceEntry_004121D0
{
	cAdvRef_004121D0<cISC4Advice> advice;
	int32_t f4, f8, fc;
};

struct cAdviceLess_004121D0
{
	bool operator()(const cAdvRef_004121D0<cISC4Advice> &a, const cAdvRef_004121D0<cISC4Advice> &b) const;   // 0x0040D990
};

class cSC4Advisor_004121D0 : public cRZUnknown, public cISC4Advisor, public cIGZSerializable, public cIGZMessageTarget_004121D0
{
public:
	cSC4Advisor_004121D0();                           // 0x0040FEA0
	virtual ~cSC4Advisor_004121D0();                  // 0x0040F250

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

	virtual bool DoMessage(cIGZMessage2_004121D0 *msg);

	virtual void simulate_day_004121D0();             // Mac names
	virtual void simulate_day_events_004121D0();
	virtual void simulate_month_004121D0();

	void PostAdvisorMessage_004121D0(uint32_t a, uint32_t b);   // 0x0040D910 (inferred name)
	void OnAdviceActivation_004121D0(sAdviceEntry_004121D0 *entry);     // 0x0040DF20 (Mac: on_advice_activation)
	void OnAdviceDeactivation_004121D0(sAdviceEntry_004121D0 *entry);   // 0x0040DF90 (Mac: on_advice_deactivation)
	void SimulateDayBase_004121D0();                  // 0x0040F460 (non-virtual alias of simulate_day_004121D0, for calls)

protected:
	int32_t m14;                              // +0x14
	cSLString mName;                           // +0x18
	cSLString mPersonalName;                   // +0x38
	int32_t m58, mDay, mID, mCursor, m68;     // +0x58 .. +0x68 (+0x5C = current day, +0x60 = id)
	std::map<uint32_t, int32_t> m6c;          // +0x6C
	std::map<cAdvRef_004121D0<cISC4Advice>, int32_t, cAdviceLess_004121D0> mPending;   // +0x78
	std::vector<sAdviceEntry_004121D0> mAdvices;       // +0x84
	int32_t mHeadIndex;                       // +0x90
	bool mHeadGender;                         // +0x94
	std::vector<int32_t> mHeads0;             // +0x98
	std::vector<int32_t> mHeads1;             // +0xA4
	std::list<std::pair<int32_t, cAdvRef_004121D0<cIGZUnknown> > > mB0;   // +0xB0
	bool mB4;                                 // +0xB4
};

// the derived advisor class (Mac name: cSC4AdvisorBase_004121D0; vtable 0xA812CC)
class cSC4AdvisorBase_004121D0 : public cSC4Advisor_004121D0
{
public:
	cSC4AdvisorBase_004121D0();                       // 0x0040FFF0
	virtual ~cSC4AdvisorBase_004121D0();              // 0x0040FCC0

	virtual bool Init(int32_t id);
	virtual bool Shutdown();
	virtual bool DoMessage(cIGZMessage2_004121D0 *msg);
	virtual void simulate_day_004121D0();
	virtual void simulate_month_004121D0();
	virtual void update_variables_004121D0();

protected:
	bool mB8;                                 // +0xB8
	bool mB9;                                 // +0xB9
	int32_t mBC;                              // +0xBC
};

// ---- stand-in service interfaces (only the used slots)
class cISC4SimpleOccupant_004121D0 : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05_004121D0() = 0; virtual void *AsPropertyHolder_004121D0() = 0;
	virtual uint32_t GetType() = 0;                      // +0x1C
	virtual void S08() = 0; virtual void S09_004121D0() = 0; virtual void S10_004121D0() = 0; virtual void S11_004121D0() = 0;
	virtual void S12() = 0; virtual void S13_004121D0() = 0; virtual void S14_004121D0() = 0; virtual void S15_004121D0() = 0;
	virtual void S16() = 0; virtual void S17_004121D0() = 0; virtual void S18() = 0; virtual void S19() = 0;
	virtual void S20() = 0; virtual void S21() = 0;
	virtual bool IsOccupantGroup(uint32_t group) = 0;   // +0x58
};

// raw red-black tree node/header (STLport _Rb_tree layout), for iteration the original inlined
struct sRbNode_004121D0
{
	char color;
	sRbNode_004121D0 *parent, *left, *right;
	int32_t key, value;
};
inline sRbNode_004121D0 *RbInc_004121D0(sRbNode_004121D0 *x)
{
	if (x->right != 0)
	{
		x = x->right;
		while (x->left != 0)
			x = x->left;
	}
	else
	{
		sRbNode_004121D0 *y = x->parent;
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
template <class T> class cAdvKeyRef_004121D0
{
public:
	cAdvKeyRef_004121D0(T *q) : p(q)
	{
		if (p)
			p->AddRef();
	}
	~cAdvKeyRef_004121D0()
	{
		if (p)
			p->Release();
	}
	T *const p;
};
inline const cAdvRef_004121D0<cISC4Advice> &AdvKey_004121D0(const cAdvKeyRef_004121D0<cISC4Advice> &k)
{
	return *(const cAdvRef_004121D0<cISC4Advice> *)&k;
}

class cSC4AdvisorCityPlanning_004121D0 : public cSC4AdvisorBase_004121D0
{
public:
	cSC4AdvisorCityPlanning_004121D0();                       // 0x00412100
	virtual ~cSC4AdvisorCityPlanning_004121D0();              // 0x00411E70

	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x00411810
	virtual bool Init(int32_t id);                   // 0x004118C0
	virtual bool Shutdown();                         // 0x004119F0
	virtual bool Write(cIGZOStream &out);            // 0x00411C80
	virtual bool Read(cIGZIStream &in);              // 0x004123E0
	virtual uint32_t GetGZCLSID();                   // 0x00411800
	virtual bool DoMessage(cIGZMessage2_004121D0 *msg);       // 0x004121D0
	virtual void update_variables_004121D0();                 // 0x00412530

	void update_occupant_variables_004121D0();                // 0x00411BC0
	int32_t GetLandmarkCount_004121D0(int32_t key);           // 0x00411F10
	bool HasLandmark_004121D0(int32_t key);                   // 0x00411F50

protected:
	bool mC0;                                         // +0xC0
	int32_t mC4, mC8, mCC;                            // +0xC4 buildings, parks, recreation counts
	std::map<int32_t, int32_t> mD0;                   // +0xD0
};

extern cISC4BuildingDevelopmentSimulator *gBuildingDevelopmentSimulator_004121D0;   // 0x00B43D68

#pragma code_seg(".text$004121D0")
bool cSC4AdvisorCityPlanning_004121D0::DoMessage(cIGZMessage2_004121D0 *message2)
{
	cRZMessage2Standard *message = reinterpret_cast<cRZMessage2Standard *>(message2);
	int32_t type = message->GetType();
	switch (type)
	{
	case 0xCA8F3DB6:
		if (mBC & 1)
			update_occupant_variables_004121D0();
		mBC = 0;
		cSC4AdvisorBase_004121D0::DoMessage(message2);
		break;
	case 0x99EF1142:
	case 0x99EF1143:
		{
			cISC4SimpleOccupant_004121D0 *occupant = static_cast<cISC4SimpleOccupant_004121D0 *>(message->GetVoid1());
			if (occupant->GetType() == 0x278128A0)
			{
				if (type == (int32_t)0x99EF1142)
					++mC4;
				else
					--mC4;
				if (occupant->IsOccupantGroup(0x1006))
				{
					if (type == (int32_t)0x99EF1142)
						++mC8;
					else
						--mC8;
				}
				if (occupant->IsOccupantGroup(0x1006))
				{
					if (type == (int32_t)0x99EF1142)
						++mCC;
					else
						--mCC;
				}
				if (occupant->IsOccupantGroup(0x150A))
				{
					cRZAutoRefCount<cISC4BuildingOccupant> building;
					cGZPersistResourceKey key;
					if (occupant->QueryInterface(0x87DDA3A9, building.AsPPVoid()))
					{
						cISC4BuildingDevelopmentSimulator *simulator = gBuildingDevelopmentSimulator_004121D0;
						if (simulator && simulator->GetBuildingKeyFromType(building->GetBuildingType(), key))
						{
							std::map<int32_t, int32_t>::iterator it = mD0.find(key.instance);
							if (type == (int32_t)0x99EF1143)
							{
								if (it != mD0.end())
									--it->second;
							}
							else
							{
								if (it == mD0.end())
									it = mD0.insert(std::pair<const int32_t, int32_t>(key.instance, 0)).first;
								++it->second;
							}
						}
					}
				}
				if (mBC == 0)
					PostAdvisorMessage_004121D0(0, 0);
				mBC |= 1;
				cSC4AdvisorBase_004121D0::DoMessage(message2);
			}
			break;
		}
	default:
		return cSC4AdvisorBase_004121D0::DoMessage(message2);
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
