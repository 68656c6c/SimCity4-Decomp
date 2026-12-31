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

// reference-counting smart pointer with copy semantics (the framework's cRZAutoRefCount
// as used for containers: copy constructor AddRefs, assignment swaps references)

class cIGZMessage2;

extern cIGZMessageServer2 *gMessageServer;   // 0x00B43CCC

// the entries of the current-advice list (16 bytes)

// the derived advisor class (Mac name: cSC4AdvisorBase; vtable 0xA812CC)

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
class cSimSubC : public cIGZUnknown
{
public:
	virtual void T03() = 0;
	virtual void T04() = 0;
	virtual void T05() = 0;
	virtual void T06() = 0;
	virtual void T07() = 0;
	virtual void T08() = 0;
	virtual void T09() = 0;
	virtual void T10() = 0;
	virtual void T11() = 0;
	virtual void T12() = 0;
	virtual void T13() = 0;
	virtual void T14() = 0;
	virtual void T15() = 0;
	virtual void T16() = 0;
	virtual void T17() = 0;
	virtual void T18() = 0;
	virtual void T19() = 0;
	virtual void T20() = 0;
	virtual void T21() = 0;
	virtual void T22() = 0;
	virtual void T23() = 0;
	virtual void T24() = 0;
	virtual void T25() = 0;
	virtual void T26() = 0;
	virtual void T27() = 0;
	virtual void T28() = 0;
	virtual void T29() = 0;
	virtual void T30() = 0;
	virtual void T31() = 0;
	virtual void T32() = 0;
	virtual void T33() = 0;
	virtual void T34() = 0;
	virtual void T35() = 0;
	virtual void T36() = 0;
	virtual void T37() = 0;
	virtual void M38(int32_t v) = 0;   // +0x98
};
class cSvcB43C94 : public cIGZUnknown
{
public:
	virtual void U03() = 0;
	virtual void U04() = 0;
	virtual void U05() = 0;
	virtual void U06() = 0;
	virtual void U07() = 0;
	virtual void U08() = 0;
	virtual void U09() = 0;
	virtual void U10() = 0;
	virtual void U11() = 0;
	virtual void U12() = 0;
	virtual void U13() = 0;
	virtual void U14() = 0;
	virtual void U15() = 0;
	virtual void U16() = 0;
	virtual void U17() = 0;
	virtual void U18() = 0;
	virtual void U19() = 0;
	virtual void U20() = 0;
	virtual void U21() = 0;
	virtual void U22() = 0;
	virtual void U23() = 0;
	virtual void U24() = 0;
	virtual void U25() = 0;
	virtual void U26() = 0;
	virtual void U27() = 0;
	virtual void U28() = 0;
	virtual void U29() = 0;
	virtual void U30() = 0;
	virtual void U31() = 0;
	virtual void U32() = 0;
	virtual void U33() = 0;
	virtual void U34() = 0;
	virtual void U35() = 0;
	virtual cSimSubC *M36() = 0;   // +0x90
};
extern cSvcB43C94 *gSvcB43C94;   // 0x00B43C94
class cSvcB43CDC : public cIGZUnknown
{
public:
	virtual void V03() = 0;
	virtual void V04() = 0;
	virtual void V05() = 0;
	virtual void V06() = 0;
	virtual void M07(void (__cdecl *fn)(), void *arg) = 0;   // +0x1C
};
extern cSvcB43CDC *gSvcB43CDC;   // 0x00B43CDC
void __cdecl UtilNDCallback();   // 0x00421880
class cSimMgrS2 : public cIGZUnknown
{
public:
	virtual void W03() = 0;
	virtual void W04() = 0;
	virtual void W05() = 0;
	virtual void W06() = 0;
	virtual void W07() = 0;
	virtual void W08() = 0;
	virtual void W09() = 0;
	virtual void W10() = 0;
	virtual void W11() = 0;
	virtual void W12() = 0;
	virtual void W13() = 0;
	virtual void W14() = 0;
	virtual void W15() = 0;
	virtual void W16() = 0;
	virtual void W17() = 0;
	virtual void W18() = 0;
	virtual void W19() = 0;
	virtual void W20() = 0;
	virtual void W21() = 0;
	virtual void W22() = 0;
	virtual void W23() = 0;
	virtual void W24() = 0;
	virtual void W25() = 0;
	virtual void W26() = 0;
	virtual void W27() = 0;
	virtual void W28() = 0;
	virtual void W29() = 0;
	virtual void W30() = 0;
	virtual void W31() = 0;
	virtual void W32() = 0;
	virtual void W33() = 0;
	virtual void W34() = 0;
	virtual void W35() = 0;
	virtual void W36() = 0;
	virtual void W37() = 0;
	virtual void W38() = 0;
	virtual void W39() = 0;
	virtual void W40() = 0;
	virtual void W41() = 0;
	virtual void W42() = 0;
	virtual void W43() = 0;
	virtual void W44() = 0;
	virtual void W45() = 0;
	virtual void W46() = 0;
	virtual void W47() = 0;
	virtual void W48() = 0;
	virtual void W49() = 0;
	virtual void W50() = 0;
	virtual void W51() = 0;
	virtual void W52() = 0;
	virtual void W53() = 0;
	virtual void W54() = 0;
	virtual void W55() = 0;
	virtual void W56() = 0;
	virtual void W57() = 0;
	virtual void W58() = 0;
	virtual void W59() = 0;
	virtual void W60() = 0;
	virtual void W61() = 0;
	virtual void W62() = 0;
	virtual void W63() = 0;
	virtual void W64() = 0;
	virtual void W65() = 0;
	virtual void W66() = 0;
	virtual void W67() = 0;
	virtual void W68() = 0;
	virtual void W69() = 0;
	virtual void W70() = 0;
	virtual void W71() = 0;
	virtual void W72() = 0;
	virtual void W73() = 0;
	virtual void W74() = 0;
	virtual void W75() = 0;
	virtual void W76() = 0;
	virtual void W77() = 0;
	virtual void W78() = 0;
	virtual void W79() = 0;
	virtual void W80() = 0;
	virtual void *M81(int32_t v) = 0;   // +0x144
};
extern cSimMgrS2 *gSimMgrS2;   // 0x00B43CEC

// ---- cSC4AdvisorUtility (vtable 0xA83B8C); member +0xC0 (bool)
class cSC4AdvisorUtility : public cSC4AdvisorBase
{
public:
	cSC4AdvisorUtility() : mC0(false) {}       // inline in the factory (0x00420DD0)
	virtual ~cSC4AdvisorUtility() {}           // scalar deleting destructor at 0x00420E20

	virtual bool Init(int32_t id);             // 0x004229C0
	virtual bool Shutdown();                   // 0x00422AA0
	virtual uint32_t GetGZCLSID();             // 0x00420D30
	virtual bool DoMessage(cIGZMessage2 *msg); // 0x00422770
	virtual void simulate_day_events();        // 0x00422B40
	virtual void update_variables();           // 0x004220A0

protected:
	bool mC0;                                  // +0xC0
};

#pragma code_seg(".text$00420D30")
uint32_t cSC4AdvisorUtility::GetGZCLSID()
{
	return 0xCA2C2A2F;
}

#pragma code_seg(".text$00420DD0")
cISC4Advisor *CreateAdvisorUtility()
{
	return new cSC4AdvisorUtility;
}


#pragma code_seg(".text$004229C0")
bool cSC4AdvisorUtility::Init(int32_t id)
{
	if (cSC4AdvisorBase::Init(id))
	{
		mB8 = true;
		if (!mC0)
		{
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget2 *>(this), 0xEA418D8F);
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget2 *>(this), 0xCA358F85);
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget2 *>(this), 0xCA358F9C);
			gSvcB43C94->M36()->M38((int32_t)GetPersonalName());
			cSimMgrS2 *sm = gSimMgrS2;
			cSvcB43CDC *ev = gSvcB43CDC;
			ev->M07(UtilNDCallback, sm->M81(1));
			mC0 = true;
		}
		return true;
	}
	return false;
}

#pragma code_seg(".text$00422AA0")
bool cSC4AdvisorUtility::Shutdown()
{
	if (mC0)
	{
		gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0xEA418D8F);
		gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0xCA358F85);
		gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0xCA358F9C);
		cSimMgrS2 *sm = gSimMgrS2;
		cSvcB43CDC *ev = gSvcB43CDC;
		ev->M07(UtilNDCallback, sm->M81(0));
		mC0 = false;
	}
	return cSC4AdvisorBase::Shutdown();
}

#pragma code_seg()
