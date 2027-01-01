#include "cSTETerrain.h"
#include "cSTESurfaceWater.h"
#pragma code_seg(".text$00743FA0")
__forceinline bool IsCell_00743FA0(uint32_t x, uint32_t z, uint32_t cellCountX, uint32_t cellCountZ) { return x < cellCountX && z < cellCountZ; }

bool cSTETerrain::CellHasWater(uint32_t x, uint32_t z) const
{
    if (!IsCell_00743FA0(x, z, cellCountX, cellCountZ)) return false;
    unsigned i = vertexCountX * z + x;
    const cSTEWaterVertex *c = &surfaceWater->vertices[0];
    return c[i].depth > 0.0f || c[i + 1].depth > 0.0f || c[i + vertexCountX].depth > 0.0f || c[i + vertexCountX + 1].depth > 0.0f;
}
#pragma code_seg()
