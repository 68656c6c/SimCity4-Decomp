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

// event subject (location/object) of an advice; only the used slots
                   // 0x00B207C4

// text reference: a cRZString plus a three-word key (class derived from cRZString,
// vtable 0x00A812F8; constructor at 0x00417A30)

// interface cISC4Advice (0x8A09F5F5), method order as in the vtable at 0x00A808B8
// ---- cSC4Advisor (Mac: cSC4Advisor, 0x40D380-0x411000) and its derived class
// cSC4AdvisorBase (Mac name; Windows vtable 0xA812CC). Layout (inferred):
// +0 cRZUnknown (vtable 0xA81204), +8 cISC4Advisor (0xA811B0), +0xC cIGZSerializable
// (0xA81194), +0x10 cIGZMessageTarget2 (0xA81184), members from +0x14.
#include <map>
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

// ---- cSC4AdvisorSafety (vtable 0xA8237C); members +0xC0..+0xC3 (bytes)
class cSC4AdvisorSafety : public cSC4AdvisorBase
{
public:
	cSC4AdvisorSafety() : mC0(false), mC1(false), mC2(false), mC3(false) {}   // inline in the factory (0x00415B90)
	virtual ~cSC4AdvisorSafety() {}            // scalar deleting destructor at 0x00415BF0

	virtual bool Init(int32_t id);             // 0x00415C30
	virtual bool Shutdown();                   // 0x00415E40
	virtual uint32_t GetGZCLSID();             // 0x00415B80
	virtual bool DoMessage(cIGZMessage2 *msg); // 0x004169E0
	virtual void update_variables();           // 0x004166B0
	void update_occupant_variables();          // 0x00416030
protected:
	bool mC0, mC1, mC2, mC3;                   // +0xC0..+0xC3
};

#pragma code_seg(".text$00415B80")
uint32_t cSC4AdvisorSafety::GetGZCLSID()
{
	return 0xEA19E825;
}

#pragma code_seg(".text$00415B90")
cISC4Advisor *CreateAdvisorSafety()
{
	return new cSC4AdvisorSafety;
}

#pragma code_seg(".text$00415C30")
bool cSC4AdvisorSafety::Init(int32_t id)
{
	if (cSC4AdvisorBase::Init(id))
	{
		mB8 = true;
		if (!mC0)
		{
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget2 *>(this), 0xEA1F0DCD);
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget2 *>(this), 0xA8DAF511);
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget2 *>(this), 0xA8DAF512);
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget2 *>(this), 0x2A614891);
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget2 *>(this), 0x2A614892);
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget2 *>(this), 0xAA667CE2);
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget2 *>(this), 0x68F54CE1);
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget2 *>(this), 0x68F54CE2);
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget2 *>(this), 0xCA1B1E64);
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget2 *>(this), 0xAA1B2002);
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget2 *>(this), 0x69247DC4);
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget2 *>(this), 0x69247DC5);
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget2 *>(this), 0x077ACCD0);
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget2 *>(this), 0x077ACCD2);
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget2 *>(this), 0xCA8DCDB4);
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget2 *>(this), 0xAA552F77);
			mC0 = true;
		}
		return true;
	}
	return false;
}

#pragma code_seg(".text$00415E40")
bool cSC4AdvisorSafety::Shutdown()
{
	if (mC0)
	{
		gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0xEA1F0DCD);
		gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0xA8DAF511);
		gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0xA8DAF512);
		gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0x2A614891);
		gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0x2A614892);
		gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0xAA667CE2);
		gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0x68F54CE1);
		gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0x68F54CE2);
		gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0xCA1B1E64);
		gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0xAA1B2002);
		gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0x69247DC4);
		gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0x69247DC5);
		gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0x077ACCD0);
		gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0x077ACCD2);
		gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0xCA8DCDB4);
		gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0xAA552F77);
		mC0 = false;
	}
	return cSC4AdvisorBase::Shutdown();
}
#pragma code_seg()
