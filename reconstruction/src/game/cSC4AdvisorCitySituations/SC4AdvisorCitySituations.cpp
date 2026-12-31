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

// ---- cSC4AdvisorCitySituations (Mac: cSC4AdvisorCitySituations); vtable 0xA81C9C, no members
class cSC4AdvisorCitySituations : public cSC4AdvisorBase
{
public:
	cSC4AdvisorCitySituations() {}           // inline in the factory (0x004136B0)
	virtual ~cSC4AdvisorCitySituations() {}   // (scalar deleting destructor at 0x004136F0)

	virtual bool Init(int32_t id);           // 0x00413970 (shared with Finance)
	virtual bool Shutdown();                 // 0x004136A0
	virtual uint32_t GetGZCLSID();           // 0x00413680
	virtual bool DoMessage(cIGZMessage2 *msg);   // 0x00413690
	virtual bool RetireAdvice(cISC4Advice *advice);   // 0x00413730
	virtual void UpdateMySimAdvices();       // 0x004137C0
};

#pragma code_seg(".text$00413680")
uint32_t cSC4AdvisorCitySituations::GetGZCLSID()
{
	return 0x4BE372CD;
}

#pragma code_seg(".text$004136B0")
cISC4Advisor *CreateAdvisorCitySituations()
{
	return new cSC4AdvisorCitySituations;
}


#pragma code_seg(".text$00413690")
bool cSC4AdvisorCitySituations::DoMessage(cIGZMessage2 *msg)
{
	return cSC4AdvisorBase::DoMessage(msg);
}

#pragma code_seg(".text$004136A0")
bool cSC4AdvisorCitySituations::Shutdown()
{
	return cSC4AdvisorBase::Shutdown();
}

#pragma code_seg(".text$00413970")
bool cSC4AdvisorCitySituations::Init(int32_t id)
{
	mB8 = true;
	return cSC4AdvisorBase::Init(id);
}


#pragma code_seg()
