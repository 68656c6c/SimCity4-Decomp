#include <list>
#include <math.h>
#include <new>
#include <stddef.h>
#include "cRZAutoRefCount.h"
#include "cS3DVector3.h"
#include "cISC4City.h"
#include "gzcom.h"
#include "cISC4Occupant.h"
#include "cGZAllocatorServiceSTLAllocator.h"

extern float gVectorDefault_006A0E50;	// 0xB4861C
__forceinline float Length(const cS3DVector3 &vector)
{
	float sum = vector.y * vector.y;	 
	sum += vector.z * vector.z;
	sum += vector.x * vector.x;
	return sqrtf(sum);
}

typedef std::list<cISC4Occupant *, cGZAllocatorServiceSTLAllocator<cISC4Occupant *> > OccupantList_006A0E50;

struct cISC4CrimeProp_006A0E50 : cIGZUnknown
{
	virtual void vfn_0x0c_006A0E50();
	virtual void vfn_0x10_006A0E50();
	virtual void vfn_0x14_006A0E50();
	virtual void vfn_0x18_006A0E50();
	virtual void vfn_0x1c_006A0E50();
	virtual void vfn_0x20_006A0E50();
	virtual void vfn_0x24_006A0E50();
	virtual void vfn_0x28_006A0E50();
	virtual void vfn_0x2c_006A0E50();
	virtual int GetState();
};

struct cISC4OccupantFilter_006A0E50 : cIGZUnknown
{
	virtual bool IsOccupantIncluded_006A0E50(cISC4Occupant *occupant);
	virtual bool vfn_0x10_006A0E50(uint32_t type);
	virtual bool vfn_0x14_006A0E50(uint32_t type);
};
struct cISC4OccupantTypeFilter_006A0E50 : cIGZUnknown
{
	virtual uint32_t vfn_0x0c_006A0E50(cISC4Occupant *occupant);
	virtual bool vfn_0x10_006A0E50(cISC4Occupant *occupant);
	virtual uint32_t vfn_0x14_006A0E50();
};
struct cSC4OccupantFilter_006A0E50 : cISC4OccupantFilter_006A0E50, cISC4OccupantTypeFilter_006A0E50
{
	cSC4OccupantFilter_006A0E50();	// 0x5EA080
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual uint32_t vfn_0x0c_006A0E50(cISC4Occupant *occupant);
	virtual bool vfn_0x10_006A0E50(cISC4Occupant *occupant);
	virtual uint32_t vfn_0x14_006A0E50();
	uint32_t refCount;
};
struct cSC4CrimePropFilter_006A0E50 : cSC4OccupantFilter_006A0E50
{
	cSC4CrimePropFilter_006A0E50() {}
	virtual bool IsOccupantIncluded_006A0E50(cISC4Occupant *occupant);
	virtual bool vfn_0x10_006A0E50(uint32_t type);
	virtual bool vfn_0x14_006A0E50(uint32_t type);
};

struct cISC4OccupantManager : cIGZUnknown
{
	virtual void vfn_0x0c_006A0E50();
	virtual void vfn_0x10_006A0E50();
	virtual void vfn_0x14_006A0E50();
	virtual void vfn_0x18_006A0E50();
	virtual void vfn_0x1c_006A0E50();
	virtual void vfn_0x20_006A0E50();
	virtual void vfn_0x24_006A0E50();
	virtual void vfn_0x28_006A0E50();
	virtual void vfn_0x2c_006A0E50();
	virtual void vfn_0x30_006A0E50();
	virtual void vfn_0x34_006A0E50();
	virtual void vfn_0x38_006A0E50();
	virtual void vfn_0x3c_006A0E50();
	virtual void vfn_0x40_006A0E50();
	virtual void vfn_0x44_006A0E50();
	virtual void vfn_0x48_006A0E50();
	virtual void vfn_0x4c_006A0E50();
	virtual void vfn_0x50_006A0E50();
	virtual void vfn_0x54_006A0E50();
	virtual void vfn_0x58_006A0E50();
	virtual void vfn_0x5c_006A0E50();
	virtual void vfn_0x60_006A0E50();
	virtual void vfn_0x64_006A0E50();
	virtual void vfn_0x68_006A0E50();
	virtual void vfn_0x6c_006A0E50();
	virtual void vfn_0x70_006A0E50();
	virtual void vfn_0x74_006A0E50();
	virtual void vfn_0x78_006A0E50();
	virtual void vfn_0x7c_006A0E50();
	virtual void vfn_0x80_006A0E50();
	virtual void vfn_0x84_006A0E50();
	virtual void vfn_0x88_006A0E50();
	virtual void vfn_0x8c_006A0E50();
	virtual bool GetOccupants(OccupantList_006A0E50 *occupants, const cS3DVector3 *minimum, const cS3DVector3 *maximum,
		cISC4OccupantFilter_006A0E50 *filter, int limit);
	virtual void vfn_0x94_006A0E50();
	virtual void vfn_0x98_006A0E50();
	virtual void vfn_0x9c_006A0E50();
	virtual void vfn_0xa0_006A0E50();
	virtual void vfn_0xa4_006A0E50();
	virtual void vfn_0xa8_006A0E50();
	virtual void vfn_0xac_006A0E50();
	virtual void vfn_0xb0_006A0E50();
	virtual void vfn_0xb4_006A0E50();
	virtual void vfn_0xb8_006A0E50();
	virtual void vfn_0xbc_006A0E50();
	virtual void ReleaseOccupantList(OccupantList_006A0E50 *occupants);
};
extern cISC4City *gCity_006A0E50;	// 0xB43CEC

class cSC4CrimeSimulator_006A0E50
{
public:
	cISC4CrimeProp_006A0E50 *GetNearestCrimeProp(const cS3DVector3 &position, float radius);
};
#pragma code_seg(".text$006A0E50")
cISC4CrimeProp_006A0E50 *cSC4CrimeSimulator_006A0E50::GetNearestCrimeProp(const cS3DVector3 &position, float radius)
{
	cS3DVector3 maximum, minimum;
	minimum.y = -3.4028235e+38f;
	maximum.y = 3.4028235e+38f;
	cISC4CrimeProp_006A0E50 *nearest = 0;
	minimum.x = position.x - radius;
	minimum.z = position.z - radius;
	maximum.x = radius + position.x;
	maximum.z = radius + position.z;
	cRZAutoRefCount<cISC4OccupantManager> manager_006A0E50(gCity_006A0E50->GetOccupantManager());
	float nearestDistance = radius;
	cS3DVector3 offset(gVectorDefault_006A0E50);
	cRZAutoRefCount<cISC4OccupantFilter_006A0E50> filter(new cSC4CrimePropFilter_006A0E50);
	OccupantList_006A0E50 occupants;
	if (manager_006A0E50->GetOccupants(&occupants, &minimum, &maximum, filter, -1))
	{
		for (OccupantList_006A0E50::iterator it = occupants.begin(); it != occupants.end(); ++it)
		{
			cISC4Occupant *occupant = *it;
			occupant->GetPosition(&offset);
			offset = offset - position;
			float distance = Length(offset);
			if (distance < nearestDistance)
			{
				cRZAutoRefCount<cISC4CrimeProp_006A0E50> candidate;
				if (occupant->QueryInterface(0xe9793a65, (void **)&candidate.p) && candidate->GetState() == 0)
				{
					nearestDistance = distance;
					nearest = candidate;
				}
			}
		}
		manager_006A0E50->ReleaseOccupantList(&occupants);
	}
	return nearest;
}
#pragma code_seg()
