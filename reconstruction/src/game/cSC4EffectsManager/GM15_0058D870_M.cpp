#include "cSC4EffectsManager.h"

#pragma code_seg(".text$0058D870")
void cSC4EffectsManager::CreateFlashMaterials()
{
	flashMaterial.PackRenderState(true, false, false, false, true, 0, false, -1, 4, 1, -1, -1.0f, -1, -1);
	darkFlashMaterial.PackRenderState(true, false, false, false, true, 0, false, -1, 8, 5, -1, -1.0f, -1, -1);
}
#pragma code_seg()
