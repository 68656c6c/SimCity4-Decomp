#include "cSTETerrain.h"

extern float gFlatAreaLowLimit_0074A220;                         // 0xB0D5F8
extern float gFlatAreaHighLimit_0074A220;                        // 0xB0D5FC
extern float gFlatAreaSlope_0074A220;                            // 0xB0D5F4
extern float gFlatAreaTolerance_0074A220;                        // 0xB0D5DC
extern int gFlatAreaBorder_0074A220;                             // 0xB0D604
extern int gFlatAreaSmoothing_0074A220;                          // 0xB0D600
#pragma code_seg(".text$0074A220")
void cSTETerrain::CreateFlatAreas(bool notify)
{
	bool changed = false;
	FindMinAndMaxHeights();
	float lowLimit = gFlatAreaLowLimit_0074A220 * maxHeight + seaLevel;
	float highLimit = gFlatAreaHighLimit_0074A220 * maxHeight + seaLevel;
	float tolerance = gFlatAreaSlope_0074A220 * gFlatAreaTolerance_0074A220;
	for (unsigned int z = 0; z < vertexCountZ; ++z)
	{
		int index = vertexCountX * z;
		for (unsigned int x = 0; x < vertexCountX; ++x, ++index)
		{
			if (!(vertices[index].flags & 1) && vertices[index].height > lowLimit && vertices[index].height < highLimit && LevelAreaStartingAt(index, tolerance, 1))
				changed = true;
		}
	}
	if (changed)
	{
		MarkRegion(gFlatAreaBorder_0074A220, &cSTETerrain::IsMarkedVertex, &cSTETerrain::IsUnmarkedLandVertex, 2);
		SC4Rect<int32_t> area;
		ComputeBoundsOfMarkedRegion(area, 2);
		SmoothenMarkedRegion(area, gFlatAreaSmoothing_0074A220, 2);
		for (unsigned int i = 0; i < vertexCount; ++i)
			vertices[i].flags &= ~3;
		if (notify)
			RedisplayTerrain(true, true, bounds, 0);
	}
}
#pragma code_seg()
