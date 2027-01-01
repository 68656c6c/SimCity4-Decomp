#include "cSC4LotDeveloper.h"

#pragma code_seg(".text$006C5CF0")
float cSC4LotDeveloper::GetAreaAltitudeRange(const SC4Rect<int32_t> &area, bool includeWater)
{
	SC4Rect<int32_t> vertices(area.left, area.top, area.right + 1, area.bottom + 1);
	float lowest = 3.4028235e+38f;
	float highest = -3.4028235e+38f;
	for (int x = vertices.left; x <= vertices.right; x++)
	{
		for (int z = vertices.top; z <= vertices.bottom; z++)
		{
			float altitude = GetTerrainAltitudeByVertex(x, z, includeWater);
			if (lowest > altitude) lowest = altitude;
			if (highest < altitude) highest = altitude;
		}
	}
	return highest - lowest;
}
#pragma code_seg()
