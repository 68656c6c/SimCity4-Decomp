#include "cSC4ModelMaker.h"

#pragma code_seg(".text$00494970")
void cSC4ModelMaker::DoOccupantCreated(cISC4Occupant *occupant, bool visible, uint32_t occupantType)
{
	if (!modelTypes->IsOccupantTypeIncluded(occupantType))
		return;
	if (deferCount)
	{
		DeferredOccupantOperation operation(occupant);
		operation.type = kOperationCreated;
		deferredOperations.push_back(operation);
		return;
	}
	occupant->GetOrCreatePlaceableObject();
	newZoom = zoom;
	cISC43DPlaceableObject *models = occupant->GetPlaceableObject();
	if (!models || !models->GetModelCount())
		AddModels(occupant, zoom, rotation, occupantType, false);
}
#pragma code_seg()
