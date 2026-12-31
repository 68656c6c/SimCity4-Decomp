#include <list>
#include <vector>
#include <new>
#include <stddef.h>
#include "cRZAutoRefCount.h"
#include "cS3DVector3.h"
#include "cISC4Occupant.h"
#include "cGZAllocatorServiceSTLAllocator.h"

typedef std::list<cISC4Occupant *, cGZAllocatorServiceSTLAllocator<cISC4Occupant *> > OccupantList_00528360;
struct cISC4Automaton_00528360 { virtual void vfn_0x00_00528360(); virtual void vfn_0x04_00528360(); virtual void vfn_0x08_00528360(); virtual cISC4Occupant *AsOccupant(); };
struct cISC4PlayerVehicle_00528360
{
	virtual void vfn_0x00_00528360(); virtual uint32_t AddRef(); virtual uint32_t Release(); virtual void vfn_0x0c_00528360(); virtual void vfn_0x10_00528360(); virtual void vfn_0x14_00528360();
	virtual void vfn_0x18_00528360(); virtual void vfn_0x1c_00528360(); virtual void vfn_0x20_00528360(); virtual void vfn_0x24_00528360(); virtual void vfn_0x28_00528360();
	virtual cISC4Automaton_00528360 *vfn_0x2c();
};
struct cSC4OccupantFilterByGroupAndDistance_00528360
{
	virtual void vfn_0x00_00528360(); virtual uint32_t AddRef(); virtual uint32_t Release();
	virtual void vfn_0x0c_00528360(); virtual void vfn_0x10_00528360(); virtual void vfn_0x14_00528360(); virtual void vfn_0x18_00528360(); virtual void vfn_0x1c_00528360();
	virtual void SetGroups(const std::vector<uint32_t> &groups);   // +0x20
	cSC4OccupantFilterByGroupAndDistance_00528360();
	char pad_0x04[0x24];
};
struct cISC4OccupantManager_00528360
{
	virtual void vfn_0x00_00528360(); virtual uint32_t AddRef(); virtual uint32_t Release();
	virtual void vfn_0x0c_00528360(); virtual void vfn_0x10_00528360(); virtual void vfn_0x14_00528360(); virtual void vfn_0x18_00528360(); virtual void vfn_0x1c_00528360();
	virtual void vfn_0x20_00528360(); virtual void vfn_0x24_00528360(); virtual void vfn_0x28_00528360(); virtual void vfn_0x2c(); virtual void vfn_0x30_00528360(); virtual void vfn_0x34_00528360(); virtual void vfn_0x38_00528360(); virtual void vfn_0x3c_00528360();
	virtual void vfn_0x40_00528360(); virtual void vfn_0x44_00528360(); virtual void vfn_0x48_00528360(); virtual void vfn_0x4c_00528360(); virtual void vfn_0x50_00528360(); virtual void vfn_0x54_00528360(); virtual void vfn_0x58_00528360(); virtual void vfn_0x5c_00528360();
	virtual void vfn_0x60_00528360(); virtual void vfn_0x64_00528360(); virtual void vfn_0x68_00528360(); virtual void vfn_0x6c_00528360(); virtual void vfn_0x70_00528360(); virtual void vfn_0x74_00528360(); virtual void vfn_0x78_00528360(); virtual void vfn_0x7c_00528360();
	virtual void vfn_0x80_00528360(); virtual void vfn_0x84_00528360(); virtual void vfn_0x88_00528360(); virtual void vfn_0x8c_00528360();
	virtual void GetOccupants(OccupantList_00528360 *list, cS3DVector3 *lo, cS3DVector3 *hi, cSC4OccupantFilterByGroupAndDistance_00528360 *filter, int maxCount);   // +0x90
	virtual void vfn_0x94_00528360(); virtual void vfn_0x98_00528360(); virtual void vfn_0x9c_00528360();
	virtual void vfn_0xa0_00528360(); virtual void vfn_0xa4_00528360(); virtual void vfn_0xa8_00528360(); virtual void vfn_0xac_00528360(); virtual void vfn_0xb0_00528360(); virtual void vfn_0xb4_00528360(); virtual void vfn_0xb8_00528360(); virtual void vfn_0xbc_00528360();
	virtual void ReleaseOccupantList(OccupantList_00528360 *list);   // +0xc0
};
struct cSC4View_00528360 { void GetViewFrustumBoundingBox(cS3DVector3 *lo, cS3DVector3 *hi); };   // 0x7F7A00
extern cSC4View_00528360 *gView_00528360;                          // 0xB43DD8
extern cISC4OccupantManager_00528360 *gOccupantManager_00528360;   // 0xB43D0C
struct cSC4CitySituationManager_00528360
{
	char pad_0x00[0xaf8];
	cRZAutoRefCount<cISC4PlayerVehicle_00528360> vehicle;   // +0xaf8
	cISC4Occupant *FindOccupantByGroup(uint32_t group);
	cISC4Occupant *ChooseRandomOccupant_00528360(OccupantList_00528360 *list);   // 0x526380
};
#pragma code_seg(".text$00528360")
cISC4Occupant *cSC4CitySituationManager_00528360::FindOccupantByGroup(uint32_t group)
{
	cRZAutoRefCount<cISC4Occupant> result;
	if (group == 0x193a)
	{
		if (vehicle)
		{
			cISC4Automaton_00528360 *automaton = vehicle->vfn_0x2c();
			if (automaton)
				result = automaton->AsOccupant();
		}
	}
	if (!result)
	{
		std::vector<uint32_t> groups;
		groups.push_back(group);
		cRZAutoRefCount<cSC4OccupantFilterByGroupAndDistance_00528360> filter(new cSC4OccupantFilterByGroupAndDistance_00528360);
		filter->SetGroups(groups);
		cRZAutoRefCount<cISC4OccupantManager_00528360> manager_00528360(gOccupantManager_00528360);
		OccupantList_00528360 occupants;
		if (!manager_00528360)
			return 0;
		cS3DVector3 lo, hi;
		gView_00528360->GetViewFrustumBoundingBox(&lo, &hi);
		manager_00528360->GetOccupants(&occupants, &lo, &hi, filter, -1);
		if (occupants.empty())
			manager_00528360->GetOccupants(&occupants, 0, 0, filter, 10);
		if (!occupants.empty())
		{
			result = ChooseRandomOccupant_00528360(&occupants);
			manager_00528360->ReleaseOccupantList(&occupants);
		}
	}
	return result;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
