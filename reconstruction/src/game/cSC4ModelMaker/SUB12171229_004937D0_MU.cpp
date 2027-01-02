#include "cIS3DModelInstance.h"
#include "cISC43DRender.h"
#include "cS3DTransform.h"
#include "cSC4ModelMaker.h"

#pragma code_seg(".text$004937D0")
void cSC4ModelMaker::DoOccupantMoved(cISC4Occupant *occupant, bool visible, uint32_t occupantType)
{
	if (occupantType == 0x74758926 || occupantType == 0xa823821e || occupantType == 0x278128a0)
	{
		if (deferCount)
		{
			DeferredOccupantOperation operation;
			operation.occupant = occupant;
			operation.type = kOperationMoved;
			deferredOperations.push_back(operation);
			return;
		}
		cS3DVector3 position;
		occupant->GetPosition(&position);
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
				for (uint32_t i = 0; i < count; ++i)
				{
					cIS3DModelInstance *instance = instances[i];
					cS3DTransform transform;
					instance->GetTransform(transform);
					transform.SetPosition(position);
					instance->SetTransform(transform);
					if (renderer->IsModelInserted(instance))
						renderer->MoveModel(instance);
				}
			}
			models->Release();
		}
	}
}
#pragma code_seg()
