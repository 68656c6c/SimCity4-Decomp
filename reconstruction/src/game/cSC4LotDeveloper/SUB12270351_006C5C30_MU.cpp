#include "cSC4LotDeveloper.h"

extern "C" double __cdecl fabs(double);
#pragma intrinsic(fabs)

#pragma code_seg(".text$006C5C30")
bool cSC4LotDeveloper::IsAreaFlat(const SC4Rect<int32_t> &area, bool includeWater)
{
	SC4Rect<int32_t> vertices(area.left, area.top, area.right + 1, area.bottom + 1);
	float altitude = GetTerrainAltitudeByVertex(area.left, area.top, true);
	for (int x = vertices.left; x <= vertices.right; x++)
	{
		for (int z = vertices.top; z <= vertices.bottom; z++)
		{
			if ((float)fabs(GetTerrainAltitudeByVertex(x, z, includeWater) - altitude) > mFlatnessLimits.altitude)
				return false;
		}
	}
	return true;
}
#pragma code_seg()
