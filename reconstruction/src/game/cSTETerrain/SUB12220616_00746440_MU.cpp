#include "cSTETerrain.h"
#include "cSTESurfaceWater.h"

extern float gMinTerrainHeight_00746440;                      // 0x00B0D5E0
extern float gMaxTerrainHeight_00746440;                      // 0x00B0D5DC
// inferred from the repeated inlined sequences
inline void RaiseVertex_00746440(cSTETerrain *terrain, int vertex, float amount)
{
	if (!(terrain->vertices[vertex].flags & 0x4000))
	{
		cSTETerrainVertex &cell = terrain->vertices[vertex];
		cSTEWaterVertex &surface = terrain->surfaceWater->vertices[vertex];
		cell.height = cell.height + amount;
		if (cell.height > gMaxTerrainHeight_00746440)
			cell.height = gMaxTerrainHeight_00746440;
		surface.depth = terrain->seaLevel - cell.height;
	}
}

inline void LowerVertex_00746440(cSTETerrain *terrain, int vertex, float amount)
{
	if (!(terrain->vertices[vertex].flags & 0x4000))
	{
		cSTETerrainVertex &cell = terrain->vertices[vertex];
		cSTEWaterVertex &surface = terrain->surfaceWater->vertices[vertex];
		cell.height = cell.height - amount;
		if (cell.height < gMinTerrainHeight_00746440)
			cell.height = gMinTerrainHeight_00746440;
		surface.depth = terrain->seaLevel - cell.height;
	}
}

#pragma code_seg(".text$00746440")
void cSTETerrain::ChangeTerrainLevel(bool raise, float amount)
{
	if (raise)
	{
		for (unsigned z = 0; z < vertexCountZ; ++z)
		{
			int vertex = vertexCountX * z;
			int end = vertex + vertexCountX;
			for (; vertex < end; ++vertex)
				RaiseVertex_00746440(this, vertex, amount);
		}
	}
	else
	{
		for (unsigned z = 0; z < vertexCountZ; ++z)
		{
			int vertex = vertexCountX * z;
			int end = vertex + vertexCountX;
			for (; vertex < end; ++vertex)
				LowerVertex_00746440(this, vertex, amount);
		}
	}
	RedisplayTerrain(true, true, bounds, 1);
}
#pragma code_seg()
