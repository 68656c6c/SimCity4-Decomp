#include "cSC4EffectsManager.h"

#pragma code_seg(".text$0058FD40")
cISC4EffectMaps *cSC4EffectsManager::GetEffectMaps()
{
	return effectMaps;
}

#pragma code_seg(".text$0058FD50")
float cSC4EffectsManager::GetTallestBuildingAltitude()
{
	return tallestBuildingAltitude;
}
#pragma code_seg()
