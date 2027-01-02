#include "cSC4ModelMaker.h"

#pragma code_seg(".text$00494A30")
void cSC4ModelMaker::DoOccupantChanged(cISC4Occupant *occupant, bool visible, uint32_t occupantType)
{
	if (!modelTypes->IsOccupantTypeIncluded(occupantType))
		return;
	if (deferCount)
	{
		DeferredOccupantOperation operation(occupant);
		operation.type = kOperationChanged;
		deferredOperations.push_back(operation);
		return;
	}
	if (!occupant->IsFlagSet(1))
		return;
	if (visible)
	{
		uint32_t type = occupant->GetType();
		RemoveModels(occupant, type);
		if (viewFilter->IsOccupantIncluded(occupant))
			AddModels(occupant, zoom, rotation, type, true);
	}
	else
	{
		cISC43DPlaceableObject *models = occupant->GetPlaceableObject();
		if (models)
		{
			models->AddRef();
			models->SetVisibility(false);
			models->Release();
		}
	}
}
#pragma code_seg()
