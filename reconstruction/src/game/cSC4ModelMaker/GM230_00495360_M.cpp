#include "cSC4ModelMaker.h"

#pragma code_seg(".text$00495360")
bool cSC4ModelMaker::OccupantFilterIterationFunction(cISC4Occupant *occupant)
{
	bool visible = viewFilter->IsOccupantIncluded(occupant);
	if (visible)
		occupant->SetFlag(2);
	else
		occupant->ClearFlag(2);
	uint32_t occupantType = occupant->GetType();
	if (!changesManyModels && terrainHidingTypes->IsOccupantTypeIncluded(occupantType))
		DoTerrainHidingForOccupantCells(occupant, occupantType, visible);
	cISC43DPlaceableObject *models = occupant->GetPlaceableObject();
	if (models)
	{
		models->AddRef();
		if (visible && models->GetModelCount() == 0)
			AddModels(occupant, zoom, rotation, occupantType, false);
		models->SetVisibility(visible);
	}
	animationCoordinator->SetOccupantAnimation(occupant, visible);
	if (models)
		models->Release();
	return true;
}
#pragma code_seg()
