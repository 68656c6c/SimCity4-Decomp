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
#include "cIGZIStream.h"
#include "cIGZMessageTarget.h"
#include "cIGZOStream.h"
#include "cIGZSerializable.h"
#include "cIGZString.h"
#include "cISC4Advice.h"
#include "cSLString.h"

// event subject (location/object) of an advice; only the used slots
                   // 0x00B207C4

// text reference: a cRZString plus a three-word key (class derived_0040F3A0 from cRZString,
// vtable 0x00A812F8; constructor at 0x00417A30)
struct sTextKey_0040F3A0
{
	int32_t a, b, c;
	sTextKey_0040F3A0() : a(0), b(0), c(0) {}
};

class cTextRefBase_0040F3A0 : public cRZString
{
public:
	cTextRefBase_0040F3A0();                  // 0x00603000 (vtable 0xA85478)
	cTextRefBase_0040F3A0(uint32_t group, uint32_t instance, bool flag);   // 0x00603580
	void GetKey(sTextKey_0040F3A0 *key) const;   // 0x00602F70
	int32_t keyA, keyB, keyC;
};

class cISC4AdviceSubject_0040F3A0;

// ---- cSC4Advisor_0040F3A0 (Mac: cSC4Advisor_0040F3A0, 0x40D380-0x411000) and its derived_0040F3A0 class
// cSC4AdvisorBase (Mac name; Windows vtable 0xA812CC). Layout (inferred):
// +0 cRZUnknown (vtable 0xA81204), +8 cISC4Advisor_0040F3A0 (0xA811B0), +0xC cIGZSerializable
// (0xA81194), +0x10 cIGZMessageTarget (0xA81184), members from +0x14.
#include <map>
#include <list>
#include "cISCLua.h"

// reference-counting smart pointer with copy semantics (the framework's cRZAutoRefCount
// as used for containers: copy constructor AddRefs, assignment swaps references)
template <class T_0040F3A0> class cAdvRef_0040F3A0
{
public:
	cAdvRef_0040F3A0() : p(0) {}
	cAdvRef_0040F3A0(T_0040F3A0 *q) : p(q)
	{
		if (p)
			p->AddRef();
	}
	cAdvRef_0040F3A0(const cAdvRef_0040F3A0 &o) : p(o.p)
	{
		if (p)
			p->AddRef();
	}
	~cAdvRef_0040F3A0()
	{
		if (p)
			p->Release();
	}
	cAdvRef_0040F3A0 &operator=(const cAdvRef_0040F3A0 &o)
	{
		if (&o != this)
		{
			T_0040F3A0 *q = o.p;
			T_0040F3A0 *old = p;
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
	T_0040F3A0 *operator->() const { return p; }
	operator T_0040F3A0 *() const { return p; }
	void **AsPPVoid()
	{
		if (p)
		{
			T_0040F3A0 *old = p;
			p = 0;
			old->Release();
		}
		return (void **)&p;
	}
	T_0040F3A0 *p;
};

class cGZMessage;

class cISC4Advisor_0040F3A0 : public cIGZUnknown
{
public:
	virtual bool Init(int32_t id) = 0;
	virtual bool Shutdown() = 0;
	virtual int32_t GetID() const = 0;
	virtual cSLString *GetName() const = 0;
	virtual void SetName(const cIGZString &name) = 0;
	virtual cSLString *GetPersonalName() const = 0;
	virtual void SetPersonalName(const cIGZString &name) = 0;
	virtual void *GetCurrentAdvices() const = 0;
	virtual void *GetCurrentAdvices() = 0;
	virtual cISC4Advice *GetAdviceByGUID(int32_t guid) = 0;
	virtual cISC4Advice *GetAdviceBySessionID(int32_t sessionID) const = 0;
	virtual bool Simulate(int32_t mode) = 0;
	virtual int32_t GetHeadAnimCount(bool gender) = 0;
	virtual bool SetHeadAnim(bool gender, int32_t anim) = 0;
	virtual int32_t GetHeadAnimID(int32_t index) = 0;
	virtual bool PushEvent(int32_t guid, cIGZUnknown *subject) = 0;
	virtual bool CommandWouldTrigger(uint32_t commandID) = 0;
	virtual bool RetireAdvice(cISC4Advice *advice) = 0;

	bool InitBase(int32_t id);               // 0x00410100 (non-virtual alias of cSC4Advisor_0040F3A0::Init, for calls)
	bool ShutdownBase();                     // 0x0040ED30 (non-virtual alias of cSC4Advisor_0040F3A0::Shutdown, for calls)
};

// the entries of the current-advice list (16 bytes)
struct sAdviceEntry_0040F3A0
{
	cAdvRef_0040F3A0<cISC4Advice> advice;
	int32_t f4, f8, fc;
};

struct cAdviceLess_0040F3A0
{
	bool operator()(const cAdvRef_0040F3A0<cISC4Advice> &a, const cAdvRef_0040F3A0<cISC4Advice> &b) const;   // 0x0040D990
};

class cSC4Advisor_0040F3A0 : public cRZUnknown, public cISC4Advisor_0040F3A0, public cIGZSerializable, public cIGZMessageTarget
{
public:
	cSC4Advisor_0040F3A0();                           // 0x0040FEA0
	virtual ~cSC4Advisor_0040F3A0();                  // 0x0040F250

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef() { return cRZUnknown::AddRef(); }
	virtual uint32_t Release() { return cRZUnknown::Release(); }

	virtual bool Init(int32_t id);
	virtual bool Shutdown();
	virtual int32_t GetID() const;
	virtual cSLString *GetName() const;
	virtual void SetName(const cIGZString &name);
	virtual cSLString *GetPersonalName() const;
	virtual void SetPersonalName(const cIGZString &name);
	virtual void *GetCurrentAdvices() const;
	virtual void *GetCurrentAdvices();
	virtual cISC4Advice *GetAdviceByGUID(int32_t guid);
	virtual cISC4Advice *GetAdviceBySessionID(int32_t sessionID) const;
	virtual bool Simulate(int32_t mode);
	virtual int32_t GetHeadAnimCount(bool gender);
	virtual bool SetHeadAnim(bool gender, int32_t anim);
	virtual int32_t GetHeadAnimID(int32_t index);
	virtual bool PushEvent(int32_t guid, cIGZUnknown *subject);
	virtual bool CommandWouldTrigger(uint32_t commandID);
	virtual bool RetireAdvice(cISC4Advice *advice);

	virtual bool Write(cIGZOStream &out);
	virtual bool Read(cIGZIStream &in);
	virtual uint32_t GetGZCLSID();

	virtual bool DoMessage(cGZMessage &msg);

	virtual void simulate_day();             // Mac names
	virtual void simulate_day_events();
	virtual void simulate_month();

	void PostAdvisorMessage(uint32_t a, uint32_t b);   // 0x0040D910 (inferred name)
	void OnAdviceActivation(sAdviceEntry_0040F3A0 *entry);     // 0x0040DF20 (Mac: on_advice_activation)
	void OnAdviceDeactivation(sAdviceEntry_0040F3A0 *entry);   // 0x0040DF90 (Mac: on_advice_deactivation)
	void SimulateDayBase();                  // 0x0040F460 (non-virtual alias of simulate_day, for calls)

protected:
	int32_t m14;                              // +0x14
	cSLString mName;                           // +0x18
	cSLString mPersonalName;                   // +0x38
	int32_t m58, mDay, mID, mCursor, m68;     // +0x58 .. +0x68 (+0x5C = current day, +0x60 = id)
	std::multimap<int32_t, int32_t> m6c;          // +0x6C
	std::map<cAdvRef_0040F3A0<cISC4Advice>, int32_t, cAdviceLess_0040F3A0> mPending;   // +0x78
	std::vector<sAdviceEntry_0040F3A0> mAdvices;       // +0x84
	int32_t mHeadIndex;                       // +0x90
	bool mHeadGender;                         // +0x94
	std::vector<int32_t> mHeads0;             // +0x98
	std::vector<int32_t> mHeads1;             // +0xA4
	std::list<std::pair<int32_t, cAdvRef_0040F3A0<cIGZUnknown> > > mB0;   // +0xB0
	bool mB4;                                 // +0xB4
};

class cISC4AdvisorSystemX_0040F3A0 : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05() = 0; virtual void S06() = 0;
	virtual void S07() = 0; virtual void S08() = 0; virtual void S09() = 0;
	virtual cISCLua *GetScriptingContext() = 0;             // +0x28
};
extern cISC4AdvisorSystemX_0040F3A0 *gAdvisorSystemX;   // 0x00B207C0
extern const char *gHeadTableName;             // 0x00B07C98

// Table reader (Mac-less; names inferred): +0 lua stack top, +4 stack index, +8 Lua wrapper,
// +0xC valid flag, +0x10 a cRZString holding the last string read.
struct sLuaStr_0040F3A0
{
	const void *vptr;
	std::string str;
	uint32_t refCount;
};

class cLuaTableReader_0040F3A0
{
public:
	cLuaTableReader_0040F3A0(cISCLua *lua, const char *globalName, int index);   // 0x004084E0
	__forceinline ~cLuaTableReader_0040F3A0() {}
	int GetInt(int index);                    // 0x0040D330
	int mTop;
	int mTable;
	cISCLua *mLua;
	bool mValid;
	sLuaStr_0040F3A0 mString;
};

#pragma code_seg(".text$0040F3A0")
int32_t cSC4Advisor_0040F3A0::GetHeadAnimID(int32_t index)
{
	std::vector<int32_t> &heads = mHeadGender ? mHeads0 : mHeads1;
	if (mHeadIndex >= 0 && (uint32_t)mHeadIndex < heads.size())
	{
		cISCLua *lua = gAdvisorSystemX->GetScriptingContext();
		cLuaTableReader_0040F3A0 reader(lua, gHeadTableName, heads[mHeadIndex]);
		if (reader.mValid)
		{
			int value = reader.GetInt(index);
			reader.mLua->SetTop(reader.mTop);
			return value;
		}
	}
	return 0;
}




#pragma code_seg()
