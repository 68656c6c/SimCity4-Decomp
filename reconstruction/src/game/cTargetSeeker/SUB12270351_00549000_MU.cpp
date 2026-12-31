#include <math.h>
#include <list>
#include <new>
#pragma intrinsic(sqrt)
#include "cRZAutoRefCount.h"
#include "cIGZAllocatorService.h"
#include "cIGZFramework.h"
#include "cISC4City.h"
#include "cISC4FireOccupant.h"
#include "cISC4Occupant.h"
#include "cISC4OccupantFilter.h"
#include "cISC4OccupantManager.h"
#include "gzcom.h"
#include "cS3DVector3.h"

// cRZAutoRefCount.h with the old pointer copied after the test in operator=, as in the expansion at 0054956A.

cIGZFramework *RZGetFramework();
struct AllocHold_00549000 { cIGZAllocatorService *p; ~AllocHold_00549000(); };   // 0x411870
extern cIGZAllocatorService *DAT_00b207e4_00549000;

template <class T> class ListAlloc_00549000
{
public:
	typedef T value_type; typedef T *pointer; typedef const T *const_pointer;
	typedef T &reference; typedef const T &const_reference;
	typedef size_t size_type; typedef ptrdiff_t difference_type;
	template <class U> struct rebind { typedef ListAlloc_00549000<U> other; };
	ListAlloc_00549000() {}
	ListAlloc_00549000(const ListAlloc_00549000 &) {}
	template <class U> ListAlloc_00549000(const ListAlloc_00549000<U> &) {}
	pointer address(reference x) const { return &x; }
	const_pointer address(const_reference x) const { return &x; }
	static cIGZAllocatorService *Service_00549000()
	{
		if (DAT_00b207e4_00549000 == 0)
		{
			AllocHold_00549000 hold;
			hold.p = 0;
			cIGZFramework *framework = RZGetFramework();
			if (framework)
				framework->GetSystemService(0x3ae4bea3, 0x3ae4beab, (void **)&hold.p);
			DAT_00b207e4_00549000 = hold.p;
		}
		return DAT_00b207e4_00549000;
	}
	T *allocate(size_type n, const void * = 0) { return (T *)Service_00549000()->Allocate(n * sizeof(T)); }
	void deallocate(T *p, size_type) { Service_00549000()->Deallocate(p); }
	size_type max_size() const { return 0x0fffffff; }
	void construct(T *p, const T &v) { new (p) T(v); }
	void destroy(T *p) { p->~T(); }
};
template <class T, class U> inline bool operator==(const ListAlloc_00549000<T> &, const ListAlloc_00549000<U> &) { return true; }
template <class T, class U> inline bool operator!=(const ListAlloc_00549000<T> &, const ListAlloc_00549000<U> &) { return false; }

extern const float DAT_00b0a05c_00549000;   // 1.0f
extern float DAT_00b228f0_00549000;         // fill value of an unset vector component
extern float DAT_00b21cdc_00549000;         // how far the unit looks for a target

__forceinline float Length(const cS3DVector3 &vector)
{ return (float)sqrt((double)(vector.x * vector.x + vector.y * vector.y + vector.z * vector.z)); }

__forceinline void Normalize(cS3DVector3 &vector)
{ vector *= DAT_00b0a05c_00549000 / Length(vector); }

class cISC4ToxicOccupant_00549000 : public cIGZUnknown       // interface 0xabf98cb3
{
public:
	virtual void vfn_0x0c_00549000();
	virtual void vfn_0x10_00549000();
	virtual void SetHosed(int change);          // +0x14
	virtual bool IsActive();                     // +0x18
};
typedef std::list<cRZAutoRefCount<cISC4Occupant>, ListAlloc_00549000<cRZAutoRefCount<cISC4Occupant> > > cOccupantList_00549000;

#define VP_(a, b) a##b
#define VP(a, b) VP_(a, b)
#define V1 virtual void VP(vslot_, __COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
extern cISC4City *DAT_00b43cec_00549000;
class cCamera_00549000
{
public:
	V16 V16 V16 V16 V16 V16 V16 V16 V4 V4 V4 V1 V1 V1
	virtual const cS3DVector3 &GetPosition();             // +0x23c
};

class cTargetSeeker_00549000
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
	virtual void GetPosition(cS3DVector3 &position);      // +0x1c

	// 0x00547AD0 and 0x00547B50, same logic as their integrated sources
	void SetAutomatonTarget_00549000(cISC4FireOccupant *target, bool ordered)
	{
		int threat = 2;
		if (mode == 2)
			threat = 1;
		else if (ordered)
			threat = 3;
		if (automatonTarget)
			automatonTarget->SetHosed(-threat);
		automatonTarget = target;
		if (automatonTarget)
			automatonTarget->SetHosed(threat);
	}
	void SetBuildingTarget_00549000(cISC4ToxicOccupant_00549000 *target, bool ordered)
	{
		int threat = 2;
		if (mode == 2)
			threat = 1;
		else if (ordered)
			threat = 3;
		if (buildingTarget)
			buildingTarget->SetHosed(-threat);
		buildingTarget = target;
		if (buildingTarget)
			buildingTarget->SetHosed(threat);
	}
	bool FindTarget(const cS3DVector3 *position);

	char pad_0x004[0x270 - 4];
	cCamera_00549000 *camera;                                      // +0x270
	int field_0x274;
	unsigned char mode;                                   // +0x278
	char pad_0x279[0x290 - 0x279];
	cRZAutoRefCount<cISC4FireOccupant> automatonTarget;    // +0x290
	cRZAutoRefCount<cISC4ToxicOccupant_00549000> buildingTarget;      // +0x294
	cRZAutoRefCount<cISC4OccupantFilter> automatonFilter; // +0x298
	cRZAutoRefCount<cISC4OccupantFilter> buildingFilter;  // +0x29c
	int targetCount;                                      // +0x2a0
};

#pragma code_seg(".text$00549000")
bool cTargetSeeker_00549000::FindTarget(const cS3DVector3 *position)
{
	bool ordered = position != 0;
	bool found = false;
	if (automatonTarget && !automatonTarget->GetTarget())
		SetAutomatonTarget_00549000(0, false);
	if (buildingTarget && !buildingTarget->IsActive())
		SetBuildingTarget_00549000(0, false);
	if (automatonTarget || buildingTarget)
		return true;

	cRZAutoRefCount<cISC4Occupant> best;
	cS3DVector3 from(DAT_00b228f0_00549000);
	cS3DVector3 occupantPosition(DAT_00b228f0_00549000);
	cOccupantList_00549000 occupants;
	float bestDistance = 3.4028235e38f;
	float range = DAT_00b21cdc_00549000;
	if (ordered)
		from = *position;
	else
		GetPosition(from);
	// used by both searches, one variable each
	cOccupantList_00549000::iterator it;
	cS3DVector3 offset(DAT_00b228f0_00549000);
	cS3DVector3 direction(DAT_00b228f0_00549000);
	float distance;
	cS3DVector3 low(from.x - range, -3.4028235e38f, from.z - range);
	cS3DVector3 high(from.x + range, 3.4028235e38f, from.z + range);
	cS3DVector3 view(DAT_00b228f0_00549000);
	view = camera->GetPosition() - from;
	Normalize(view);
	cRZAutoRefCount<cISC4FireOccupant> automaton;
	cRZAutoRefCount<cISC4ToxicOccupant_00549000> building;
	cRZAutoRefCount<cISC4OccupantManager> manager_00549000(DAT_00b43cec_00549000->GetOccupantManager());

	if (manager_00549000->GetOccupantsByBBox(reinterpret_cast<std::list<cISC4Occupant *> &>(occupants), reinterpret_cast<const float *>(&low), reinterpret_cast<const float *>(&high), automatonFilter, -1))
	{
		for (it = occupants.begin(); it != occupants.end(); ++it)
		{
			cISC4Occupant *occupant = *it;
			bool active = false;
			if (occupant->QueryInterface(0x69d25c60, automaton.AsPPVoid()) && automaton->GetTarget())
				active = true;
			automaton = 0;
			if (active)
			{
				occupant->GetPosition(&occupantPosition);
				offset = occupantPosition - from;
				distance = Length(offset);
				if (distance < bestDistance)
				{
					direction = offset;
					Normalize(direction);
					if (ordered || view.Dot(direction) > 0.0f)
					{
						found = true;
						best = occupant;
						bestDistance = distance;
					}
				}
			}
		}
		manager_00549000->ReleaseOccupantList(reinterpret_cast<std::list<cISC4Occupant *> &>(occupants));
	}
	if (!best && manager_00549000->GetOccupantsByBBox(reinterpret_cast<std::list<cISC4Occupant *> &>(occupants), reinterpret_cast<const float *>(&low), reinterpret_cast<const float *>(&high), buildingFilter, -1))
	{
		for (it = occupants.begin(); it != occupants.end(); ++it)
		{
			cISC4Occupant *occupant = *it;
			bool active = false;
			if (occupant->QueryInterface(0xabf98cb3, building.AsPPVoid()) && building->IsActive())
				active = true;
			building = 0;
			if (active)
			{
				occupant->GetPosition(&occupantPosition);
				offset = occupantPosition - from;
				distance = Length(offset);
				if (distance < bestDistance)
				{
					direction = offset;
					Normalize(direction);
					if (ordered || view.Dot(direction) > 0.0f)
					{
						found = true;
						best = occupant;
						bestDistance = distance;
					}
				}
			}
		}
		manager_00549000->ReleaseOccupantList(reinterpret_cast<std::list<cISC4Occupant *> &>(occupants));
	}
	if (best)
	{
		if (best->QueryInterface(0xabf98cb3, building.AsPPVoid()))
		{
			SetAutomatonTarget_00549000(0, false);
			SetBuildingTarget_00549000(building, ordered);
		}
		else if (best->QueryInterface(0x69d25c60, automaton.AsPPVoid()))
		{
			SetBuildingTarget_00549000(0, false);
			SetAutomatonTarget_00549000(automaton, ordered);
		}
		else
		{
			SetBuildingTarget_00549000(0, false);
			SetAutomatonTarget_00549000(0, false);
		}
	}
	else
	{
		SetAutomatonTarget_00549000(0, false);
		SetBuildingTarget_00549000(0, false);
	}
	if (automatonTarget || buildingTarget)
		++targetCount;
	return found;
}
#pragma code_seg()
