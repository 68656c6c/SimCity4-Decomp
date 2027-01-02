#include "cIS3DModelInstance.h"
#include "cSC4ModelMaker.h"

// What the underground connections (class table 0x00AAA840) have behind the slots of cISC4Occupant.
class cSC4UndergroundConnectionOccupant : public cISC4Occupant
{
public:
	virtual void vfn_0x88() = 0;
	virtual void vfn_0x8c() = 0;
	virtual void GetModelInstances(int32_t zoom, int32_t rotation, cIS3DModelInstance **models, int32_t capacity, int32_t *count) = 0;   // +0x90, 0x00659D70
};

#pragma code_seg(".text$0048F5B0")
bool cSC4ModelMaker::LoadUndergroundConnectionModels(cISC4Occupant *occupant, int32_t zoom, int32_t rotation)
{
	int32_t count = 0;
	cIS3DModelInstance *instances[10];
	if (occupant->GetType() == 0x2a183167 || occupant->GetType() == 0x8a13918a)
		((cSC4UndergroundConnectionOccupant *)occupant)->GetModelInstances(zoom, rotation, instances, 10, &count);
	cISC43DPlaceableObject *models = occupant->GetPlaceableObject();
	if (models)
		models->AddRef();
	for (int32_t i = 0; i < count; i++)
	{
		models->AddModel(instances[i]);
		instances[i]->Release();
	}
	bool result = count > 0;
	if (models)
		models->Release();
	return result;
}
#pragma code_seg()
