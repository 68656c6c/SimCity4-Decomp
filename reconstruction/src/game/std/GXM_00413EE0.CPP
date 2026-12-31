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
#include "cIGZMessageTarget2.h"
#include "cIGZOStream.h"
#include "cIGZSerializable.h"
#include "cISC4Advice.h"
#include "cIGZString.h"
#include "cSLString.h"
#include "cSC4AdvisorBase.h"

// event subject (location/object) of an advice; only the used slots
                   // 0x00B207C4

// text reference: a cRZString plus a three-word key (class derived_00413EE0 from cRZString,
// vtable 0x00A812F8; constructor at 0x00417A30)

// interface cISC4Advice (0x8A09F5F5), method order as in the vtable at 0x00A808B8
// ---- cSC4Advisor (Mac: cSC4Advisor, 0x40D380-0x411000) and its derived_00413EE0 class
// cSC4AdvisorBase (Mac name; Windows vtable 0xA812CC). Layout (inferred):
// +0 cRZUnknown (vtable 0xA81204), +8 cISC4Advisor (0xA811B0), +0xC cIGZSerializable
// (0xA81194), +0x10 cIGZMessageTarget2 (0xA81184), members from +0x14.
#include <map>
#include <list>

// reference-counting smart pointer with copy semantics (the framework's cRZAutoRefCount
// as used for containers: copy constructor AddRefs, assignment swaps references)


// the entries of the current-advice list (16 bytes)

// the derived_00413EE0 advisor class (Mac name: cSC4AdvisorBase; vtable 0xA812CC)

// raw red-black tree node/header (STLport _Rb_tree layout), for iteration the original inlined
struct sRbNode_00413EE0
{
	char color;
	sRbNode_00413EE0 *parent, *left, *right;
	int32_t key, value;
};
inline sRbNode_00413EE0 *RbInc(sRbNode_00413EE0 *x)
{
	if (x->right != 0)
	{
		x = x->right;
		while (x->left != 0)
			x = x->left;
	}
	else
	{
		sRbNode_00413EE0 *y = x->parent;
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
template <class T_00413EE0> class cAdvKeyRef_00413EE0
{
public:
	cAdvKeyRef_00413EE0(T_00413EE0 *q) : p(q)
	{
		if (p)
			p->AddRef();
	}
	~cAdvKeyRef_00413EE0()
	{
		if (p)
			p->Release();
	}
	T_00413EE0 *const p;
};
inline const cRZAutoRefCount<cISC4Advice> &AdvKey(const cAdvKeyRef_00413EE0<cISC4Advice> &k)
{
	return *(const cRZAutoRefCount<cISC4Advice> *)&k;
}

// ---- cSC4AdvisorHQ_00413EE0 (vtable 0xA81FDC); member +0xC0 (bool)
extern std::vector<int32_t> gHQVec0;    // 0x00B207E8
extern std::vector<int32_t> gHQVec1;    // 0x00B207F4
extern std::vector<int32_t> gHQVec2;    // 0x00B20800
extern std::vector<int32_t> gHQVec3;    // 0x00B2080C
extern std::vector<int32_t> gHQVec4;    // 0x00B20818
extern std::vector<int32_t> gHQVec5;    // 0x00B20824
extern std::vector<int32_t> gHQVec6;    // 0x00B20830
extern std::vector<int32_t> gHQVec7;    // 0x00B2083C
extern std::vector<int32_t> gHQVec8;    // 0x00B20848
extern std::vector<int32_t> gHQVec9;    // 0x00B20854

class cSC4AdvisorHQ_00413EE0 : public cSC4AdvisorBase
{
public:
	cSC4AdvisorHQ_00413EE0() : mC0(false) {}            // inline in the factory (0x00413D40)
	virtual ~cSC4AdvisorHQ_00413EE0() {}                // scalar deleting destructor at 0x00413D90

	virtual bool Init(int32_t id);             // 0x00415A00
	virtual bool Shutdown();                   // 0x00413EE0
	virtual uint32_t GetGZCLSID();             // 0x00413D30
	virtual bool DoMessage(cIGZMessage2 *msg); // 0x00415960
	virtual void update_variables();           // 0x00415480
	void update_occupant_variables();          // 0x00414290
protected:
	bool mC0;                                  // +0xC0
};

#pragma code_seg(".text$00413EE0")
bool cSC4AdvisorHQ_00413EE0::Shutdown()
{
	if (mC0)
	{
		mC0 = false;
		gHQVec0.clear();
		gHQVec1.clear();
		gHQVec2.clear();
		gHQVec3.clear();
		gHQVec4.clear();
		gHQVec5.clear();
		gHQVec6.clear();
		gHQVec7.clear();
		gHQVec8.clear();
		gHQVec9.clear();
	}
	return cSC4AdvisorBase::Shutdown();
}



#pragma code_seg()
