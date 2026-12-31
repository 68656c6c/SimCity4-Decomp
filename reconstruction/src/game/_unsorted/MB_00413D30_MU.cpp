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
#include "cIGZMessageTarget2.h"
#include "cIGZOStream.h"
#include "cIGZSerializable.h"
#include "cISC4Advice.h"
#include "cISC4Advisor.h"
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


// the entries of the current-advice list (16 bytes)

// the derived advisor class (Mac name: cSC4AdvisorBase; vtable 0xA812CC)

// raw red-black tree node/header (STLport _Rb_tree layout), for iteration the original inlined
struct sRbNode_00413D30
{
	char color;
	sRbNode_00413D30 *parent, *left, *right;
	int32_t key, value;
};
inline sRbNode_00413D30 *RbInc_00413D30(sRbNode_00413D30 *x)
{
	if (x->right != 0)
	{
		x = x->right;
		while (x->left != 0)
			x = x->left;
	}
	else
	{
		sRbNode_00413D30 *y = x->parent;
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
template <class T> class cAdvKeyRef_00413D30
{
public:
	cAdvKeyRef_00413D30(T *q) : p(q)
	{
		if (p)
			p->AddRef();
	}
	~cAdvKeyRef_00413D30()
	{
		if (p)
			p->Release();
	}
	T *const p;
};
inline const cRZAutoRefCount<cISC4Advice> &AdvKey_00413D30(const cAdvKeyRef_00413D30<cISC4Advice> &k)
{
	return *(const cRZAutoRefCount<cISC4Advice> *)&k;
}

// ---- cSC4AdvisorHQ_00413D30 (vtable 0xA81FDC); member +0xC0 (bool)
class cSC4AdvisorHQ_00413D30 : public cSC4AdvisorBase
{
public:
	cSC4AdvisorHQ_00413D30() : mC0_00413D30(false) {}            // inline in the factory (0x00413D40)
	virtual ~cSC4AdvisorHQ_00413D30() {}                // scalar deleting destructor at 0x00413D90

	virtual bool Init(int32_t id);             // 0x00415A00
	virtual bool Shutdown();                   // 0x00413EE0
	virtual uint32_t GetGZCLSID();             // 0x00413D30
	virtual bool DoMessage(cIGZMessage2 *msg); // 0x00415960
	virtual void update_variables();           // 0x00415480
	void update_occupant_variables_00413D30();          // 0x00414290
protected:
	bool mC0_00413D30;                                  // +0xC0
};

#pragma code_seg(".text$00413D30")
uint32_t cSC4AdvisorHQ_00413D30::GetGZCLSID()
{
	return 0x6A5F8755;
}





#pragma code_seg()
