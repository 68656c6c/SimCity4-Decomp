#include "cISC4Demolition.h"
#include "cISTETerrain.h"
#include "cSC4LotDeveloper.h"

#pragma code_seg(".text$006C43D0")
// Returns the number of vertices that were levelled.
int32_t cSC4LotDeveloper::LevelAreaInternalVertices(const SC4Rect<int32_t> &area, float altitude, bool keepWater, bool levelAll, cISC4Lot *lot)
{
	int levelled = 0;
	if (altitude < 0.0f)
		altitude = GetAverageAreaAltitude(area, true);
	for (int x = area.left + 1; x <= area.right; x++)
	{
		for (int z = area.top + 1; z <= area.bottom; z++)
		{
			if (!keepWater || !mTerrain->IsWaterVertex(x, z))
			{
				float vertexAltitude = GetTerrainAltitudeByVertex(x, z, true);
				float difference = vertexAltitude - altitude;
				if (levelAll || difference > mLevellingTolerance)
				{
					mDemolition->ModifyTerrainHeight(true, true, x, z, x, z, altitude, lot, 5, 0);
					levelled++;
				}
			}
		}
	}
	return levelled;
}
#pragma code_seg()
