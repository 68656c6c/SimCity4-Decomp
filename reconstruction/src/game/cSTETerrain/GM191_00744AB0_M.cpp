#include "cSTETerrain.h"
#include "cSTESurfaceWater.h"
extern const float DAT_00a81054;
#pragma code_seg(".text$00744AB0")
float cSTETerrain::GetWaterDepthAtVertex(int32_t x, int32_t y)
{
if (x >= vertexCountX) return DAT_00a81054; if (y >= vertexCountZ) return DAT_00a81054; return surfaceWater->vertices[vertexCountX * y + x].depth;
}
#pragma code_seg()
