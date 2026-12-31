// cSC4ModelMaker_004930F0: rebuilds the models of the visible cells after the camera has moved.
#include <stddef.h>
#include <math.h>
#include <new>
#include <list>
#include <vector>
#include "cGZAllocatorServiceSTLAllocator.h"
#pragma intrinsic(fabs)
#include "cS3DVector3.h"
#include "cRZAutoRefCount.h"
#include "gzcom.h"

#define VFN4_004930F0(a) virtual void vfn_##a##0(); virtual void vfn_##a##4(); virtual void vfn_##a##8(); virtual void vfn_##a##c();

extern float DAT_00b216f8_004930F0;   // 0xB216F8, unset component, not in the image: set at start-up
class cISC4Camera_004930F0
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20_004930F0(); virtual void vfn_0x24_004930F0();
	virtual void GetPosition(cS3DVector3 &position);      // +0x28
};
extern cISC4Camera_004930F0 *DAT_00b43ddc_004930F0;

class cISC4Occupant_004930F0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_004930F0();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
	virtual void vfn_0x40_004930F0(); virtual void vfn_0x44_004930F0(); virtual void vfn_0x48_004930F0();
	virtual cIGZUnknown *GetPlaceableObject();                      // +0x4c
};
class cISC4OccupantFilter_004930F0 : public cIGZUnknown
{
public:
	virtual bool vfn_0x0C_004930F0(cISC4Occupant_004930F0 *occupant) = 0;
};
class cISC4OccupantTypeFilter_004930F0 : public cIGZUnknown
{
public:
	virtual bool vfn_0x0C_2_004930F0(uint32_t type) = 0;
	virtual void vfn_0x10_004930F0() = 0;
	virtual void vfn_0x14_004930F0() = 0;
};
class cSC4OccupantFilter_004930F0 : public cISC4OccupantFilter_004930F0, public cISC4OccupantTypeFilter_004930F0
{
public:
	cSC4OccupantFilter_004930F0();                                 // 0x005EA080
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool vfn_0x0C_004930F0(cISC4Occupant_004930F0 *occupant);
	virtual bool vfn_0x0C_2_004930F0(uint32_t type);
	virtual void vfn_0x10_004930F0();
	virtual void vfn_0x14_004930F0();
private:
	uint32_t refCount;
};
// accepts the occupant types of a list; vtables 0x00A8EDBC and 0x00A8EDA4
class cSC4OccupantTypeFilter_004930F0 : public cSC4OccupantFilter_004930F0
{
public:
	cSC4OccupantTypeFilter_004930F0() {}
	virtual bool vfn_0x0C_004930F0(cISC4Occupant_004930F0 *occupant);
	virtual bool vfn_0x0C_2_004930F0(uint32_t type);
	std::vector<uint32_t> types;                          // +0x0c
};
typedef std::list<cISC4Occupant_004930F0 *, cGZAllocatorServiceSTLAllocator<cISC4Occupant_004930F0 *> > OccupantList_004930F0;
class cISC4OccupantManager_004930F0
{
public:
	VFN4_004930F0(0x0) VFN4_004930F0(0x1) VFN4_004930F0(0x2) VFN4_004930F0(0x3) VFN4_004930F0(0x4) VFN4_004930F0(0x5) VFN4_004930F0(0x6) VFN4_004930F0(0x7) VFN4_004930F0(0x8)
	virtual void vfn_0x90_004930F0(); virtual void vfn_0x94_004930F0();
	virtual void GetOccupants(OccupantList_004930F0 &occupants, const void *first, const void *last, cISC4OccupantFilter_004930F0 *filter, int limit);   // +0x98
};

class cSC4ModelMaker_004930F0
{
public:
	void RebuildZoom_004930F0(int zoom);                           // 0x00492CC0
	void CameraMoved();
private:
	char pad_0x00[0x54];
	cISC4OccupantManager_004930F0 *occupantManager;                // +0x54
	char pad_0x58[0xc4 - 0x58];
	cS3DVector3 cameraPosition;                           // +0xc4
};

#pragma code_seg(".text$004930F0")
void cSC4ModelMaker_004930F0::CameraMoved()
{
	cISC4Camera_004930F0 *camera = DAT_00b43ddc_004930F0;
	cS3DVector3 position(DAT_00b216f8_004930F0);
	camera->GetPosition(position);
	if (fabs(position.x - cameraPosition.x) < 0.0001f && fabs(position.y - cameraPosition.y) < 0.0001f && fabs(position.z - cameraPosition.z) < 0.0001f)
		return;
	cameraPosition = position;
	for (int zoom = 0; zoom < 5; ++zoom)
		RebuildZoom_004930F0(zoom);
	if (occupantManager)
	{
		cSC4OccupantTypeFilter_004930F0 *filter = new cSC4OccupantTypeFilter_004930F0;
		filter->AddRef();
		filter->types.push_back(0x278128a0);
		OccupantList_004930F0 occupants;
		occupantManager->GetOccupants(occupants, 0, 0, filter, -1);
		if (!occupants.empty())
		{
			for (OccupantList_004930F0::iterator it = occupants.begin(), end = occupants.end(); it != end; ++it)
			{
				cISC4Occupant_004930F0 *occupant = *it;
				cRZAutoRefCount<cIGZUnknown> model(occupant->GetPlaceableObject());
				occupant->Release();
			}
		}
		filter->Release();
	}
}
#pragma code_seg()
