#include "cSC4ModelMaker.h"

#pragma code_seg(".text$004919F0")
bool cSC4ModelMaker::LoadBuildingModels(cISC4Occupant *occupant, int32_t zoom, int32_t rotation, uint32_t occupantType)
{
	if (LoadModelsCommon(occupant, zoom, rotation, occupantType))
	{
		CreateOccupantShadow(occupant, zoom, rotation);
		return true;
	}
	return false;
}
#pragma code_seg()
