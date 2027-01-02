#include "cISC43DRender.h"
#include "cSC4ModelMaker.h"

#pragma code_seg(".text$0048F290")
bool cSC4ModelMaker::ChangeModels(cISC4Occupant *occupant, uint32_t occupantType, int32_t changes)
{
	if (changes == 0)
		changes = 3;
	if (occupantType == 0)
		occupant->GetType();
	cISC43DPlaceableObject *models = occupant->GetPlaceableObject();
	if (models)
	{
		models->AddRef();
		uint32_t count = models->GetModelCount();
		if (count)
		{
			SC4ModelArray array;
			cIS3DModelInstance **instances = array.New(count);
			models->GetModels(instances, count);
			for (uint32_t i = 0; i < count; i++)
			{
				cIS3DModelInstance *instance = instances[i];
				if (renderer->IsModelInserted(instance))
					renderer->ChangeModel(instance, changes);
			}
		}
		models->Release();
		return true;
	}
	return false;
}
#pragma code_seg()
