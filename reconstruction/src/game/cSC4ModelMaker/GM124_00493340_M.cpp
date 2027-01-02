#include "cSC4ModelMaker.h"

#pragma code_seg(".text$00493340")
bool cSC4ModelMaker::RemoveModels(cISC4Occupant *occupant, uint32_t occupantType)
{
	if (!changesManyModels)
	{
		if (terrainHidingTypes->IsOccupantTypeIncluded(occupantType))
			DoTerrainHidingForOccupantCells(occupant, occupantType, false);
	}
	cISC43DPlaceableObject *models = occupant->GetPlaceableObject();
	if (models)
	{
		models->AddRef();
		models->RemoveAll();
		models->Release();
	}
	return true;
}
#pragma code_seg()
