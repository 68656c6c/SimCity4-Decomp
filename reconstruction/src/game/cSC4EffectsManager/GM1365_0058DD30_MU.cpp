#include "cSC4EffectsManager.h"
#include <math.h>
#include "cIGZDate.h"
#include "cISC4City.h"
#include "cISC4Simulator.h"
#include "cISTETerrainView.h"
#include "cISTEOverlayManager.h"
#pragma intrinsic(cos, fabs)

extern cISC4Simulator *DAT_00b43d5c_0058DD30;
extern cISC4City *DAT_00b43cec_0058DD30;
extern const float DAT_00a81228_0058DD30;   // 1.0f
cISTETerrainView *TerrainView_0058DD30();   // 0x00602160

#pragma code_seg(".text$0058DD30")
// Lets the snowline go up and down with the season.
void cSC4EffectsManager::UpdateSnowline()
{
	if (snowlineID != -1)
	{
		cISTETerrainView *terrainView = TerrainView_0058DD30();
		if (terrainView)
		{
			cIGZDate *date = DAT_00b43d5c_0058DD30->GetSimDate();
			float partOfYear = (float)(unsigned int)(date->DayOfYear() - 1) * (float)(1.0 / 364.0);
			if (DAT_00b43cec_0058DD30->GetWorldHemisphere() == 2)
			{
				partOfYear += 0.5;
				if (partOfYear > DAT_00a81228_0058DD30)
					partOfYear -= DAT_00a81228_0058DD30;
			}
			float summer = summerSnowline;
			float height = summer + (winterSnowline - summer) * ((cos(partOfYear * 6.2831855f) + DAT_00a81228_0058DD30) * 0.5);
			if ((float)fabs(height - snowline) > 8.0f)
			{
				snowline = height;
				terrainView->GetOverlayManager(0)->SetHeightMapParams(snowlineID, snowlineWidth, snowline);
			}
		}
	}
}
#pragma code_seg()
