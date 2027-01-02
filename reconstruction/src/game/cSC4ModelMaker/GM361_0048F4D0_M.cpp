#include "cIS3DModelInstance.h"
#include "cISC4NetworkOccupant.h"
#include "cSC4ModelMaker.h"

// The first base of the power poles (type 0x2890D4DE, cISC4PowerPoleOccupant, class table 0x00AA9EB0); their cISC4Occupant is at +8.
class cBase_2890D4DE
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14();
	virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40();
	virtual void GetModelInstances(int32_t zoom, int32_t rotation, cIS3DModelInstance **models, int32_t capacity, int32_t *count);   // +0x44, 0x00649D00
};

#pragma code_seg(".text$0048F4D0")
bool cSC4ModelMaker::LoadNetworkModels(cISC4Occupant *occupant, int32_t zoom, int32_t rotation)
{
	cIS3DModelInstance *instances[10];
	int32_t count = 0;
	if (occupant->GetType() == 0x2890d4de)
	{
		cBase_2890D4DE *object = (cBase_2890D4DE *)((char *)occupant - 8);
		object->GetModelInstances(zoom, rotation, instances, 10, &count);
	}
	else
	{
		cISC4NetworkOccupant *network;
		if (occupant->QueryInterface(0xa821ef94, (void **)&network))
		{
			network->GetModelInstances(zoom, rotation, instances, 10, &count);
			network->Release();
		}
	}
	cISC43DPlaceableObject *models = occupant->GetPlaceableObject();
	if (models)
		models->AddRef();
	int32_t i = 0;
	if (count > 0)
	{
		do
		{
			models->AddModel(instances[i]);
			instances[i]->Release();
			++i;
		} while (i < count);
	}
	bool result = count > 0;
	if (models)
		models->Release();
	return result;
}
#pragma code_seg()
