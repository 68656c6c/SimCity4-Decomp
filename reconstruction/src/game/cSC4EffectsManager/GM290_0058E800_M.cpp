#include "cSC4EffectsManager.h"
#include "cISTETerrainView.h"
#include "cISTEOverlayManager.h"

cISTETerrainView *FUN_00602160();

#pragma code_seg(".text$0058E800")
void cSC4EffectsManager::SetSnowlineState(bool visible)
{
	cISTETerrainView *terrainView = FUN_00602160();
	if (terrainView)
	{
		cISTEOverlayManager *overlays = terrainView->GetOverlayManager(0);
		if (visible)
		{
			if (snowlineID == -1)
				snowlineID = overlays->AddHeightMap(0x07f94207);
			snowline = 0.0f;
			UpdateSnowline();
			return;
		}
		if (snowlineID != -1)
		{
			overlays->RemoveOverlay(snowlineID);
			snowlineID = -1;
		}
	}
}
#pragma code_seg()
