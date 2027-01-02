#include "cSC4EffectsManager.h"
#include "cISTEOverlayManager.h"
#include "cISTETerrainView.h"
#include "cRZDate.h"

cISTETerrainView *GetThing_00593D00();   // 0x00602160

#pragma code_seg(".text$00593D00")
// Once in a second: reads effect files that have changed, and asks for the wind. On 25 December, by the clock of the
// computer, there is always a snowline.
void cSC4EffectsManager::DoEffectsTick()
{
	if (fileParser && fileParser->ParseFilesModified())
	{
		BeginCollection();
		ParseEffectsFiles();
		EndCollection();
		reloading = true;
		UpdateActiveVisualEffects();
		reloading = false;
		effectsParser->StartTestEffects();
	}
	if (weather)
	{
		cS3DVector2 wind(0.0f, 0.0f);
		weather->GetAmbientWind(wind);
		globalParams.wind.x = wind.x;
		globalParams.wind.y = 0.0f;
		globalParams.wind.z = wind.y;
		cRZDate date;
		if (date.Month() == 12 && date.DayOfMonth() == 25)
		{
			cISTETerrainView *terrainView = GetThing_00593D00();
			if (terrainView)
			{
				cISTEOverlayManager *overlays = terrainView->GetOverlayManager(0);
				if (snowlineID == -1)
					snowlineID = overlays->AddHeightMap(0x7f94207);
				snowline = 0.0f;   // makes UpdateSnowline() set it again
				UpdateSnowline();
			}
		}
	}
}
#pragma code_seg()
