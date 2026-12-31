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


// ---- cSC4Advisor (Mac: cSC4Advisor, 0x40D380-0x411000) and its derived class
// cSC4AdvisorBase (Mac name; Windows vtable 0xA812CC). Layout (inferred):
// +0 cRZUnknown (vtable 0xA81204), +8 cISC4Advisor (0xA811B0), +0xC cIGZSerializable
// (0xA81194), +0x10 cIGZMessageTarget2 (0xA81184), members from +0x14.
#include <map>
#include <set>
#include <list>
#include "cISC4BuildingOccupant.h"
#include "cISC4Advisor.h"
#include "cISC4BuildingDevelopmentSimulator.h"
#include "cRZMessage2Standard.h"
#include "cSC4AdvisorBase.h"

// reference-counting smart pointer with copy semantics (the framework's cRZAutoRefCount
// as used for containers: copy constructor AddRefs, assignment swaps references)

class cIGZMessage2;

// the entries of the current-advice list (16 bytes)

// the derived advisor class (Mac name: cSC4AdvisorBase; vtable 0xA812CC)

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
inline const cRZAutoRefCount<cISC4Advice> &AdvKey_004121D0(const cAdvKeyRef_004121D0<cISC4Advice> &k)
{
	return *(const cRZAutoRefCount<cISC4Advice> *)&k;
}

class cSC4AdvisorCityPlanning_004121D0 : public cSC4AdvisorBase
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
	virtual bool DoMessage(cIGZMessage2 *msg);       // 0x004121D0
	virtual void update_variables();                 // 0x00412530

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
bool cSC4AdvisorCityPlanning_004121D0::DoMessage(cIGZMessage2 *message2)
{
	cRZMessage2Standard *message = reinterpret_cast<cRZMessage2Standard *>(message2);
	int32_t type = message->GetType();
	switch (type)
	{
	case 0xCA8F3DB6:
		if (mBC & 1)
			update_occupant_variables_004121D0();
		mBC = 0;
		cSC4AdvisorBase::DoMessage(message2);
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
					post_self_update(0, 0);
				mBC |= 1;
				cSC4AdvisorBase::DoMessage(message2);
			}
			break;
		}
	default:
		return cSC4AdvisorBase::DoMessage(message2);
	}
	return true;
}
#pragma code_seg()
