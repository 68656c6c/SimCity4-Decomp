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
#include "cSC4AdvisorBase.h"
#include "cIGZMessageServer2.h"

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

// reference-counting smart pointer with copy semantics (the framework's cRZAutoRefCount
// as used for containers: copy constructor AddRefs, assignment swaps references)

class cIGZMessage2;

class cRZMessage2Standard : public cIGZUnknown
{
public:
	cRZMessage2Standard();                    // 0x009134D6
	static void *operator new(unsigned int size);   // 0x009133DA
	char pad_0x4[0x2c - 4];
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual bool Create(uint32_t iid, void **outPtr) const;
	virtual uint32_t GetType() const;
	virtual void SetType(uint32_t type);                 // +0x14
	virtual bool OpEq(const cRZMessage2Standard &other) const;
	virtual bool OpLess(const cRZMessage2Standard &other) const;
	virtual bool GetHasData1() const;
	virtual uint32_t GetData1() const;
	virtual void *GetVoid1() const;
	virtual void SetData1(uint32_t data);                // +0x2C
	virtual void SetVoid1(void *data);
	virtual bool GetHasData2() const;
	virtual uint32_t GetData2() const;
	virtual void *GetVoid2() const;
	virtual void SetData2(uint32_t data);                // +0x40
	virtual void SetVoid2(void *data);
	virtual bool GetHasData3() const;
	virtual uint32_t GetData3() const;
	virtual void *GetVoid3() const;
	virtual void SetData3(uint32_t data);
	virtual void SetVoid3(void *data);
	virtual bool GetHasData4() const;
	virtual uint32_t GetData4() const;
	virtual void *GetVoid4() const;
	virtual void SetData4(uint32_t data);
	virtual void SetVoid4(void *data);
	virtual bool GetHasString() const;
	virtual bool GetString(uint32_t iid, void **outPtr);
	virtual void SetString(cIGZString *str);
	virtual bool GetHasIGZUnknown() const;
	virtual cIGZUnknown *GetIGZUnknown();
	virtual void SetIGZUnknown(cIGZUnknown *unknown);    // +0x84
};

extern cIGZMessageServer2 *gMessageServer;   // 0x00B43CCC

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
class cISC4SimpleOccupant : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05() = 0; virtual void *AsPropertyHolder() = 0;
	virtual int32_t GetType() = 0;                      // +0x1C
	virtual void S08() = 0; virtual void S09() = 0; virtual void S10() = 0; virtual void S11() = 0;
	virtual void S12() = 0; virtual void S13() = 0; virtual void S14() = 0; virtual void S15() = 0;
	virtual void S16() = 0; virtual void S17() = 0; virtual void S18() = 0; virtual void S19() = 0;
	virtual void S20() = 0; virtual void S21() = 0;
	virtual bool IsOccupantGroup(uint32_t group) = 0;   // +0x58
};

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

// ---- cSC4AdvisorTraffic (vtable 0xA82FEC); members +0xC0 set<uint32_t>, +0xCC bool
class cSC4AdvisorTraffic : public cSC4AdvisorBase
{
public:
	cSC4AdvisorTraffic();                      // 0x0041C080
	virtual ~cSC4AdvisorTraffic();             // 0x0041BF60

	virtual bool Init(int32_t id);             // 0x0041B800
	virtual bool Shutdown();                   // 0x0041B850
	virtual uint32_t GetGZCLSID();             // 0x0041B7F0
	virtual bool DoMessage(cIGZMessage2 *msg); // 0x0041D250
	virtual void update_variables();           // 0x0041C1A0
	void update_occupant_variables();          // 0x0041B8D0
protected:
	std::set<uint32_t> mC0;                    // +0xC0
	bool mCC;                                  // +0xCC
};

#pragma code_seg(".text$0041B7F0")
uint32_t cSC4AdvisorTraffic::GetGZCLSID()
{
	return 0x4A3AD3E1;
}

#pragma code_seg(".text$0041C080")
cSC4AdvisorTraffic::cSC4AdvisorTraffic()
	: mCC(false)
{
}

#pragma code_seg(".text$0041BF60")
cSC4AdvisorTraffic::~cSC4AdvisorTraffic()
{
}

#pragma code_seg(".text$0041C170")
cISC4Advisor *CreateAdvisorTraffic()
{
	return new cSC4AdvisorTraffic;
}

#pragma code_seg(".text$0041B800")
bool cSC4AdvisorTraffic::Init(int32_t id)
{
	if (!mCC)
	{
		gMessageServer->AddNotification(static_cast<cIGZMessageTarget2 *>(this), 0x4C04DE69);
		mCC = true;
	}
	mB8 = true;
	return cSC4AdvisorBase::Init(id);
}

#pragma code_seg(".text$0041B850")
bool cSC4AdvisorTraffic::Shutdown()
{
	if (mCC)
	{
		gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0x4C04DE69);
		mCC = false;
	}
	return cSC4AdvisorBase::Shutdown();
}


#pragma code_seg(".text$0041D250")
bool cSC4AdvisorTraffic::DoMessage(cIGZMessage2 *pmsg)
{
	cRZMessage2Standard *msg = (cRZMessage2Standard *)pmsg;
	switch (msg->GetType())
	{
	case 0x4C04DE69:
		if (msg->GetData1() == 2)
			mC0.erase((uint32_t)msg->GetIGZUnknown());
		else if (msg->GetData1() == 1)
			mC0.insert((uint32_t)msg->GetIGZUnknown());
		if (gAdvisorSys)
			gAdvisorSys->SetGlobalValue("g_car_zot_count", (double)mC0.size());
		return true;
	case 0x99EF1142:
	case 0x99EF1143:
	{
		cISC4SimpleOccupant *occ = (cISC4SimpleOccupant *)msg->GetVoid1();
		if (occ->GetType() == 0x278128A0 || occ->GetType() == 0xC772BF98)
		{
			if (mBC == 0)
				post_self_update(0, 0);
			mBC |= 3;
		}
		cSC4AdvisorBase::DoMessage(pmsg);
		return true;
	}
	case 0xCA8F3DB6:
		if (mBC & 3)
			update_occupant_variables();
		mBC = 0;
		cSC4AdvisorBase::DoMessage(pmsg);
		return true;
	}
	return cSC4AdvisorBase::DoMessage(pmsg);
}

#pragma code_seg()
