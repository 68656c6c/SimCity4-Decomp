#include "cISC4LightingManager.h"
#include "cISC4OccupantManager.h"
#include "cSC4ModelMaker.h"
#include "SC4LoadSave.h"

#include <math.h>
#pragma intrinsic(fabs)

extern float DAT_00b216f8_004930F0;   // 0xB216F8, fill value of a vector component that is not set; not in the image: set at start-up
extern cISC4LightingManager *DAT_00b43ddc;

// The filter keeps its own classes: with cSC4OccupantFilter.h the class tables that the compiler makes here would have other sizes.
class cISC4Occupant_004930F0;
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

// Makes the five textures of the lot states again when the light of the city has changed.
#pragma code_seg(".text$004930F0")
void cSC4ModelMaker::DoLightingChanged()
{
	cISC4LightingManager *lightingManager = DAT_00b43ddc;
	cS3DVector3 light(DAT_00b216f8_004930F0);
	lightingManager->GetGlobalLight(light);
	if (fabs(light.x - textureLight.x) < 0.0001f && fabs(light.y - textureLight.y) < 0.0001f && fabs(light.z - textureLight.z) < 0.0001f)
		return;
	textureLight = light;
	for (int32_t i = 0; i < 5; ++i)
		RebuildDynamicTexture(i);
	if (occupantManager)
	{
		cSC4OccupantTypeFilter_004930F0 *filter = new cSC4OccupantTypeFilter_004930F0;
		filter->AddRef();
		filter->types.push_back(0x278128a0);
		SC4OccupantList occupants;
		occupantManager->GetOccupantsByOccupantManagerCells((std::list<cISC4Occupant *> &)occupants, 0, 0, (cISC4OccupantFilter *)(cISC4OccupantFilter_004930F0 *)filter, -1);
		if (!occupants.empty())
		{
			for (SC4OccupantList::iterator it = occupants.begin(), end = occupants.end(); it != end; ++it)
			{
				cISC4Occupant *occupant = *it;
				cRZAutoRefCount<cISC43DPlaceableObject> models(occupant->GetPlaceableObject());   // not used
				occupant->Release();
			}
		}
		filter->Release();
	}
}
#pragma code_seg()
