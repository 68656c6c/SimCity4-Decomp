#include "cSC4NetworkOccupant.h"

#pragma code_seg(".text$0061F480")
void cSC4NetworkOccupantWithPreBuiltModel::UpdateLighting(cISC4LightingManager *lightingManager)
{
	cSC4NetworkOccupant::UpdateLighting(lightingManager);
	UpdateShadow(true);
}
#pragma code_seg()
