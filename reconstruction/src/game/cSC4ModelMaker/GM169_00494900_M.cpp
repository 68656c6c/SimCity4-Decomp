#include "cISC4PropOccupant.h"
#include "cISCPropertyHolder.h"
#include "cSC4ModelMaker.h"

#pragma code_seg(".text$00494900")
void cSC4ModelMaker::DoPropStateChanged(cISC4PropOccupant *prop, uint8_t state)
{
	cISC4Occupant *occupant = prop->AsOccupant();
	if (occupant->AsPropertyHolder()->HasProperty(0x4a70d491))
	{
		ChangeModels(occupant, 0, 2);
		return;
	}
	uint32_t occupantType = occupant->GetType();
	RemoveModels(occupant, occupantType);
	AddModels(occupant, zoom, rotation, occupantType, true);
}
#pragma code_seg()
