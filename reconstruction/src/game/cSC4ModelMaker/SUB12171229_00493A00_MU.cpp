#include "cIS3DModelInstance.h"
#include "cISC43DRender.h"
#include "cSC4ModelMaker.h"

#pragma code_seg(".text$00493A00")
void cSC4ModelMaker::DoOccupantHilighted(cISC4Occupant *occupant, int32_t oldHighlight, int32_t newHighlight)
{
	if (oldHighlight != newHighlight)
	{
		if (deferCount)
		{
			{
				DeferredOccupantOperation operation;
				operation.occupant = occupant;
				operation.type = kOperationHighlighted;
				deferredOperations.push_back(operation);
			}
			deferredOperations.back().oldHighlight = (uint8_t)oldHighlight;
			deferredOperations.back().newHighlight = (uint8_t)newHighlight;
			return;
		}
		cISC43DPlaceableObject *models = occupant->GetPlaceableObject();
		if (models)
		{
			models->AddRef();
			SC4DrawAttributes newAttributes;
			if (newHighlight == 0)
			{
				newAttributes.flags = 0;
				newAttributes.highlight = (uint8_t)newHighlight;
			}
			else
			{
				newAttributes.flags = 1;
				newAttributes.highlight = (uint8_t)newHighlight;
			}
			uint32_t count = models->GetModelCount();
			if (count)
			{
				SC4ModelArray array;
				cIS3DModelInstance **instances = array.New(count);
				models->GetModels(instances, count);
				for (uint32_t i = 0; i < count; i++)
				{
					cIS3DModelInstance *instance = instances[i];
					SC4DrawAttributes attributes = instance->GetDrawAttributes();
					attributes.flags = (uint8_t)((attributes.flags & 0xfe) + newAttributes.flags);
					attributes.highlight = newAttributes.highlight;
					instance->SetDrawAttributes(attributes);
					if (renderer->IsModelInserted(instance))
						renderer->ChangeModel(instance, 1);
				}
			}
			models->Release();
		}
	}
}
#pragma code_seg()
