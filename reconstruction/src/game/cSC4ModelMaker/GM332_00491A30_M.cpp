#include "cSC4ModelMaker.h"

#pragma code_seg(".text$00491A30")
bool cSC4ModelMaker::LoadPropModels(cISC4Occupant *occupant, int32_t zoom, int32_t rotation, uint32_t occupantType)
{
	if (cSC4ModelMakerUtility::OccupantUsesBuildingStyleModels(occupant))
	{
		if (LoadModelsCommon(occupant, zoom, rotation, occupantType))
			CreateOccupantShadow(occupant, zoom, rotation);
	}
	return true;
}
#pragma code_seg()
