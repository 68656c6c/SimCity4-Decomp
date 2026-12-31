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


// ---- cSC4Advisor (Mac: cSC4Advisor, 0x40D380-0x411000) and its derived class
// cSC4AdvisorBase (Mac name; Windows vtable 0xA812CC). Layout (inferred):
// +0 cRZUnknown (vtable 0xA81204), +8 cISC4Advisor (0xA811B0), +0xC cIGZSerializable
// (0xA81194), +0x10 cIGZMessageTarget2 (0xA81184), members from +0x14.
#include <map>
#include <list>
#include "cISC4Advisor.h"
#include "cRZMessage2Standard.h"
#include "cSC4AdvisorBase.h"

// reference-counting smart pointer with copy semantics (the framework's cRZAutoRefCount
// as used for containers: copy constructor AddRefs, assignment swaps references)

class cIGZMessage2;

// the entries of the current-advice list (16 bytes)

// the derived advisor class (Mac name: cSC4AdvisorBase; vtable 0xA812CC)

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
inline const cRZAutoRefCount<cISC4Advice> &AdvKey_00415960(const cAdvKeyRef_00415960<cISC4Advice> &k)
{
	return *(const cRZAutoRefCount<cISC4Advice> *)&k;
}

// ---- cSC4AdvisorHQ_00415960 (vtable 0xA81FDC); member +0xC0 (bool)
class cSC4AdvisorHQ_00415960 : public cSC4AdvisorBase
{
public:
	cSC4AdvisorHQ_00415960() : mC0_00415960(false) {}            // inline in the factory (0x00413D40)
	virtual ~cSC4AdvisorHQ_00415960() {}                // scalar deleting destructor at 0x00413D90

	virtual bool Init(int32_t id);             // 0x00415A00
	virtual bool Shutdown();                   // 0x00413EE0
	virtual uint32_t GetGZCLSID();             // 0x00413D30
	virtual bool DoMessage(cIGZMessage2 *msg); // 0x00415960
	virtual void update_variables();           // 0x00415480
	void update_occupant_variables_00415960();          // 0x00414290
protected:
	bool mC0_00415960;                                  // +0xC0
};

#pragma code_seg(".text$00415960")
bool cSC4AdvisorHQ_00415960::DoMessage(cIGZMessage2 *pmsg)
{
	cRZMessage2Standard *msg = (cRZMessage2Standard *)pmsg;
	switch (msg->GetType())
	{
	case 0xCA8F3DB6:
		if (mBC & 1)
			update_occupant_variables_00415960();
		mBC = 0;
		cSC4AdvisorBase::DoMessage(pmsg); break;
	case 0x99EF1142:
	case 0x99EF1143:
	{
		cISC4SimpleOccupant_00415960 *occ = (cISC4SimpleOccupant_00415960 *)msg->GetVoid1();
		if (occ->GetType() == 0x278128A0)
		{
			if (mBC == 0)
				post_self_update(0, 0);
			mBC |= 1;
		}
		cSC4AdvisorBase::DoMessage(pmsg); break;
	}
	default: return cSC4AdvisorBase::DoMessage(pmsg);
	}
	return true;
}
#pragma code_seg()
