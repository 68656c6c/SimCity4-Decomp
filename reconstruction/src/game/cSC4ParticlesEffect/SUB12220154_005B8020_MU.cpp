#include <list>
#include <new>
#include <stddef.h>
#include "cRZAutoRefCount.h"
#include "cS3DVector3.h"
#include "cISC4Occupant.h"
#include "cGZAllocatorServiceSTLAllocator.h"
#include "SC4CellRegion.h"

struct Box3_005B8020 { cS3DVector3 low, high; Box3_005B8020(const cS3DVector3 &a, const cS3DVector3 &b) : low(a), high(b) {} };
typedef std::list<cISC4Occupant *, cGZAllocatorServiceSTLAllocator<cISC4Occupant *> > OccupantList_005B8020;
struct cISC4OccupantManager_005B8020
{
	virtual void vfn_0x0_005B8020(); virtual void vfn_0x4_005B8020(); virtual void vfn_0x8_005B8020(); virtual void vfn_0xc_005B8020(); virtual void vfn_0x10_005B8020(); virtual void vfn_0x14_005B8020(); virtual void vfn_0x18_005B8020(); virtual void vfn_0x1c_005B8020(); virtual void vfn_0x20_005B8020(); virtual void vfn_0x24_005B8020(); virtual void vfn_0x28_005B8020(); virtual void vfn_0x2c_005B8020(); virtual void vfn_0x30_005B8020(); virtual void vfn_0x34_005B8020(); virtual void vfn_0x38_005B8020(); virtual void vfn_0x3c_005B8020(); virtual void vfn_0x40_005B8020(); virtual void vfn_0x44_005B8020(); virtual void vfn_0x48_005B8020(); virtual void vfn_0x4c_005B8020(); virtual void vfn_0x50_005B8020(); virtual void vfn_0x54_005B8020(); virtual void vfn_0x58_005B8020(); virtual void vfn_0x5c_005B8020(); virtual void vfn_0x60_005B8020(); virtual void vfn_0x64_005B8020(); virtual void vfn_0x68_005B8020(); virtual void vfn_0x6c_005B8020(); virtual void vfn_0x70_005B8020(); virtual void vfn_0x74_005B8020(); virtual void vfn_0x78_005B8020(); virtual void vfn_0x7c_005B8020(); virtual void vfn_0x80_005B8020(); virtual void vfn_0x84_005B8020(); virtual void vfn_0x88_005B8020(); virtual void vfn_0x8c_005B8020();
	virtual void GetOccupants(OccupantList_005B8020 *out, const cS3DVector3 *low, const cS3DVector3 *high, void *filter, int flags);   // slot 36
	virtual void vfn_0x94_005B8020(); virtual void vfn_0x98_005B8020(); virtual void vfn_0x9c_005B8020(); virtual void vfn_0xa0_005B8020(); virtual void vfn_0xa4_005B8020(); virtual void vfn_0xa8_005B8020(); virtual void vfn_0xac_005B8020(); virtual void vfn_0xb0_005B8020(); virtual void vfn_0xb4_005B8020(); virtual void vfn_0xb8_005B8020(); virtual void vfn_0xbc_005B8020();
	virtual void ReleaseOccupantList(OccupantList_005B8020 *occupants);   // slot 48
};
extern cISC4OccupantManager_005B8020 *DAT_00b43d0c_005B8020;

extern char PTR_PTR_00a93628, PTR_FUN_00aa0e28, PTR_FUN_00aa0e40_005B8020;
void *G20NewArray_005B8020(unsigned);
struct cRZUnknownPart_005B8020 { void *vtable; int refCount; void Construct(); };   // 0x90DA1E
struct cOccupantFilter_005B8020
{
	void *vtable;
	cRZUnknownPart_005B8020 unknown;
	cOccupantFilter_005B8020() { vtable = &PTR_PTR_00a93628; unknown.Construct(); vtable = &PTR_FUN_00aa0e28; unknown.vtable = &PTR_FUN_00aa0e40_005B8020; }
	void *operator new(size_t n) { return G20NewArray_005B8020(n); }
};
struct cIFilter_005B8020 { virtual void vfn_0x0_005B8020(); virtual void AddRef(); virtual void Release(); };
struct cEffectSite_005B8020 { bool active; char pad_0x1[11]; cS3DVector3 position; };

#pragma code_seg(".text$005B8020")
void __stdcall FUN_005b8020_005B8020(cEffectSite_005B8020 *site)
{
	Box3_005B8020 box_005B8020(site->position, site->position);
	box_005B8020.low.x -= 1.0f; box_005B8020.low.y -= 1.0f; box_005B8020.low.z -= 1.0f;
	box_005B8020.high.x += 1.0f; box_005B8020.high.y += 1.0f; box_005B8020.high.z += 1.0f;
	OccupantList_005B8020 occupants;
	DAT_00b43d0c_005B8020->GetOccupants(&occupants, &box_005B8020.low, &box_005B8020.high, 0, -1);
	OccupantList_005B8020::iterator end = occupants.end();
	OccupantList_005B8020::iterator it = occupants.begin();
	cRZAutoRefCount<cIFilter_005B8020> filter(reinterpret_cast<cIFilter_005B8020 *>(new cOccupantFilter_005B8020));
	for (; it != end; ++it)
	{
		cISC4Occupant *occupant = *it;
		uint32_t type = occupant->GetType();
		if (type == 0x278128a0 || type == 0xa823821e)
		{
			SC4Rect<int32_t> cells;
			occupant->GetBoundingCityCells(cells);
			SC4CellRegion<int32_t> footprint(cells, true);
			site->active = false;
			break;
		}
	}
	DAT_00b43d0c_005B8020->ReleaseOccupantList(&occupants);
}
#pragma code_seg()
