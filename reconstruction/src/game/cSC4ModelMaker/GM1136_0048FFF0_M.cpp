#include "cIS3DModelInstance.h"
#include "cISC43DRender.h"
#include "cISC4BuildingOccupant.h"
#include "cS3DBox3.h"
#include "cS3DTransform.h"
#include "cSC4ModelMaker.h"
#include "SC4Percentage.h"

extern const float DAT_00a81228;
extern const float DAT_00a8eda0;

#pragma code_seg(".text$0048FFF0")
void cSC4ModelMaker::DoBuildingCompletionChanged(cISC4BuildingOccupant *building)
{
	cISC4Occupant *occupant = building->AsOccupant();
	cISC43DPlaceableObject *models = occupant->GetPlaceableObject();
	if (models)
	{
		uint32_t count;
		models->AddRef();
		count = models->GetModelCount();
		float completion = building->GetCompletionPercent()->value;
		models->SetOverlaysVisible(completion >= DAT_00a81228);
		if (count)
		{
			SC4ModelArray array;
			cS3DVector3 position;
			cS3DVector3 newPosition;
			cIS3DModelInstance **instances = array.New(count);
			models->GetModels(instances, count);
			occupant->GetPosition(&position);
			for (uint32_t i = 0; i < count; i++)
			{
				cIS3DModelInstance *instance = instances[i];
				cS3DBox3 bounds;
				instance->GetWorldBounds((cS3DBoundingBox &)bounds);
				newPosition = position;
				if (completion < DAT_00a81228)
					newPosition.y = position.y - (bounds.max.y - bounds.min.y) * (DAT_00a81228 - completion) * DAT_00a8eda0;
				cS3DTransform transform;
				instance->GetTransform(transform);
				transform.SetPosition(newPosition);
				instance->SetTransform(transform);
				uint32_t properties = instance->GetProperties();
				if (completion < DAT_00a81228)
				{
					if (!(properties & 1))
					{
						instance->SetProperties(properties | 1);
						if (renderer->IsModelInserted(instance))
							renderer->ChangeModel(instance, 5);
					}
				}
				else
				{
					if (properties & 1)
					{
						instance->SetProperties(properties & ~1u);
						if (renderer->IsModelInserted(instance))
							renderer->ChangeModel(instance, 5);
					}
				}
				if (renderer->IsModelInserted(instance))
					renderer->MoveModel(instance);
			}
		}
		models->Release();
	}
}
#pragma code_seg()
