#include "cSTETerrain.h"
#include "cSTESurfaceWater.h"
extern float DAT_00b0d5dc_00745DE0;      // maximum height (200.0)
extern float DAT_00b0d5e0_00745DE0;      // minimum height (5.0)
extern float DAT_00b4bcf4_00745DE0;      // talus threshold, cross directions
extern float DAT_00b4bcf0_00745DE0;      // talus threshold, diagonal directions

// the same two helpers as in matched 0x00746440
inline void RaiseVertex_00745DE0(cSTETerrain *terrain, int vertex, float amount)
{
	if (!(terrain->vertices[vertex].flags & 0x4000))
	{
		cSTETerrainVertex &cell = terrain->vertices[vertex];
		cSTEWaterVertex &surface = terrain->surfaceWater->vertices[vertex];
		cell.height = cell.height + amount;
		if (cell.height > DAT_00b0d5dc_00745DE0)
			cell.height = DAT_00b0d5dc_00745DE0;
		surface.depth = terrain->seaLevel - cell.height;
	}
}

inline void LowerVertex_00745DE0(cSTETerrain *terrain, int vertex, float amount)
{
	if (!(terrain->vertices[vertex].flags & 0x4000))
	{
		cSTETerrainVertex &cell = terrain->vertices[vertex];
		cSTEWaterVertex &surface = terrain->surfaceWater->vertices[vertex];
		cell.height = cell.height - amount;
		if (cell.height < DAT_00b0d5e0_00745DE0)
			cell.height = DAT_00b0d5e0_00745DE0;
		surface.depth = terrain->seaLevel - cell.height;
	}
}
// codegen-only: __forceinline, the original expands it eight times (plain form tested: worse)
__forceinline bool Relax_00745DE0(cSTETerrain *terrain, int index, int other, float threshold, float scale)
{
	float difference = terrain->vertices[index].height - terrain->vertices[other].height - threshold;
	if (difference > 0.0f)
	{
		float amount = difference * scale;
		LowerVertex_00745DE0(terrain, index, amount);
		RaiseVertex_00745DE0(terrain, other, amount);
		return true;
	}
	return false;
}

inline unsigned char GetNeighbors_00745DE0(int x, int z, unsigned int cellCountX, unsigned int cellCountZ)
{
	unsigned char neighbors = 0xff;
	if (x < 1)
		neighbors = 0x7c;
	if (x >= cellCountX)
		neighbors &= 0xc7;
	if (z < 1)
		neighbors &= 0xf1;
	if (z >= cellCountZ)
		neighbors &= 0x1f;
	return neighbors;
}

#pragma code_seg(".text$00745DE0")
bool cSTETerrain::BrushFnSmoothen(int32_t index, const tBrushContext &context)
{
    if (!context.value)
        return false;
    bool changed = false;
    // codegen-only: the brackets; without them rel is 0.019, and no matched sibling shows this spelling
    float scale = (context.value * context.strength) / 256.0f;
    int x = index % vertexCountX;
    int z = index / vertexCountX;
    unsigned char mask = GetNeighbors_00745DE0(x, z, cellCountX, cellCountZ);
    if ((mask & 0x01) && Relax_00745DE0(this, index, neighborOffsets[0] + index, DAT_00b4bcf4_00745DE0, scale))
        changed = true;
    if ((mask & 0x02) && Relax_00745DE0(this, index, neighborOffsets[1] + index, DAT_00b4bcf0_00745DE0, scale))
        changed = true;
    if ((mask & 0x04) && Relax_00745DE0(this, index, neighborOffsets[2] + index, DAT_00b4bcf4_00745DE0, scale))
        changed = true;
    if ((mask & 0x08) && Relax_00745DE0(this, index, neighborOffsets[3] + index, DAT_00b4bcf0_00745DE0, scale))
        changed = true;
    if ((mask & 0x10) && Relax_00745DE0(this, index, neighborOffsets[4] + index, DAT_00b4bcf4_00745DE0, scale))
        changed = true;
    if ((mask & 0x20) && Relax_00745DE0(this, index, neighborOffsets[5] + index, DAT_00b4bcf0_00745DE0, scale))
        changed = true;
    if ((mask & 0x40) && Relax_00745DE0(this, index, neighborOffsets[6] + index, DAT_00b4bcf4_00745DE0, scale))
        changed = true;
    if ((mask & 0x80) && Relax_00745DE0(this, index, neighborOffsets[7] + index, DAT_00b4bcf0_00745DE0, scale))
        changed = true;
    return changed;
}
#pragma code_seg()
